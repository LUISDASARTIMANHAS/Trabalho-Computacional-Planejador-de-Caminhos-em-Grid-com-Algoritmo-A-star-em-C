# Planejador de Caminhos em Grid com Algoritmo A*

**Trabalho Computacional — Teoria dos Grafos**

[![Licença: GPL v3](https://img.shields.io/badge/Licen%C3%A7a-GPLv3-blue.svg)](LICENSE)
[![Linguagem: C](https://img.shields.io/badge/Linguagem-C-A8B9CC.svg)](#tecnologias)
[![Disciplina: Matemática Discreta](https://img.shields.io/badge/Disciplina-Matem%C3%A1tica%20Discreta-2F855A.svg)](#contexto-acad%C3%AAmico)

Implementação acadêmica de um planejador de rotas para um robô autônomo em um mapa bidimensional. O projeto utiliza o algoritmo **A\* (A-Estrela)** em um grid com obstáculos, considerando apenas movimentos ortogonais e custo unitário por deslocamento.

> **Estado atual do repositório:** este projeto contém a especificação acadêmica e o material de apoio em PDF. O código-fonte em Linguagem C ainda não está versionado neste repositório.

---

## Índice

- [Sobre o Projeto](#sobre-o-projeto)
- [Objetivos](#objetivos)
- [Modelo do Problema](#modelo-do-problema)
- [Algoritmo A*](#algoritmo-a)
- [Mapa Oficial de Teste](#mapa-oficial-de-teste)
- [Entradas e Saídas](#entradas-e-saídas)
- [Casos de Teste](#casos-de-teste)
- [Estrutura Esperada](#estrutura-esperada)
- [Compilação e Execução](#compilação-e-execução)
- [Tecnologias](#tecnologias)
- [Materiais do Projeto](#materiais-do-projeto)
- [Contexto Acadêmico](#contexto-acadêmico)
- [Licença](#licença)

---

## Sobre o Projeto

Ambientes físicos e digitais podem ser representados por uma grade bidimensional, na qual cada célula corresponde a um vértice de um grafo implícito:

- `0`: célula livre;
- `1`: obstáculo ou parede;
- cada passo ortogonal possui custo `1`;
- movimentos na diagonal não são permitidos.

O programa deve encontrar uma rota segura entre uma origem `A = (rA, cA)` e um destino `B = (rB, cB)`, reconstruir o caminho e apresentar o resultado de forma legível no terminal.

## Objetivos

- Modelar o mapa como um grafo sobre uma matriz bidimensional.
- Implementar a busca informada A*.
- Utilizar a distância de Manhattan como heurística.
- Garantir o bloqueio de limites inválidos e obstáculos.
- Validar origem e destino informados pelo usuário.
- Calcular o custo mínimo do percurso.
- Contabilizar os nós expandidos pela busca.
- Reconstruir e exibir a sequência de coordenadas.
- Converter o percurso em comandos: `CIMA`, `BAIXO`, `ESQUERDA` e `DIREITA`.
- Identificar curvas de 90° no plano de navegação.
- Exibir o mapa em ASCII com origem, destino, obstáculos e caminho.

## Modelo do Problema

Cada célula do grid pode ser descrita pelas seguintes informações:

```c
typedef struct {
    int r, c;          // Coordenadas da célula no grid
    int g;             // Custo acumulado desde a origem
    int h;             // Heurística de Manhattan até o destino
    int f;             // Estimativa f = g + h
    int pai_r, pai_c;  // Coordenadas do predecessor
    int aberta;        // 1 na Lista Aberta
    int fechada;       // 1 na Lista Fechada
} Celula;
```

### Movimentação

A partir da posição `(r, c)`, são considerados apenas os vizinhos:

- Norte: `(r - 1, c)`
- Sul: `(r + 1, c)`
- Oeste: `(r, c - 1)`
- Leste: `(r, c + 1)`

Nenhum movimento diagonal é permitido.

### Validação

A busca deve ser interrompida com uma mensagem clara quando:

- a origem estiver fora da matriz;
- o destino estiver fora da matriz;
- a origem estiver sobre um obstáculo;
- o destino estiver sobre um obstáculo;
- não existir caminho entre os dois pontos.

## Algoritmo A*

O A* seleciona a próxima célula a partir da função de avaliação:

```text
f(n) = g(n) + h(n)
```

- `g(n)`: custo real acumulado da origem até a célula `n`;
- `h(n)`: estimativa do custo restante até o destino;
- `f(n)`: estimativa do custo total do caminho passando por `n`.

### Heurística de Manhattan

No grid com quatro direções, a heurística utilizada é:

```text
h(n) = |r - rB| + |c - cB|
```

Os obstáculos são ignorados durante o cálculo de `h(n)`. Assim, a estimativa permanece admissível, pois nunca supera o menor número real de passos necessários em um mapa com paredes.

O custo unitário pode ser representado como `1` ou `10`; em uma escala inteira equivalente, os critérios de comparação permanecem os mesmos.

## Mapa Oficial de Teste

O cenário principal possui dimensões **10 × 12**, com índices de linha `0..9` e coluna `0..11`.

```c
int mapa[10][12] = {
    {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 0},
    {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
    {1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0}
};
```

## Entradas e Saídas

### Entrada

O programa deve receber pela entrada padrão ou por arquivo:

```text
rA cA
rB cB
```

### Saídas obrigatórias

1. Status da busca:
   - caminho encontrado;
   - destino inalcançável;
   - origem ou destino inválido.
2. Custo total do caminho mínimo.
3. Quantidade de células fechadas pelo algoritmo A*.
4. Sequência completa de coordenadas de `A` até `B`.
5. Plano de movimentação ortogonal.
6. Indicação das curvas de 90°.
7. Mapa em ASCII com a legenda:

```text
A  = origem
B  = destino
#  = obstáculo
.  = célula livre
*  = caminho encontrado
```

Exemplo ilustrativo:

```text
Caminho encontrado! Custo total: 19 passos | Nós fechados (A*): 24
Rota: (0,0) -> (0,1) -> (0,2) -> (0,3) -> (1,3) -> (2,3) -> ...
Plano de navegação: DIREITA (3x) -> [CURVA 90°] -> BAIXO (2x) -> ...
```

## Casos de Teste

### Teste 1 — Caminho com contorno

| Sentido | Origem | Destino |
|---|---:|---:|
| Ida | `(0, 0)` | `(4, 5)` |
| Volta | `(4, 5)` | `(0, 0)` |

### Teste 2 — Travessia longa

| Sentido | Origem | Destino |
|---|---:|---:|
| Ida | `(0, 0)` | `(9, 11)` |
| Volta | `(9, 11)` | `(0, 0)` |

Os testes devem incluir a saída visual do mapa, a rota completa, o custo total e a quantidade de nós fechados em ambos os sentidos.

## Estrutura Esperada

A estrutura abaixo representa uma organização adequada para o código-fonte, embora os arquivos ainda não estejam presentes:

```text
.
├── README.md
├── LICENSE
├── main.c
├── astar.h
├── astar.c
├── assets/
│   └── exemplos-de-saida/
└── *.pdf
```

Funções sugeridas para uma implementação em C:

- leitura e validação das coordenadas;
- cálculo da distância de Manhattan;
- validação de vizinhos dentro dos limites;
- identificação de obstáculos;
- seleção da célula aberta com menor `f`;
- relaxamento dos custos dos vizinhos;
- reconstrução do caminho pelos predecessores;
- geração dos comandos de movimento;
- impressão do mapa e das métricas.

## Compilação e Execução

Após a inclusão do arquivo-fonte em C, uma compilação básica com GCC pode seguir o padrão:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c astar.c -o planejador-astar
```

Execução no Linux, macOS ou Windows com terminal compatível:

```bash
./planejador-astar
```

No Windows, a execução pelo PowerShell pode ser feita com:

```powershell
.\planejador-astar.exe
```

## Tecnologias

- Linguagem C;
- algoritmo A*;
- distância de Manhattan;
- matrizes bidimensionais;
- listas abertas e fechadas;
- encadeamento de predecessores.

## Materiais do Projeto

- [Especificação completa do trabalho](<./Trabalho Computacional_ Planejador de Caminhos em Grid com Algoritmo A_ em C.pdf>)
- [Slides sobre o algoritmo A*](<./Slides Aula 2_ O Algoritmo A_ (A-Estrela) - Matemática Discreta.pdf>)
- [Guia visual e exemplo em grid](<./Guia Visual_ Algoritmo A_ (A-Estrela) — Exemplo das Cidades.pdf>)

## Contexto Acadêmico

- **Instituição:** Instituto Federal do Espírito Santo — Campus Colatina
- **Curso:** Bacharelado em Sistemas de Informação
- **Disciplina:** Matemática Discreta
- **Tema:** Teoria dos Grafos
- **Professor:** Eduardo Max Amaro Amaral

## Licença

Este projeto está licenciado sob a **GNU General Public License v3.0**. Consulte o arquivo [LICENSE](LICENSE) para os termos completos.
