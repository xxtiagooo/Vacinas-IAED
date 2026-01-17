/**
 * Informação sobre a data
 * @file data.h
 * @author Tiago Andrês
 * @date 2024-2025
 */

#ifndef DATA_H
#define DATA_H

#include "constantes.h"

/* Estrutura para armazenar a data */
typedef struct data{
    int dia, mes, ano;
} Data;

/* Protótipos */
Data leData(char *buf);
void escreveData(const Data data);
int dataFutura(const Data data1, const Data data2);
int datasIguais(const Data data1, const Data data2);
int verificaFormatoData(const Data data);

#endif