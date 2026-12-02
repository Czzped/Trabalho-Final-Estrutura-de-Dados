# Fechando o Campeonato

Trabalho de Programação da disciplina de Estrutura de Dados (BSI - IFES Campus Serra), ministrada pelo Prof. Thiago M. Paixão.

## Integrante

- Nome: Pedro Henrique Costa
- Matrícula: 20252bsi0321

---

## Descrição

Programa em C que fecha o Campeonato Computacional de Futebol iniciado nos EPs 09 e 10. O programa roda direto do início ao fim, sem menu interativo, passando por quatro etapas:

1. **Carga:** lê `times.csv` e `partidas.csv` (ignorando os cabeçalhos) e armazena os dados em memória.
2. **Apuração:** percorre as partidas e atualiza vitórias (V), empates (E), derrotas (D), gols marcados (GM) e gols sofridos (GS) de cada time.
3. **Classificação:** ordena os times pelos critérios de desempate (pontos ganhos, vitórias, saldo de gols, gols marcados e menor ID).
4. **Relatório:** imprime a tabela de classificação e o resumo do campeonato no terminal, além de gerar o arquivo `classificacao.csv`.

---

## Estrutura do Repositório

```text
.
├── Makefile                  # Compilação, execução e limpeza
├── README.md                 # Documentação do projeto
├── main.c                    # Programa principal
├── team.h / team.c           # TAD Team
├── teamlist.h / teamlist.c   # TAD TeamList (lista duplamente encadeada)
├── match.h / match.c         # TAD Match
├── matchlist.h / matchlist.c # TAD MatchList (lista encadeada)
├── times.csv                 # Lista dos 10 times do campeonato
├── partidas.csv              # Partidas do cenário ativo
├── partidas_vazio.csv        # Cenário: campeonato não iniciado (0 partidas)
├── partidas_parcial.csv      # Cenário: campeonato em andamento (20 partidas)
└── partidas_completo.csv     # Cenário: campeonato encerrado (45 partidas)
```

---

## Como Compilar e Executar

### Pré-requisitos
- Compilador C (GCC, Clang ou equivalente)
- Make (opcional, recomendado no Linux)

### No Linux (com Make)

```bash
make
./campeonato
```

Também é possível compilar e rodar com `make run`, ou limpar os arquivos gerados com `make clean`.

### No Windows ou sem Make

Como o código usa apenas bibliotecas padrão de C, dá para compilar direto com o GCC (por exemplo, MinGW no Windows):

```bash
gcc -Wall -Wextra main.c team.c teamlist.c match.c matchlist.c -o campeonato
```

Para executar:
- Windows (CMD/PowerShell): `.\campeonato.exe` (rode `chcp 65001` antes se quiser ver os acentos corretamente)
- Linux / macOS / Git Bash: `./campeonato`

### Testando os cenários

Para testar outro cenário, copie o arquivo desejado para `partidas.csv` antes de executar:

```bash
# Campeonato não iniciado (0 partidas)
cp partidas_vazio.csv partidas.csv

# Campeonato em andamento (20 de 45 partidas)
cp partidas_parcial.csv partidas.csv

# Campeonato encerrado (45 de 45 partidas)
cp partidas_completo.csv partidas.csv
```

No Windows (CMD/PowerShell), use `copy` no lugar de `cp`.

---

## Principais TADs

Em todos os TADs, a struct fica definida no arquivo `.c` e só é acessada pelas funções declaradas no `.h`:

- **Team (`team.h` / `team.c`):** representa um time e suas estatísticas. Tem funções para registrar o resultado de uma partida, calcular saldo de gols e pontos ganhos, e comparar dois times pelos critérios de desempate.
- **TeamList (`teamlist.h` / `teamlist.c`):** coleção de times implementada com lista duplamente encadeada. Suporta inserção no final, inserção ordenada, busca por ID, acesso por índice e liberação de memória.
- **Match (`match.h` / `match.c`):** representa uma partida com os campos de `partidas.csv` e calcula a diferença de gols.
- **MatchList (`matchlist.h` / `matchlist.c`):** coleção de partidas implementada com lista simplesmente encadeada, mantendo a ordem de leitura do arquivo.

---

## Principais Decisões de Implementação

- **Saldo e pontos calculados sob demanda:** não são armazenados na struct do time, sendo calculados pelas funções do TAD Team.
- **Classificação por inserção ordenada:** em vez de um algoritmo de ordenação à parte, os times apurados são inseridos um a um em uma nova TeamList usando inserção ordenada, seguindo a ordem PG, V, S, GM e menor ID.
- **Liberação de memória sem double-free:** como a lista de classificação compartilha os mesmos ponteiros de time da lista original, ela libera apenas os próprios nós (`tl_free_shallow`), enquanto a lista original libera os nós e os times (`tl_free`).
- **Desempates no resumo:** melhor ataque e melhor defesa percorrem a lista já ordenada (em empate, fica quem está mais bem classificado); a maior goleada percorre as partidas na ordem do arquivo (em empate, fica a primeira). O texto mostra "Campeão" apenas quando todas as 45 partidas foram jogadas, "Líder" quando está parcial e um aviso quando não houve partidas.
- **Alinhamento UTF-8 e leitura de CSV:** compensação dos bytes extras de acentos (como o "õ" de ESCorpiões) para manter as colunas alinhadas, além da remoção de `\r` e `\n` na leitura dos CSVs.
