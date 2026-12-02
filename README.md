# Trabalho de Programação da disciplina Estrutura de Dados — Fechando o Campeonato

Este trabalho tem como objetivo fechar o Campeonato Computacional de Futebol iniciado nos EPs 09 e 10, utilizando a linguagem C e listas encadeadas para manipulação dinâmica dos dados. Os times e os resultados das partidas são lidos a partir de arquivos CSV, apurados em memória e exportados ao final em uma tabela de classificação.

O programa não possui menu nem interação com o usuário: ao executar, ele carrega os dados, calcula as estatísticas, ordena os times, exibe a tabela e o resumo no terminal e grava o arquivo `classificacao.csv`.

**Integrante:** Pedro Henrique Costa (Matrícula: 20252bsi0321)

---

## Estrutura do Projeto

O projeto está organizado nos seguintes arquivos:

- **"main.c"** — Controla o fluxo principal do programa (carga, apuração, classificação, impressão do relatório e gravação do CSV);
- **"team.h/c"** — Define o TAD `Team`, com registro de partidas, cálculo de saldo e pontos e comparação entre times;
- **"teamlist.h/c"** — Implementa o TAD `TeamList`, uma lista duplamente encadeada para armazenar e ordenar os times;
- **"match.h/c"** — Define o TAD `Match`, representando uma partida e o cálculo da diferença de gols;
- **"matchlist.h/c"** — Implementa o TAD `MatchList`, uma lista simplesmente encadeada para guardar as partidas na ordem do arquivo;
- **"times.csv" e "partidas.csv"** — Arquivos CSV de entrada com os 10 clubes e as partidas do cenário ativo (acompanham também `partidas_vazio.csv`, `partidas_parcial.csv` e `partidas_completo.csv` para testes);
- **"Makefile"** — Define os comandos de compilação, execução e limpeza do projeto via terminal.

---

## TADs (Tipos Abstratos de Dados)

Todos os TADs mantêm a definição da struct encapsulada no arquivo `.c`, sendo acessados apenas pelas funções declaradas no `.h`.

### "Team"
Representa um clube do campeonato e suas estatísticas básicas (saldo de gols e pontos ganhos são sempre calculados por funções, nunca armazenados).

```c
struct team {
    int id;
    char *name;
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};
```

### "TeamList"
Representa a coleção de times e os nós da lista duplamente encadeada.

```c
struct node {
    Team *team;
    Node *prev;
    Node *next;
};

struct teamlist {
    Node *first;
    Node *last;
    int size;
};
```

### "Match"
Representa uma partida disputada no campeonato.

```c
struct match {
    int id;
    int team1_id;
    int team2_id;
    int goals_team1;
    int goals_team2;
};
```

### "MatchList"
Representa a coleção de partidas e os nós da lista simplesmente encadeada.

```c
struct match_node {
    Match *match;
    MatchNode *next;
};

struct matchlist {
    MatchNode *first;
    MatchNode *last;
    int size;
};
```

## Funcionalidades implementadas

- Carga de dados a partir de `times.csv` e `partidas.csv`, ignorando a linha de cabeçalho
- Apuração das estatísticas de cada clube (vitórias, empates, derrotas, gols marcados e gols sofridos)
- Classificação dos times pelos critérios de desempate:
  - Maior número de pontos ganhos (PG)
  - Maior número de vitórias (V)
  - Maior saldo de gols (S)
  - Maior número de gols marcados (GM)
  - Menor ID
- Exibição da tabela de classificação alinhada no terminal
- Resumo do campeonato:
  - Total de partidas disputadas
  - Campeão (quando todas as 45 partidas foram jogadas) ou Líder (campeonato em andamento)
  - Melhor ataque e melhor defesa
  - Maior goleada
  - Aviso adequado quando nenhuma partida foi disputada
- Gravação da tabela ordenada em `classificacao.csv`

## Decisões de Implementação

- Utilização de lista duplamente encadeada em `TeamList` e lista simplesmente encadeada em `MatchList`, ambas com ponteiro para o último nó para inserção ao final em O(1);

- Saldo de gols (`GM - GS`) e pontos ganhos (`3V + E`) são calculados sob demanda pelas funções `team_goal_diff()` e `team_points()`, evitando dados redundantes na struct;

- A ordenação da classificação é feita via inserção ordenada (`tl_insert_sorted()`) em uma nova lista, sem necessidade de um algoritmo de ordenação à parte;

- Como a lista de classificação compartilha os mesmos ponteiros de `Team` da lista principal, foi criada a função `tl_free_shallow()` para liberar apenas os nós da lista ordenada e evitar double-free ao encerrar o programa;

- Nos desempates do resumo, melhor ataque e melhor defesa percorrem a lista já ordenada (mantendo o mais bem classificado em caso de empate) e a maior goleada percorre `MatchList` na ordem do arquivo (mantendo a primeira partida em caso de empate);

- Na impressão da tabela, foi feita compensação de bytes UTF-8 para caracteres acentuados (como o "õ" de ESCorpiões), evitando desalinhamento das colunas, além da remoção de `\r` e `\n` na leitura dos CSVs.

# Como executar o programa

O programa foi escrito em C padrão, pensado para rodar em Linux Ubuntu, mas também funciona normalmente no Windows com qualquer compilador C.

Para compilar e rodar o projeto, é necessário ter um compilador C instalado (`gcc`). No Linux ou WSL, também é recomendado ter o `make`.

### No Linux ou WSL (com Makefile)
```bash
git clone https://github.com/Czzped/Trabalho-Final-Estrutura-de-Dados.git
cd Trabalho-Final-Estrutura-de-Dados
make
./campeonato
```

Use `make clean` para apagar os arquivos gerados pela compilação.

### No Windows (com GCC instalado, ex: MinGW)
```powershell
git clone https://github.com/Czzped/Trabalho-Final-Estrutura-de-Dados.git
cd Trabalho-Final-Estrutura-de-Dados
chcp 65001
gcc -Wall -Wextra main.c team.c teamlist.c match.c matchlist.c -o campeonato
.\campeonato.exe
```

*(Se estiver usando WSL pelo PowerShell do Windows, rode apenas `wsl make` e `wsl ./campeonato` dentro da pasta do projeto.)*

### Trocar o cenário de teste
O repositório já vem com o cenário completo em `partidas.csv`. Para testar os outros cenários, copie o arquivo desejado antes de executar:

```bash
cp partidas_vazio.csv partidas.csv      # 0 partidas
cp partidas_parcial.csv partidas.csv    # 20 de 45 partidas
cp partidas_completo.csv partidas.csv   # 45 de 45 partidas
```

No Windows (CMD/PowerShell), troque `cp` por `copy`.
