/**
 * informação sobre vacinas
 * @file vacinas.h
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#ifndef VACINAS_H
#define VACINAS_H

#include "data.h"

/* estrutura das vacinas*/
typedef struct vacina{
    char nome[MAX_NOME + 1];
    char lote[MAX_LOTE + 1];
    Data data;
    int doses_disponiveis;
    int doses_aplicadas;
} Vacina;

/* Protótipos */
void escreveVacina(const Vacina *vacina);
void troca_vac(Vacina *vacina, int indice1, int indice2);
void ordenaLotes(Vacina *vacina, int max);

#endif