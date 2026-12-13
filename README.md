# Ordenação topológica com o algoritmo de Kahn

Projeto final de Estrutura de Dados I (2026.2) · Prof. Daniel Faustino Lacerda de Souza · UFPB

- **Nome:** Eduardo Antônio Leitão de Oliveira Lima e Moura Filho
- **Matrícula:** 20250019311
- **Algoritmo escolhido:** Algoritmo 7 · Ordenação topológica (algoritmo de Kahn)
- **Vídeo:** https://youtu.be/UkLKLIXx7pM

## O que o programa faz

O programa lê os conteúdos de um semestre e as dependências entre eles ("o conteúdo `u` precisa ser estudado antes do conteúdo `v`"). Ele imprime uma ordem de estudo que respeita todas as dependências, usando o algoritmo de Kahn.

Se as dependências formarem um ciclo, o programa avisa que não existe ordenação completa e lista os conteúdos que sobraram. Como extra, é possível informar disciplinas trancadas. O programa então mostra o que ainda dá para estudar e o que fica sem base.

## Como compilar

```bash
make
```

Isso gera o executável `topologica`. Sem o `make`, o comando equivalente é:

```bash
gcc -Wall -Wextra -std=c11 -o topologica Grafo.c main.c
```

O projeto foi testado com `gcc` no Linux (Ubuntu no WSL). `make asan` compila uma versão com AddressSanitizer, e `make clean` apaga os arquivos gerados.

## Como executar

Passando o arquivo de entrada como argumento:

```bash
./topologica exemplos/conteudos.txt
```

Ou pela entrada padrão:

```bash
./topologica < exemplos/conteudos.txt
```

`make test` executa todos os arquivos da pasta `exemplos/`.

## Formato da entrada

```text
N M
nome do vértice 0
nome do vértice 1
...
nome do vértice N-1
u1 v1
u2 v2
...
uM vM
K t1 t2 ... tK        (linha opcional)
```

- **Primeira linha:** `N` é o número de vértices (conteúdos), com `N > 0`. `M` é o número de arestas (dependências), com `M >= 0`.
- **Próximas `N` linhas:** o nome de cada vértice, um por linha, com até 127 caracteres. Espaços são permitidos. O vértice `i` é o da i-ésima linha, numerado de `0` a `N−1`.
- **Próximas `M` linhas:** dois inteiros `u v` de `0` a `N−1`. Cada linha é uma aresta `u → v`, ou seja, "`u` vem antes de `v`".
- **Linha opcional:** `K` seguido de `K` vértices trancados. Sem essa linha, o programa faz a ordenação normal.

Entradas com vértice fora do intervalo, arestas faltando ou cabeçalho inválido geram uma mensagem de erro, e o programa termina com código 1.

## Exemplo

Entrada (`exemplos/conteudos.txt`): oito conteúdos de Cálculo III e Teoria das Probabilidades, com nove dependências.

```text
8 9
Integrais duplas
Mudanca de variaveis (jacobiano)
Integrais em coordenadas polares
Variaveis aleatorias continuas
Distribuicao normal
Distribuicao conjunta continua
Transformacao de vetores aleatorios
Covariancia e correlacao
0 1
0 2
0 5
1 6
2 4
3 4
3 5
5 6
5 7
```

Saída esperada:

```text
Ordem topologica dos conteudos:
1. [0] Integrais duplas
2. [3] Variaveis aleatorias continuas
3. [1] Mudanca de variaveis (jacobiano)
4. [2] Integrais em coordenadas polares
5. [5] Distribuicao conjunta continua
6. [4] Distribuicao normal
7. [6] Transformacao de vetores aleatorios
8. [7] Covariancia e correlacao
```

### Com ciclo

`exemplos/conteudos_ciclo.txt` é a mesma entrada com uma décima aresta, `5 0`, e o cabeçalho `8 10`. Essa aresta forma o ciclo `0 → 5 → 0`. Saída esperada:

```text
Aviso: o grafo possui ciclo (ou laco). Nao existe ordenacao topologica completa.

Ordenados antes do ciclo (1):
  1. [3] Variaveis aleatorias continuas

Sobraram (7):
  [0] Integrais duplas
  [1] Mudanca de variaveis (jacobiano)
  [2] Integrais em coordenadas polares
  [4] Distribuicao normal
  [5] Distribuicao conjunta continua
  [6] Transformacao de vetores aleatorios
  [7] Covariancia e correlacao
```

### Com disciplinas trancadas

`exemplos/conteudos_trancado.txt` é a entrada do exemplo com a linha `3 0 1 2` no fim. Ela tranca os três conteúdos de Cálculo III. Saída esperada:

```text
Conteudos trancados (3):
  [0] Integrais duplas
  [1] Mudanca de variaveis (jacobiano)
  [2] Integrais em coordenadas polares

Da para estudar (1):
  1. [3] Variaveis aleatorias continuas

Sem base (4):
  [4] Distribuicao normal
  [5] Distribuicao conjunta continua
  [6] Transformacao de vetores aleatorios
  [7] Covariancia e correlacao
```

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `Grafo.h` | interface do TAD grafo e protótipos das funções de ordenação topológica |
| `Grafo.c` | implementação do TAD (lista de adjacência em vetores) e do algoritmo de Kahn |
| `main.c` | leitura da entrada, montagem do grafo, chamada da ordenação e impressão do resultado |
| `Makefile` | compilação (`make`), versão com AddressSanitizer (`make asan`), testes (`make test`) e limpeza (`make clean`) |
| `exemplos/` | 9 entradas de teste: o exemplo, ciclo, trancamento, laço, grafo sem arestas, cadeia, componentes separados, aresta inválida e entrada incompleta |

## Código reaproveitado

O TAD grafo foi reaproveitado da pasta `09-grafo-buscas` do repositório [exemplosed1](https://github.com/Ensino-UFPB/exemplosed1), do Prof. Daniel Faustino. Vieram de lá a `struct grafo`, `cria_Grafo`, `libera_Grafo`, `insereAresta`, `removeAresta`, `imprime_Grafo`, as buscas em profundidade e em largura e `imprimeCaminho`.

Foram implementados por mim:

- `ordenacaoTopologica_Grafo` e `ordenacaoTopologicaTrancados_Grafo`, no `Grafo.c`, com os protótipos no `Grafo.h`;
- o `main.c`;
- os arquivos de `exemplos/`.

## Complexidade

Com `V` vértices e `E` arestas, a ordenação custa **O(V + E)** de tempo. Cada vértice entra e sai da fila uma única vez, e cada aresta é examinada uma vez: ao contar os graus de entrada e quando sua origem sai da fila. A memória extra é **O(V)**, dos vetores `grau_ent` e `fila`.
