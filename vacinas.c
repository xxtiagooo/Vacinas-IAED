/**
 * Funções relacionadas com vacinas
 * @file vacinas.c
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#include "vacinas.h"

#include <stdio.h>
#include <string.h>

/**
 * escreve toda a informação sobre a vacina
 *
 * @param vacina
 */
void escreveVacina(const Vacina *vacina) {
    printf("%s %s ", vacina->nome, vacina->lote);
    escreveData(vacina->data);
    printf(" %d %d\n", vacina->doses_disponiveis, vacina->doses_aplicadas);
}

/**
 * troca a posição de duas vacinas
 *
 * @param vacina
 * @param indice1
 * @param indice2
 */
void troca_vac(Vacina *vacina, int indice1, int indice2) {
    Vacina temp;
    temp = vacina[indice1];
    vacina[indice1] = vacina[indice2];
    vacina[indice2] = temp;
}

/**
 * ordena os lotes com base na data de validade e alfabeticamente
 *
 * @param vacina
 * @param max
 */
void ordenaLotes(Vacina *vacina, int max) {
    for (int i = 0; i < max - 1; i++) {
        int trocou = FALSE;
        for (int j = 0; j < max - i - 1; j++) {
            // se as datas forem iguais, ordenar o nome alfabeticamente
            if (datasIguais(vacina[j].data, vacina[j + 1].data)) {
                // se nome[j+1] vem depois de nome[j], trocar
                if (strcmp(vacina[j].lote, vacina[j + 1].lote) > 0) {
                    troca_vac(vacina, j, j + 1);
                    trocou = TRUE;
                }
                // ver se é estritamente no futuro
            } else if (dataFutura(vacina[j + 1].data, vacina[j].data)) {
                troca_vac(vacina, j, j + 1);
                trocou = TRUE;
            }
        }
        // se não trocou nada, já está ordenado
        if (!trocou)
            break;
    }
}