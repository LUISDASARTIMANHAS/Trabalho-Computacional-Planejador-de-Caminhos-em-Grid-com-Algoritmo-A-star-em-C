/**
 * @file astar.h
 * @brief Interface do planejador de caminhos em grid 2D utilizando o algoritmo A* (A-Estrela).
 *
 * Disciplina: Matematica Discreta (Teoria dos Grafos) - IFES Campus Colatina
 * Padrao: C11
 */

#ifndef ASTAR_H
#define ASTAR_H

#define GRID_LINHAS 10
#define GRID_COLUNAS 12

/**
 * @brief Status possivel ao executar uma busca A* no grid.
 */
typedef enum {
    ASTAR_CAMINHO_ENCONTRADO = 0,
    ASTAR_ENTRADA_INVALIDA,
    ASTAR_SEM_CAMINHO
} StatusAStar;

/**
 * @brief Representa uma celula do grid e seus estados durante o algoritmo A*.
 */
typedef struct {
    int r;       /**< Linha da celula no grid. */
    int c;       /**< Coluna da celula no grid. */
    int g;       /**< Custo real acumulado desde a origem A. */
    int h;       /**< Heuristica de Manhattan ate o destino B. */
    int f;       /**< Custo total estimado: f = g + h. */
    int pai_r;   /**< Linha da celula predecessora no caminho. */
    int pai_c;   /**< Coluna da celula predecessora no caminho. */
    int aberta;  /**< 1 se esta na Lista Aberta, 0 caso contrario. */
    int fechada; /**< 1 se ja foi expandida (Lista Fechada), 0 caso contrario. */
} Celula;

/**
 * @brief Armazena o resultado completo de uma execucao do algoritmo A*.
 */
typedef struct {
    StatusAStar status;                         /**< Resultado da busca. */
    int custo_total;                            /**< Custo minimo em passos (g no destino). */
    int nos_fechados;                           /**< Total de celulas expandidas/fechadas. */
    int qtd_passos;                             /**< Quantidade de celulas na rota (inclui A e B). */
    int rota_r[GRID_LINHAS * GRID_COLUNAS];     /**< Sequencia de linhas da rota reconstruida. */
    int rota_c[GRID_LINHAS * GRID_COLUNAS];     /**< Sequencia de colunas da rota reconstruida. */
    int no_caminho[GRID_LINHAS][GRID_COLUNAS];  /**< Marcador 1 para celulas pertencentes a rota. */
} ResultadoAStar;

/**
 * @brief Carrega o mapa oficial de referencia 10x12 (0 = livre, 1 = obstaculo).
 *
 * @param destino Matriz de saida de dimensao [GRID_LINHAS][GRID_COLUNAS].
 */
void carregar_mapa_oficial(int destino[GRID_LINHAS][GRID_COLUNAS]);

/**
 * @brief Calcula a distancia de Manhattan entre duas coordenadas do grid.
 *
 * @param r1 Linha inicial.
 * @param c1 Coluna inicial.
 * @param r2 Linha do destino.
 * @param c2 Coluna do destino.
 * @return int Distancia de Manhattan |r1 - r2| + |c1 - c2|.
 */
int heuristica_manhattan(int r1, int c1, int r2, int c2);

/**
 * @brief Executa o algoritmo A* com vizinhanca ortogonal de 4 direcoes.
 *
 * @param grid Matriz do mapa (0 = livre, 1 = obstaculo).
 * @param rA Linha da origem A.
 * @param cA Coluna da origem A.
 * @param rB Linha do destino B.
 * @param cB Coluna do destino B.
 * @param resultado Ponteiro para estrutura que recebera metricas e rota.
 */
void executar_astar(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB,
    ResultadoAStar *resultado
);

#endif /* ASTAR_H */
