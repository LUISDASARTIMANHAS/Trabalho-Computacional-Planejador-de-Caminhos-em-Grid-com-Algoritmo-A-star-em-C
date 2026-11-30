/**
 * @file exportador.c
 * @brief Serializacao do grid, rotas e historico passo a passo do A* para JavaScript local.
 */

#include "exportador.h"

/**
 * @brief Escreve uma string JSON escapando aspas e barras invertidas.
 */
static void escrever_string_json(FILE *f, const char *texto) {
    fputc('"', f);
    for (const char *p = texto; *p != '\0'; p++) {
        if (*p == '"' || *p == '\\') {
            fputc('\\', f);
        }
        fputc(*p, f);
    }
    fputc('"', f);
}

/**
 * @brief Serializa uma matriz inteira [GRID_LINHAS][GRID_COLUNAS] em JSON.
 */
static void escrever_matriz_int(FILE *f, const int mat[GRID_LINHAS][GRID_COLUNAS]) {
    fputc('[', f);
    for (int r = 0; r < GRID_LINHAS; r++) {
        fputc('[', f);
        for (int c = 0; c < GRID_COLUNAS; c++) {
            fprintf(f, "%d", mat[r][c]);
            if (c < GRID_COLUNAS - 1) {
                fputc(',', f);
            }
        }
        fputc(']', f);
        if (r < GRID_LINHAS - 1) {
            fputc(',', f);
        }
    }
    fputc(']', f);
}

/**
 * @brief Serializa uma matriz de estados (unsigned char) em JSON.
 */
static void escrever_matriz_estado(FILE *f, const unsigned char mat[GRID_LINHAS][GRID_COLUNAS]) {
    fputc('[', f);
    for (int r = 0; r < GRID_LINHAS; r++) {
        fputc('[', f);
        for (int c = 0; c < GRID_COLUNAS; c++) {
            fprintf(f, "%u", (unsigned int)mat[r][c]);
            if (c < GRID_COLUNAS - 1) {
                fputc(',', f);
            }
        }
        fputc(']', f);
        if (r < GRID_LINHAS - 1) {
            fputc(',', f);
        }
    }
    fputc(']', f);
}

/**
 * @brief Serializa a rota final como array de pares [r, c].
 */
static void escrever_rota(FILE *f, const ResultadoAStar *res) {
    fputc('[', f);
    for (int i = 0; i < res->qtd_passos; i++) {
        fprintf(f, "[%d,%d]", res->rota_r[i], res->rota_c[i]);
        if (i < res->qtd_passos - 1) {
            fputc(',', f);
        }
    }
    fputc(']', f);
}

/**
 * @brief Serializa o historico de passos da busca A*.
 */
static void escrever_passos(FILE *f, const HistoricoBusca *hist) {
    fputc('[', f);
    if (hist) {
        for (int i = 0; i < hist->total_passos; i++) {
            const PassoBusca *p = &hist->passos[i];
            fprintf(f, "{\"atual\":[%d,%d],\"estado\":", p->atual_r, p->atual_c);
            escrever_matriz_estado(f, p->estado);
            fprintf(f, ",\"g\":");
            escrever_matriz_int(f, p->g);
            fprintf(f, ",\"h\":");
            escrever_matriz_int(f, p->h);
            fprintf(f, ",\"f\":");
            escrever_matriz_int(f, p->f);
            fputc('}', f);
            if (i < hist->total_passos - 1) {
                fputc(',', f);
            }
        }
    }
    fputc(']', f);
}

int exportador_iniciar(
    ExportadorJS *exp,
    const char *caminho,
    const int grid[GRID_LINHAS][GRID_COLUNAS]
) {
    exp->arquivo = fopen(caminho, "w");
    exp->qtd_execucoes = 0;

    if (!exp->arquivo) {
        return 0;
    }

    fprintf(exp->arquivo, "/* Gerado automaticamente pelo planejador A* em C */\n");
    fprintf(exp->arquivo, "window.ASTAR_DADOS = {\n  \"grid\": ");
    escrever_matriz_int(exp->arquivo, grid);
    fprintf(exp->arquivo, ",\n  \"execucoes\": [\n");
    return 1;
}

void exportador_registrar_execucao(
    ExportadorJS *exp,
    const char *titulo,
    int rA,
    int cA,
    int rB,
    int cB,
    const ResultadoAStar *res,
    const HistoricoBusca *hist
) {
    if (!exp || !exp->arquivo) {
        return;
    }

    if (exp->qtd_execucoes > 0) {
        fprintf(exp->arquivo, ",\n");
    }

    fprintf(exp->arquivo, "    {\n      \"titulo\": ");
    escrever_string_json(exp->arquivo, titulo);
    fprintf(exp->arquivo, ",\n      \"origem\": [%d, %d],\n      \"destino\": [%d, %d],\n",
            rA, cA, rB, cB);
    fprintf(exp->arquivo, "      \"status\": %d,\n      \"custo_total\": %d,\n",
            (int)res->status, res->custo_total);
    fprintf(exp->arquivo, "      \"nos_fechados\": %d,\n      \"rota\": ",
            res->nos_fechados);
    escrever_rota(exp->arquivo, res);
    fprintf(exp->arquivo, ",\n      \"passos\": ");
    escrever_passos(exp->arquivo, hist);
    fprintf(exp->arquivo, "\n    }");
    fflush(exp->arquivo);

    exp->qtd_execucoes++;
}

void exportador_finalizar(ExportadorJS *exp) {
    if (!exp || !exp->arquivo) {
        return;
    }

    fprintf(exp->arquivo, "\n  ]\n};\n");
    fclose(exp->arquivo);
    exp->arquivo = NULL;
}
