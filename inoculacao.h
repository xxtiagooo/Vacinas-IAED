/**
 * informação sobre as inoculações
 * @file inoculacao.h
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#ifndef INOCULACAO_H
#define INOCULACAO_H

#include "data.h"
#include "constantes.h"

/* estrutura das inoculacoes */
typedef struct inoculacao {
    char *nome_user;                /* nome do utente que vai levar a vacina*/
    char nome_vacina[MAX_NOME + 1]; /* nome da vacina aplicada */
    char lote_vacina[MAX_LOTE + 1]; /* lote da vacina aplicada */
    Data data_aplicacao;            /* data da aplicação da vacina */
} Inoculacao;

/* Protótipos */
void alocaInoculacao(Inoculacao **inoculacao, int num_inoculacoes);
void inicializaInoculacao(Inoculacao *inoculacao, int tamanho);
void libertaInoculacoes(Inoculacao *inoculacao, int total);
void escreveInoculacao(const Inoculacao *inoculacao);
void atualizaInoculacao(Inoculacao *inoculacao, const char *user,
                        const char *nome_vacina, const char *lote,
                        const Data data);
void troca_inoc(Inoculacao *inoculacao, int indice1, int indice2);
void ordenaDatas(Inoculacao *inoculacao, int max);

#endif