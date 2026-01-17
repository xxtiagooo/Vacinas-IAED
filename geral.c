/**
 * Funções relacionadas com a estrutura geral
 * @file geral.c
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#include "project.h"

/**
 * aloca e inicializa o sistema
 *
 * @return Geral*
 */
Geral *criaGeral() {
    Geral *geral = malloc(sizeof(Geral));
    if (geral == NULL)
        return NULL;
    geral->num_vacinas = 0;
    geral->data.dia = DIA_INICIO;
    geral->data.mes = MES_INICIO;
    geral->data.ano = ANO_INICIO;
    geral->num_inoculacoes = 0;
    return geral;
}

/**
 * copia certos dados do geral para a copia
 *
 * @param geral
 * @param copia
 */
void copiaGeral(Geral *geral, Geral *copia) {
    copia->data = geral->data;
    copia->idioma = geral->idioma;
    copia->num_vacinas = 0;
    copia->num_inoculacoes = 0;
}

/**
 * liberta a memória ocupada pelo sistema
 *
 * @param geral
 */
void libertaGeral(Geral *geral) {
    if (geral == NULL)
        return;
    free(geral);
}

/**
 * atualiza a data do sistema
 *
 * @param geral
 * @param data
 */
void atualizaData(Geral *geral, Data data) {
    geral->data.dia = data.dia;
    geral->data.mes = data.mes;
    geral->data.ano = data.ano;
}