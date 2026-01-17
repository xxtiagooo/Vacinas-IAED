/**
 * defines e erros
 * @file constantes.h
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#ifndef CONSTANTES_H
#define CONSTANTES_H

/* constantes */

#define MAX_LOTE 20       // tamanho maximo do lote
#define MAX_NOME 50       // espaço maximo do nome da vacina
#define MAX_VACINAS 1000  // maximo de vacinas
#define BUFMAX 65535      // espaço maximo do input
#define DIA_INICIO 1      // dia da data inicial do sistema
#define MES_INICIO 1      // mes da data inicial do sistema
#define ANO_INICIO 2025   // ano da data inicial do sistema

#define TRUE 1
#define FALSE 0

#define PT 1
#define EN 0

/* Erros em Português e Inglês */

#define E2MANYVACS_PT "demasiadas vacinas"
#define E2MANYVACS_EN "too many vaccines"  // excedeu o limite de vacinas

#define EDUPLOTE_PT "número de lote duplicado"
#define EDUPLOTE_EN "duplicate batch number"  // lote repetido

#define EINVLOTE_PT "lote inválido"
#define EINVLOTE_EN "invalid batch"  // lote inválido

#define EINVNAME_PT "nome inválido"
#define EINVNAME_EN "invalid name"  // nome invalido

#define EINVDATE_PT "data inválida"
#define EINVDATE_EN "invalid date"  // data antes da atual ou inválida

#define EINVQTD_PT "quantidade inválida"
#define EINVQTD_EN "invalid quantity"  // numero de doses negativo

#define ENOVAC_PT "vacina inexistente"
#define ENOVAC_EN "no such vaccine"  // vacina não existe

#define ENOSTOCK_PT "esgotado"
#define ENOSTOCK_EN "no stock"  // não há stock dessa vacina

#define EALRVAC_PT "já vacinado"
#define EALRVAC_EN "already vaccinated"  // utente já vacinado

#define ELOTEINEX_PT "lote inexistente"
#define ELOTEINEX_EN "no such batch"  // lote não existe

#define ENOUSER_PT "utente inexistente"
#define ENOUSER_EN "no such user"  // o utente não existe

#define ENOMEMORY_PT "sem memória"
#define ENOMEMORY_EN "no memory."  // excedeu o limite de memoria

#endif