/**
 * Funções relacionadas com verificacoes
 * @file verificacoes.c
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#include "outros.h"
#include <ctype.h>

/**
 * verifica se a data é válida e se é posterior à atual
 *
 * @param geral
 * @param data
 * @return int - TRUE ou FALSE
 */
int verificaData(Geral *geral, const Data data) {
    if (!verificaFormatoData(data) ||
        (!dataFutura(geral->data, data) && !datasIguais(geral->data, data))) {
        geral->idioma ? puts(EINVDATE_PT) : puts(EINVDATE_EN);
        return FALSE;
    }
    return TRUE;
}

/**
 * verifica se o número de doses é positivo
 *
 * @param geral
 * @param doses
 * @return int - TRUE ou FALSE
 */
int verificaDoses(Geral *geral, int doses) {
    if (doses <= 0) {  // doses não positivas
        geral->idioma ? puts(EINVQTD_PT) : puts(EINVQTD_EN);
        return FALSE;
    }
    return TRUE;
}

/**
 *  verifica se é possivel adicionar outra vacina
 *
 * @param geral
 * @return int - TRUE ou FALSE
 */
int verificaVacinas(Geral *geral) {
    if ((geral->num_vacinas + 1) > MAX_VACINAS) {
        geral->idioma ? puts(E2MANYVACS_PT) : puts(E2MANYVACS_EN);
        return FALSE;
    }
    return TRUE;
}

/**
 * verifica se o lote tem tamanho <= 20, letras A-F e algarismos
 *
 * @param geral
 * @param lote
 * @return int - TRUE ou FALSE
 */
int verificaLote(Geral *geral, const char *lote) {
    int tamanho, i;
    const char letras[7] = {'A', 'B', 'C', 'D', 'E', 'F'};

    if (lote == NULL) {
        geral->idioma ? puts(EINVLOTE_PT) : puts(EINVLOTE_EN);
        return FALSE;
    }

    tamanho = strlen(lote);
    if ((tamanho > MAX_LOTE) || (tamanho == 0)) {
        geral->idioma ? puts(EINVLOTE_PT) : puts(EINVLOTE_EN);
        return FALSE;
    }
    for (i = 0; i < tamanho; i++) {
        // se nao for uma letra valida, digito ou '\0', o lote é invalido
        if ((!strchr(letras, lote[i]) && (!isdigit(lote[i])))) {
            geral->idioma ? puts(EINVLOTE_PT) : puts(EINVLOTE_EN);
            return FALSE;
        }
    }
    return TRUE;
}

/**
 * verifica se o lote é novo
 *
 * @param geral
 * @param lote
 * @return int - TRUE ou FALSE
 */
int novoLote(Geral *geral, const char *lote) {
    int i;
    for (i = 0; i < geral->num_vacinas; i++) {
        if (strcmp(geral->vacinas[i].lote, lote) == 0) {
            geral->idioma ? puts(EDUPLOTE_PT) : puts(EDUPLOTE_EN);
            return FALSE;  // ja existe
        }
    }
    return TRUE;
}

/**
 * verifica se o nome é válido
 *
 * @param geral
 * @param nome
 * @return int - TRUE ou FALSE
 */
int verificaNome(Geral *geral, const char *nome) {
    int i, tamanho = strlen(nome);
    if (tamanho > MAX_NOME) {
        geral->idioma ? puts(EINVNAME_PT) : puts(EINVNAME_EN);
        return FALSE;
    }
    for (i = 0; i < tamanho; i++) {
        switch (nome[i]) {
            case ' ':
            case '\t':
            case '\n':
            case '\0':
                geral->idioma ? puts(EINVNAME_PT) : puts(EINVNAME_EN);
                return FALSE;
        }
    }
    return TRUE;
}

/**
 * verifica se o nome é novo
 *
 * @param geral
 * @param nome
 * @return int - TRUE ou FALSE
 */
int novoNome(Geral *geral, const char *nome) {
    int i;
    for (i = 0; i < geral->num_vacinas; i++) {
        if (strcmp(geral->vacinas[i].nome, nome) == 0)
            return FALSE;  // ja existe
    }
    return TRUE;
}

/**
 * verifica se o user é novo
 *
 * @param geral
 * @param inoculacao
 * @param nome_user
 * @return int - TRUE ou FALSE
 */
int novoUtente(const Geral *geral, const Inoculacao *inoculacao,
               const char *nome_user) {
    for (int i = 0; i < geral->num_inoculacoes; i++) {
        if (strcmp(inoculacao[i].nome_user, nome_user) == 0)
            return FALSE;
    }
    return TRUE;
}

/**
 * verifica todos os dados de aplicaDose
 *
 * @param geral
 * @param inoculacao
 * @param user
 * @param nome_vacina
 * @return int - TRUE ou FALSE
 */
int validaAplicacao(Geral *geral, const Inoculacao *inoculacao,
                    const char *user, const char *nome_vacina) {
    // Verifica se a vacina existe
    if (!verificaNome(geral, nome_vacina) || novoNome(geral, nome_vacina)) {
        geral->idioma ? puts(ENOSTOCK_PT) : puts(ENOSTOCK_EN);
        return FALSE;
    }

    // Verifica se usuário já foi vacinado hoje
    if (!novoUtente(geral, inoculacao, user)) {
        Inoculacao *inoculacao_aux = NULL;
        alocaInoculacao(&inoculacao_aux, geral->num_inoculacoes);
        int num_filtradas =
            filtraUser(geral, inoculacao, &inoculacao_aux, user);

        for (int i = 0; i < num_filtradas; i++) {
            if (datasIguais(inoculacao_aux[i].data_aplicacao, geral->data) &&
                strcmp(inoculacao_aux[i].nome_vacina, nome_vacina) == 0) {
                geral->idioma ? puts(EALRVAC_PT) : puts(EALRVAC_EN);
                libertaInoculacoes(inoculacao_aux, num_filtradas);
                return FALSE;
            }
        }
        libertaInoculacoes(inoculacao_aux, num_filtradas);
    }

    return TRUE;
}

/**
 * verifica se o lote já foi aplicado
 *
 * @param geral
 * @param inoculacao
 * @param lote
 * @return int - TRUE ou FALSE
 */
int loteExisteNasInoculacoes(const Geral *geral, const Inoculacao *inoculacao,
                             const char *lote) {
    for (int i = 0; i < geral->num_inoculacoes; i++) {
        if (strcmp(inoculacao[i].lote_vacina, lote) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * verifica todos os dados de apagaRegistos
 *
 * @param geral
 * @param inoculacao
 * @param user
 * @param lote
 * @param data
 * @param conta_input
 * @return int - TRUE ou FALSE
 */
int validaInputApagaRegisto(Geral *geral, const Inoculacao *inoculacao,
                            const char *user, const char *lote,
                            const Data *data, int conta_input) {
    if (novoUtente(geral, inoculacao, user)) {
        geral->idioma ? printf("%s: %s\n", user, ENOUSER_PT)
                      : printf("%s: %s\n", user, ENOUSER_EN);
        return FALSE;
    }
    if ((conta_input >= 2) &&
        (!verificaFormatoData(*data) || dataFutura(geral->data, *data))) {
        geral->idioma ? puts(EINVDATE_PT) : puts(EINVDATE_EN);
        return FALSE;
    }
    if (conta_input == 3 &&
        !loteExisteNasInoculacoes(geral, inoculacao, lote)) {
        geral->idioma ? printf("%s: %s\n", lote, ELOTEINEX_PT)
                      : printf("%s: %s\n", lote, ELOTEINEX_EN);
        return FALSE;
    }

    return TRUE;
}