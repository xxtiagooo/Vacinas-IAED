/**
 * Ficheiro com definições e protótipos de funções
 * @file project.h
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#ifndef PROJECT_H
#define PROJECT_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "geral.h"
#include "inoculacao.h"

/* Prótotipos */

int processaComando(Geral *geral, Inoculacao **inoculacao, char *buf);
void criaVacina(Geral *geral, char *buf);
void listaVacinas(Geral *geral, char *buf);
void aplicaDose(Geral *geral, Inoculacao **inoculacao, char *buf);
void retiraDisponibilidade(Geral *geral, char *buf);
void apagaRegisto(Geral *geral, Inoculacao **inoculacao, char *buf);
void listaAplicacoes(Geral *geral, Inoculacao **inoculacao, char *buf);
void avancaTempo(Geral *geral, char *buf);

#endif