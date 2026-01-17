/**
 * Funções relacionadas com data
 * @file data.c
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#include "data.h"

#include <stdio.h>

#include "constantes.h"

/**
 * le a data do input
 *
 * @param buf
 * @return Data - data lida
 */
Data leData(char *buf) {
    Data data = {0, 0, 0};
    sscanf(buf, "%d-%d-%d", &data.dia, &data.mes, &data.ano);
    return data;
}

/**
 * escreve a data
 *
 * @param data
 */
void escreveData(const Data data) {
    printf("%02d-%02d-%04d", data.dia, data.mes, data.ano);
}

/**
 * verifica se a data 2 é futura à data 1
 *
 * @param data1
 * @param data2
 * @return int - TRUE ou FALSE
 */
int dataFutura(const Data data1, const Data data2) {
    if (data2.ano > data1.ano)
        return TRUE;
    if (data2.ano < data1.ano)
        return FALSE;

    if (data2.mes > data1.mes)
        return TRUE;
    if (data2.mes < data1.mes)
        return FALSE;

    return (data2.dia > data1.dia);
}

/**
 * verifica se as duas datas sao iguais
 *
 * @param data1
 * @param data2
 * @return int - TRUE ou FALSE
 */
int datasIguais(const Data data1, const Data data2) {
    return ((data1.ano == data2.ano) && (data1.mes == data2.mes) &&
            (data1.dia == data2.dia));
}

/**
 * verifica se a data é valida
 *
 * @param data
 * @return int - TRUE ou FALSE
 */
int verificaFormatoData(const Data data) {
    const int dias_mes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (data.mes < 1 || data.mes > 12 || data.dia < 1 || data.ano < 2025 ||
        data.dia > dias_mes[data.mes - 1])
        return FALSE;
    return TRUE;
}
