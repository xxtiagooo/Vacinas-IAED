/**
 * Outras funções
 * @file outros.h
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#ifndef OUTROS_H
#define OUTROS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "geral.h"

/* Protótipos */
void leUser(char *buf, char *user);
void libertaTudo(Geral *geral, Inoculacao *inoculacao);
void removerNewLine(char *nome);
void listaVacinasFiltradas(Geral *geral_aux);
int encontraEAtualizaLote(Geral *geral, const char *lote);
int contaVacinasPorNome(const Geral *geral, const char *nome);
void removeItem(Inoculacao **inoculacao, int indice, int tamanho);
int removeRegistos(Inoculacao **inoculacao, int num_inoculacoes,
                   const char *user, const Data data, const char *lote,
                   int conta_input);
int leInputAplicaDose(char *buf, char **user, char *nome_vacina);
void atualizaStock(Geral *geral, Geral *geral_aux, int indice);
int aplicaVacinaDisponivel(Geral *geral, Inoculacao *inoculacao,
                           const char *user, const char *nome_vacina);
int processaInputApagaRegisto(char *buf, char **user, char *lote, Data *data);
Geral *filtraNomes(Geral *geral, const char *nome);
int filtraUser(Geral *geral, const Inoculacao *inoculacao,
               Inoculacao **inoculacao_aux, const char *user);
void listaTodasVacinas(Geral *geral);

#endif