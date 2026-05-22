# Navegação Robótica - Estrutura de Dados

Projeto desenvolvido para a disciplina de **Estrutura de Dados**, com o objetivo de simular a trajetória de um robô em um plano cartesiano utilizando **listas encadeadas em linguagem C**.

O robô parte de uma posição inicial `(x, y)` e executa uma sequência de comandos unitários nas direções Norte, Sul, Leste e Oeste.

---

## Objetivo do projeto

Implementar um sistema capaz de:

- armazenar comandos de movimentação em uma lista encadeada;
- simular o deslocamento de um robô em um plano cartesiano;
- armazenar o histórico de posições visitadas;
- determinar a posição final do robô;
- calcular distâncias relacionadas ao trajeto;
- liberar corretamente a memória alocada dinamicamente.

---

## Comandos aceitos

| Comando | Direção | Efeito na posição |
|---|---|---|
| `N` | Norte | `(x, y + 1)` |
| `S` | Sul | `(x, y - 1)` |
| `L` | Leste | `(x + 1, y)` |
| `O` | Oeste | `(x - 1, y)` |

Exemplo:

```c
InicializarCaminho("LLN", 2, 2);
```

Trajetória esperada:

```text
(2, 2) -> (3, 2) -> (4, 2) -> (4, 3)
```

---

## Estruturas utilizadas

O projeto utiliza três estruturas principais.

### `Comando`

Representa um comando individual da trajetória.

```c
typedef struct Comando {
    char Direcao;
    struct Comando * Proximo;
} Comando;
```

### `Posicao`

Representa uma posição ocupada pelo robô no plano cartesiano.

```c
typedef struct Posicao {
    int X;
    int Y;
    struct Posicao * Proximo;
} Posicao;
```

### `Caminho`

Representa o caminho completo do robô.

```c
typedef struct Caminho {
    Posicao * Inicio;
    Posicao * Fim;
    Posicao * Historico;
    Comando * Instrucoes;
    int N;
} Caminho;
```

---

## Funcionalidades implementadas

O projeto implementa as seguintes funções:

```c
Caminho * InicializarCaminho(const char *Sequencia, int xInicial, int yInicial);
void DestruirCaminho(Caminho * C);
Posicao * DeterminarFim(Caminho * C);
Posicao * HistoricoPosicoes(Caminho * C);
int CalcularDistanciaTotal(Caminho * C);
double CalcularDistanciaGeometrica(Caminho * C);
int CalcularDistanciaManhattan(Caminho * C);
int ContarInstrucoes(Caminho * C);
```

---

## Como compilar

Para compilar o projeto usando `gcc`, utilize:

```bash
gcc 25101474.c main.c -o robo.exe
```

Caso o ambiente exija linkagem explícita da biblioteca matemática, use:

```bash
gcc 25101474.c main.c -o robo.exe -lm
```

---

## Como executar

No Windows PowerShell:

```bash
./robo.exe
```

Ou:

```bash
.\robo.exe
```

---

## Exemplo de saída

Usando a sequência:

```c
"LLLLLLLNNNNN"
```

com posição inicial:

```text
(2, 2)
```

A saída esperada é:

```text
Posicao final: (9, 7)
Historico de posicoes:
(2, 2) -> (3, 2) -> (4, 2) -> (5, 2) -> (6, 2) -> (7, 2) -> (8, 2) -> (9, 2) -> (9, 3) -> (9, 4) -> (9, 5) -> (9, 6) -> (9, 7)
Distancia total percorrida: 12
Distancia geometrica: 8.60
Distancia de Manhattan: 12
Quantidade de instrucoes: 12
```

---

## Distâncias calculadas

### Distância total

Representa a quantidade total de movimentos executados pelo robô.

Exemplo:

```text
Sequência: LO
```

O robô anda para leste e depois volta para oeste. Mesmo terminando no mesmo ponto, ele percorreu 2 unidades.

```text
Distância total = 2
```

### Distância geométrica

Representa a distância em linha reta entre a posição inicial e a posição final.

Fórmula:

```text
sqrt((xFinal - xInicial)^2 + (yFinal - yInicial)^2)
```

### Distância de Manhattan

Representa o menor número de movimentos horizontais e verticais necessários para ir da posição inicial até a final.

Fórmula:

```text
|xFinal - xInicial| + |yFinal - yInicial|
```

---

## Observações

- O arquivo `caminho.h` não deve ser modificado.
- O arquivo principal da implementação é `25101474.c`.
- O `main.c` é usado apenas para testes locais.
- A entrega da atividade deve conter apenas o arquivo `.c` solicitado.
- O projeto utiliza alocação dinâmica de memória e listas encadeadas.
- A função `DestruirCaminho` libera as listas de posições, comandos e a estrutura principal do caminho.

---

## Tecnologias utilizadas

- Linguagem C
- GCC
- CMake
- CLion
