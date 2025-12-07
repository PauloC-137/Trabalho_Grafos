# Floyd-Warshall — Implementação em C++

Este repositório contém uma implementação do algoritmo **Floyd–Warshall** em C++ com reconstrução de caminhos.

## Estrutura do projeto

```
floyd_warshall_project/
├─ src/
│  └─ main.cpp
├─ sample_input.txt
├─ Makefile
└─ README.md
```

## Como funciona

- O programa aceita grafos com pesos (podem ser negativos) em formato dirigido.
- Detecta ciclos de peso negativo (se existir `dist[i][i] < 0` após a execução).
- Mantém uma matriz `next` para reconstruir caminhos mínimos entre quaisquer pares.

## Formato de entrada

```
n m
u1 v1 w1
u2 v2 w2
...
um vm wm
```

- `n` — número de vértices.
- `m` — número de arestas.
- Cada aresta `u v w` pode ser fornecida no formato **1-indexado** (vértices de `1..n`) ou **0-indexado** (`0..n-1`). O programa detecta automaticamente e converte se necessário.
- As arestas são consideradas direcionadas (u -> v). Para grafos não direcionados, insira duas arestas (u v w) e (v u w).

## Compilar e executar

Com `g++` e `make`:

```bash
make
# executar lendo de stdin:
./bin/floyd_warshall < sample_input.txt

# ou passando arquivo como argumento:
./bin/floyd_warshall sample_input.txt
```

## Exemplo de entrada (`sample_input.txt`)

```
4 5
1 2 5
2 3 3
1 4 10
4 3 -2
3 2 1
```

## Saída esperada (resumida)

- A matriz de distâncias mínima entre todos os pares.
- Aviso caso exista ciclo de peso negativo.
- Exemplo de caminhos reconstruídos entre pares que possuem caminho.

## Observações

- Me baseei nos repositórios que você forneceu como inspiração para estrutura e estilo.
- Caso precise que a estrutura siga estritamente as *estruturas de GrafoCC* que você mencionou, envie os arquivos de exemplos (ou cole aqui) e eu adapto o código para usar exatamente essas estruturas.

Boa sorte no seminário!# Trabalho_Grafos
