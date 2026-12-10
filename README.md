# Operação Temporal: Central de Despacho da Rede Elétrica

## Compilar e executar
```
make            # gera ./central e ./gerador (gcc -Wall -Wextra -std=c99)
./central       # lê comandos da entrada padrão (digite "ajuda")
./gerador 5000 6 3000 7 > teste.txt && ./central < teste.txt
make test       # gera dados e roda a central sob valgrind
make clean
```
Interação por **comandos de texto** (também funciona com arquivo de comandos via `<`).
Exemplos: `inst_add 10 essencial Hospital Ficticio`, `equipe_add linhaviva Equipe 01`,
`abrir 10 fio`, `despachar`, `encerrar Equipe 01`, `hist`, `hist_prox`, `hist_ant`.

## Estruturas escolhidas (todas implementadas pelo grupo)
| Módulo | Estrutura | Justificativa |
|---|---|---|
| 1 Instalações | **Tabela hash** (encadeamento, redimensiona relinkando nós) | Busca/inserção/remoção por UC em O(1) médio com milhões de registros; UC única verificada na inserção. |
| 2 Central de chamados | **3 filas FIFO duplamente encadeadas** (uma por urgência) = fila de prioridade | Prioridade por urgência e FIFO no empate; enfileirar, despachar e **cancelar em O(1)**, sem reorganizar nada. |
| 3 Equipes | **Árvore binária de busca** (por nome) + **fila FIFO de disponíveis por tipo** | Consulta por nome e listagem ordenada; a fila garante que a equipe livre há mais tempo seja a escolhida. |
| 4 Histórico | **Lista duplamente encadeada** com cursor de página | Inserção O(1) no fim; avançar/voltar páginas de 5 percorrendo `prox`/`ant`. |

## Regras técnicas atendidas
- Cada instalação, chamado e equipe é alocada uma única vez (`calloc`); as estruturas guardam ponteiros.
- Listas **intrusivas**: os ponteiros de ligação ficam dentro do próprio nó. Mover um chamado (central → equipe → histórico) ou uma equipe (disponível → atendimento → disponível) só altera ponteiros; nada é copiado, liberado ou realocado.
- Cada chamado está em exatamente um lugar: fila da central, ponteiro da equipe ou histórico (nunca em dois ao mesmo tempo).
- Tudo é liberado no encerramento (testado com AddressSanitizer/LeakSanitizer; `make test` usa valgrind).

## Decisões onde o enunciado não define o comportamento
- **Chamado duplicado:** a instalação guarda um ponteiro `ativo` para seu chamado em andamento. Se já existe um, nova ligação não cria outro (qualquer tipo) e informa que já foi aberto.
- **Urgência:** fio caído = 1 (mesmo em instalação essencial); instalação essencial = 2; demais = 3.
- **Tipo de equipe exigido:** fio caído → Linha viva; poste, transformador e falta de energia → Rede.
- **Falta de equipe:** se não há equipe do tipo necessário para o chamado mais urgente, a central não trava: despacha o próximo chamado que possa ser atendido e os demais continuam na fila.
- **Equipes disponíveis:** entram na fila na ordem de cadastro; ao encerrar um atendimento voltam ao fim da fila.
- **Cancelamento:** só é permitido para chamado ainda aberto (na central). Chamado em atendimento é encerrado com `encerrar`.
- **Remover instalação:** recusado se houver chamado em andamento. Chamados antigos guardam só a UC, então o histórico não é afetado.
- **Atualizar instalação:** altera titular e tipo; o status é controlado só pelos chamados.
- **Histórico:** ordem cronológica de encerramento; `hist` volta à 1ª página.
- **Consultas estratégicas** (as 4 implementadas): por equipe, por instalação, cancelados e por tipo (percorrem o histórico, O(n)).
- A BST de equipes não é balanceada (equipes são poucas); o pior caso é uma lista.

## Gerador de dados fictícios
`./gerador N_INST N_EQUIPES N_CHAMADOS [SEMENTE]` escreve um script de comandos com instalações, equipes, chamados (inclui ligações repetidas e cancelamentos), rodadas de despacho/encerramento e consultas. Todos os nomes são fictícios.
