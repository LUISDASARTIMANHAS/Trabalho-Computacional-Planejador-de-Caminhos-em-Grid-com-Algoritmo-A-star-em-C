/**
 * @file main.c
 * @brief Executa os 4 cenarios obrigatorios do trabalho e permite entrada personalizada.
 *
 * Compilacao (a partir da raiz do projeto):
 *   gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude main.c libs/astar.c libs/relatorio.c -o planejador-astar
 */

#include "astar.h"
#include "relatorio.h"
#include <stdio.h>

typedef struct {
    const char *titulo;
    int rA;
    int cA;
    int rB;
    int cB;
} CenarioTeste;

/**
 * @brief Roda um cenario de teste e imprime seu relatorio no terminal.
 *
 * @param grid Mapa oficial 10x12.
 * @param cenario Dados do teste (titulo e coordenadas).
 */
static void rodar_cenario(const int grid[GRID_LINHAS][GRID_COLUNAS], CenarioTeste cenario) {
    ResultadoAStar res;
    printf(">>> %s <<<\n", cenario.titulo);
    executar_astar(grid, cenario.rA, cenario.cA, cenario.rB, cenario.cB, &res);
    imprimir_relatorio_astar(grid, cenario.rA, cenario.cA, cenario.rB, cenario.cB, &res);
}

/**
 * @brief Executa os 4 cenarios obrigatorios definidos na especificacao (ida e volta).
 *
 * @param grid Mapa oficial 10x12.
 */
static void executar_cenarios_obrigatorios(const int grid[GRID_LINHAS][GRID_COLUNAS]) {
    static const CenarioTeste cenarios[4] = {
        {"Teste 1 - Caminho com contorno (Ida A -> B)", 0, 0, 4, 5},
        {"Teste 1 - Caminho com contorno (Volta B -> A)", 4, 5, 0, 0},
        {"Teste 2 - Travessia longa (Ida A -> B)", 0, 0, 9, 11},
        {"Teste 2 - Travessia longa (Volta B -> A)", 9, 11, 0, 0}
    };

    for (int i = 0; i < 4; i++) {
        rodar_cenario(grid, cenarios[i]);
    }
}

/**
 * @brief Le pares opcionais de origem/destino da entrada padrao (stdin) e executa a busca.
 *
 * @param grid Mapa oficial 10x12.
 */
static void processar_entrada_padrao(const int grid[GRID_LINHAS][GRID_COLUNAS]) {
    int rA, cA, rB, cB;
    while (scanf("%d %d", &rA, &cA) == 2 && scanf("%d %d", &rB, &cB) == 2) {
        CenarioTeste entrada_custom = {"Consulta personalizada (stdin)", rA, cA, rB, cB};
        rodar_cenario(grid, entrada_custom);
    }
}

int main(void) {
    int mapa[GRID_LINHAS][GRID_COLUNAS];
    carregar_mapa_oficial(mapa);

    executar_cenarios_obrigatorios((const int (*)[GRID_COLUNAS])mapa);
    processar_entrada_padrao((const int (*)[GRID_COLUNAS])mapa);

    return 0;
}
