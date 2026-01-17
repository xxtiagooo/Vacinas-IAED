/**
 * informacao sobre o sistema
 * @file geral.h
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#ifndef GERAL_H
#define GERAL_H

#include "data.h"
#include "vacinas.h"
#include "inoculacao.h"

/* toda a informacao sobre o sistema */
typedef struct geral {
    int num_vacinas;     /* número de vacinas registadas */
    int num_inoculacoes; /* número de vacinas aplicadas */
    int idioma;          /* inteiro a guardar o idioma (PT - 1, EN - 0) */
    Data data;           /* data do sitema */
    Vacina vacinas[MAX_VACINAS + 1]; /* vetor com as vacinas */
} Geral;

/* Protótipos */
Geral *criaGeral();
void copiaGeral(Geral *geral, Geral *copia);
void libertaGeral(Geral *geral);
void atualizaData(Geral *geral, Data data);

#endif