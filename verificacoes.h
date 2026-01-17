/**
 * informação sobre as funções de verificação
 * @file verificacoes.h
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#ifndef VERIFICACOES_H
#define VERIFICACOES_H

#include "geral.h"
#include "inoculacao.h"

/* Protótipos */
int verificaData(Geral *geral, const Data data);
int verificaDoses(Geral *geral, int doses);
int verificaVacinas(Geral *geral);
int verificaLote(Geral *geral, const char *lote);
int novoLote(Geral *geral, const char *lote);
int verificaNome(Geral *geral, const char *nome);
int novoNome(Geral *geral, const char *nome);
int novoUtente(const Geral *geral, const Inoculacao *inoculacao,
               const char *nome_user);
int validaAplicacao(Geral *geral, const Inoculacao *inoculacao,
                    const char *user, const char *nome_vacina);
int loteExisteNasInoculacoes(const Geral *geral, const Inoculacao *inoculacao,
                             const char *lote);
int validaInputApagaRegisto(Geral *geral, const Inoculacao *inoculacao,
                            const char *user, const char *lote,
                            const Data *data, int conta_input);

#endif