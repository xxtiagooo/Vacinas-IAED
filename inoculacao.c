/**
 * Funções relacionadas com as inoculacoes
 * @file inoculacao.c
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#include "inoculacao.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 * aloca espaço para mais inoculações
 *
 * @param inoculacao
 * @param num_inoculacoes
 */
void alocaInoculacao(Inoculacao **inoculacao, int num_inoculacoes) {
    if (num_inoculacoes <= 0)
        return;
    if (*inoculacao == NULL) {
        *inoculacao = malloc(num_inoculacoes * sizeof(Inoculacao));
        if (*inoculacao == NULL) {
            return;
        }
        inicializaInoculacao(*inoculacao, num_inoculacoes);
    } else {
        Inoculacao *temp =
            realloc(*inoculacao, num_inoculacoes * sizeof(Inoculacao));
        if (temp == NULL) {
            return;
        }
        *inoculacao = temp;
        inicializaInoculacao(&(*inoculacao)[num_inoculacoes - 1], 1);
    }
}

/**
 * inicializa todos os parametros a 0
 *
 * @param inoculacao
 * @param tamanho
 */
void inicializaInoculacao(Inoculacao *inoculacao, int tamanho) {
    if (inoculacao == NULL) {
        return;
    }
    for (int i = 0; i < tamanho; i++) {
        inoculacao[i].nome_user = NULL;
        inoculacao[i].lote_vacina[0] = '\0';
        inoculacao[i].data_aplicacao.dia = 0;
        inoculacao[i].data_aplicacao.mes = 0;
        inoculacao[i].data_aplicacao.ano = 0;
    }
}

/**
 * remove todas as inoculacoes
 *
 * @param inoculacao
 * @param total
 */
void libertaInoculacoes(Inoculacao *inoculacao, int total) {
    if (inoculacao == NULL)
        return;
    for (int i = 0; i < total; i++) {
        if (inoculacao[i].nome_user != NULL) {
            free(inoculacao[i].nome_user);
            inoculacao[i].nome_user = NULL;
        }
    }
    free(inoculacao);
}

/**
 * escreve toda a informação das inoculações
 *
 * @param inoculacao
 */
void escreveInoculacao(const Inoculacao *inoculacao) {
    printf("%s %s ", inoculacao->nome_user, inoculacao->lote_vacina);
    escreveData(inoculacao->data_aplicacao);
    putchar('\n');
}

/**
 * atualiza a base de dados das inoculações
 *
 * @param inoculacao
 * @param user
 * @param nome_vacina
 * @param lote
 * @param data
 */
void atualizaInoculacao(Inoculacao *inoculacao, const char *user,
                        const char *nome_vacina, const char *lote,
                        const Data data) {
    (*inoculacao).nome_user = strdup(user);
    strcpy((*inoculacao).nome_vacina, nome_vacina);
    strcpy((*inoculacao).lote_vacina, lote);
    (*inoculacao).data_aplicacao = data;
}

/**
 * troca a posição de duas inoculações
 *
 * @param inoculacao
 * @param indice1
 * @param indice2
 */
void troca_inoc(Inoculacao *inoculacao, int indice1, int indice2) {
    Inoculacao temp;
    temp = inoculacao[indice1];
    inoculacao[indice1] = inoculacao[indice2];
    inoculacao[indice2] = temp;
}


/**
 * ordena as inoculações com base na data de aplicação
 *
 * @param inoculacao
 * @param max
 */
void ordenaDatas(Inoculacao *inoculacao, int max) {
    if (inoculacao == NULL || max <= 0)
        return;
    for (int i = 0; i < max - 1; i++) {
        int trocou = FALSE;
        for (int j = 0; j < max - i - 1; j++) {
            if (!dataFutura(inoculacao[j].data_aplicacao,
                            inoculacao[j + 1].data_aplicacao)) {
                if (datasIguais(inoculacao[j].data_aplicacao,
                                inoculacao[j + 1].data_aplicacao))
                    continue;
                troca_inoc(inoculacao, j, j + 1);
                trocou = TRUE;
            }
        }
        // se não trocou nada, já está ordenado
        if (!trocou)
            break;
    }
}
