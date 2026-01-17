/**
 * Funções extra
 * @file outros.c
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 */

#include "outros.h"

/**
 * le o nome do utente do input para uma string
 *
 * @param buf
 * @param user
 */
void leUser(char *buf, char *user) {
    if (buf[0] == '"') {
        buf++;
        int i = 0;
        while (buf[i] != '"' && buf[i] != '\0') {
            user[i] = buf[i];
            i++;
        }
        user[i] = '\0';
        if (buf[i] == '"')
            i++;
        *buf += i + 1;
    } else {
        sscanf(buf, "%65536s", user);
        *buf += strlen(buf) + 1;
    }
}

/**
 * apaga toda a memoria utilizada pelo programa
 *
 * @param geral
 * @param inoculacao
 */
void libertaTudo(Geral *geral, Inoculacao *inoculacao) {
    if (geral == NULL)
        return;
    libertaInoculacoes(inoculacao, geral->num_inoculacoes);
    libertaGeral(geral);
}

/**
 *  coloca o caracter de fim da string
 *
 * @param nome
 */
void removerNewLine(char *nome) {
    int tamanho = strlen(nome);
    if (nome[tamanho - 1] == '\n')
        nome[tamanho - 1] = '\0';
}

/**
 * filtra e escreve as vacinas necessárias
 *
 * @param geral_aux
 */
void listaVacinasFiltradas(Geral *geral_aux) {
    if (geral_aux->num_vacinas > 0) {
        ordenaLotes(geral_aux->vacinas, geral_aux->num_vacinas);
        for (int j = 0; j < geral_aux->num_vacinas; j++) {
            escreveVacina(&geral_aux->vacinas[j]);
        }
    }
}

/**
 * encontra o lote necessario e atualiza a base de dados
 *
 * @param geral
 * @param lote
 * @return int - TRUE ou FALSE, se encontrou ou não
 */
int encontraEAtualizaLote(Geral *geral, const char *lote) {
    for (int i = 0; i < geral->num_vacinas; i++) {
        if (strcmp(geral->vacinas[i].lote, lote) == 0) {
            geral->vacinas[i].doses_disponiveis = 0;
            printf("%d\n", geral->vacinas[i].doses_aplicadas);
            if (geral->vacinas[i].doses_aplicadas == 0) {
                // Mover para o final e decrementar vacinas
                troca_vac(geral->vacinas, i, geral->num_vacinas - 1);
                geral->num_vacinas--;
            }
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * contagem do número de lotes com aquele nome
 *
 * @param geral
 * @param nome
 * @return int
 */
int contaVacinasPorNome(const Geral *geral, const char *nome) {
    int num_matches = 0;
    for (int i = 0; i < geral->num_vacinas; i++) {
        if (strcmp(geral->vacinas[i].nome, nome) == 0)
            num_matches++;
    }
    return num_matches;
}

/**
 * remove a inoculacao e ocupa esse espaço com as que estão à direita
 *
 * @param inoculacao
 * @param indice
 * @param tamanho
 */
void removeItem(Inoculacao **inoculacao, int indice, int tamanho) {
    free((*inoculacao)[indice].nome_user);

    // Mover elementos restantes
    for (int j = indice; j < tamanho - 1; j++) {
        (*inoculacao)[j] = (*inoculacao)[j + 1];
    }
}

/**
 * auxiliar à funcao apagaRegistos
 *
 * @param inoculacao
 * @param num_inoculacoes
 * @param user
 * @param data
 * @param lote
 * @param conta_input
 * @return int - o novo número de inoculacoes do sistema
 */
int removeRegistos(Inoculacao **inoculacao, int num_inoculacoes,
                   const char *user, const Data data, const char *lote,
                   int conta_input) {
    if (*inoculacao == NULL || num_inoculacoes <= 0) {
        return num_inoculacoes;
    }

    int i = 0;
    int removidos = 0;

    while (i < num_inoculacoes - removidos) {
        if ((*inoculacao)[i].nome_user == NULL) {
            i++;
            continue;
        }
        // variaveis com valor TRUE ou FALSE
        int match_user = (strcmp((*inoculacao)[i].nome_user, user) == 0);
        int match_date = (conta_input < 2 ||
                          datasIguais((*inoculacao)[i].data_aplicacao, data));
        int match_lote = (conta_input < 3 ||
                          strcmp((*inoculacao)[i].lote_vacina, lote) == 0);

        if (match_user && match_date && match_lote) {
            removeItem(inoculacao, i, num_inoculacoes - removidos);
            removidos++;
        } else
            i++;
    }

    return num_inoculacoes - removidos;
}

/**
 * le o input da função aplicaDose
 *
 * @param buf
 * @param user
 * @param nome_vacina
 * @return int
 */
int leInputAplicaDose(char *buf, char **user, char *nome_vacina) {
    *user = malloc(BUFMAX * sizeof(char));
    if (*user == NULL)
        return FALSE;

    buf += 2;  // Saltar comando e espaço

    // Ler user
    if (buf[0] == '"') {
        buf++;
        int i = 0;
        while (buf[i] != '"' && buf[i] != '\0') {
            (*user)[i] = buf[i];
            i++;
        }
        (*user)[i] = '\0';
        if (buf[i] == '"')
            i++;
        buf += i + 1;
    } else {
        sscanf(buf, "%65536s", *user);
        buf += strlen(*user) + 1;
    }
    sscanf(buf, "%51s", nome_vacina);

    return TRUE;
}

/**
 * atualiza o stock depois de aplicar uma vacina
 *
 * @param geral
 * @param geral_aux
 * @param indice
 */
void atualizaStock(Geral *geral, Geral *geral_aux, int indice) {
    geral_aux->vacinas[indice].doses_aplicadas++;
    geral_aux->vacinas[indice].doses_disponiveis--;

    for (int j = 0; j < geral->num_vacinas; j++) {
        if (strcmp(geral->vacinas[j].lote, geral_aux->vacinas[indice].lote) ==
            0) {
            geral->vacinas[j].doses_aplicadas =
                geral_aux->vacinas[indice].doses_aplicadas;
            geral->vacinas[j].doses_disponiveis =
                geral_aux->vacinas[indice].doses_disponiveis;
            break;
        }
    }
}

/**
 * se houver vacina disponivel, aplica-a ao utente
 *
 * @param geral
 * @param inoculacao
 * @param user
 * @param nome_vacina
 * @return int
 */
int aplicaVacinaDisponivel(Geral *geral, Inoculacao *inoculacao,
                           const char *user, const char *nome_vacina) {
    Geral *geral_aux = filtraNomes(geral, nome_vacina);
    if (geral_aux == NULL)
        return FALSE;

    for (int i = 0; i < geral_aux->num_vacinas; i++) {
        if (geral_aux->vacinas[i].doses_disponiveis > 0 &&
            dataFutura(geral->data, geral_aux->vacinas[i].data)) {
            atualizaInoculacao(&inoculacao[geral->num_inoculacoes], user,
                               nome_vacina, geral_aux->vacinas[i].lote,
                               geral->data);
            geral->num_inoculacoes++;
            printf("%s\n", geral_aux->vacinas[i].lote);
            atualizaStock(geral, geral_aux, i);
            libertaGeral(geral_aux);
            return TRUE;
        }
    }
    libertaGeral(geral_aux);
    return FALSE;
}

/**
 * le o input do apagaRegisto
 *
 * @param buf
 * @param user
 * @param lote
 * @param data
 * @return int - numero de informações no input (nome, data, lote)
 */
int processaInputApagaRegisto(char *buf, char **user, char *lote, Data *data) {
    if ((*user = malloc(BUFMAX * sizeof(char))) == NULL)
        return 0;

    int conta_input = 1, i = 0;
    buf += 2;

    if (buf[0] == '"') {
        buf++;
        while (buf[i] != '"' && buf[i] != '\0') {
            (*user)[i] = buf[i];
            i++;
        }
        (*user)[i] = '\0';
        if (buf[i] == '"')
            i++;
        buf += i;
    } else {
        sscanf(buf, "%65535s", *user);
        buf += strlen(*user);
    }

    while (*buf == ' ')
        buf++;
    if (*buf != '\n') {
        *data = leData(buf);
        conta_input++;
        buf += strcspn(buf, " \n");
        while (*buf == ' ')
            buf++;
        if (*buf != '\n') {
            sscanf(buf, "%21s", lote);
            conta_input++;
        }
    }
    return conta_input;
}

/**
 * cria um novo geral apenas com aquela vacina
 *
 * @param geral
 * @param nome
 * @return Geral* - aepnas com os lotes com esse nome
 */
Geral *filtraNomes(Geral *geral, const char *nome) {
    Geral *geral_aux = malloc(sizeof(Geral));

    if (geral_aux == NULL) {
        geral->idioma ? puts(ENOMEMORY_PT) : puts(ENOMEMORY_EN);
        return NULL;
    }
    copiaGeral(geral, geral_aux);

    int num_matches = contaVacinasPorNome(geral, nome);

    if (num_matches == 0)
        return geral_aux;

    // se tiverem o mesmo nome, atualiza geral auxiliar
    for (int j = 0; j < geral->num_vacinas; j++) {
        if (strcmp(geral->vacinas[j].nome, nome) == 0) {
            strcpy(geral_aux->vacinas[geral_aux->num_vacinas].nome,
                   geral->vacinas[j].nome);
            strcpy(geral_aux->vacinas[geral_aux->num_vacinas].lote,
                   geral->vacinas[j].lote);
            geral_aux->vacinas[geral_aux->num_vacinas].data =
                geral->vacinas[j].data;
            geral_aux->vacinas[geral_aux->num_vacinas].doses_disponiveis =
                geral->vacinas[j].doses_disponiveis;
            geral_aux->vacinas[geral_aux->num_vacinas].doses_aplicadas =
                geral->vacinas[j].doses_aplicadas;
            geral_aux->num_vacinas++;
        }
    }
    ordenaLotes(geral_aux->vacinas, geral_aux->num_vacinas);
    return geral_aux;
}

/**
 * filtra as aplicações daquele user
 *
 * @param geral
 * @param inoculacao
 * @param inoculacao_aux
 * @param user
 * @return int - número de aplicações do user
 */
int filtraUser(Geral *geral, const Inoculacao *inoculacao,
               Inoculacao **inoculacao_aux, const char *user) {
    int num_matches = 0;

    if (*inoculacao_aux == NULL) {
        geral->idioma ? puts(ENOMEMORY_PT) : puts(ENOMEMORY_EN);
        return 0;
    }

    // se tiverem o mesmo nome, atualiza geral auxiliar
    for (int i = 0; i < geral->num_inoculacoes; i++) {
        if ((inoculacao[i].nome_user != NULL) &&
            (strcmp(inoculacao[i].nome_user, user) == 0)) {
            atualizaInoculacao(
                &(*inoculacao_aux)[num_matches++], inoculacao[i].nome_user,
                inoculacao[i].nome_vacina, inoculacao[i].lote_vacina,
                inoculacao[i].data_aplicacao);
        }
    }

    if (num_matches == 0) {
        libertaInoculacoes(*inoculacao_aux, num_matches);
        return 0;
    }

    ordenaDatas(*inoculacao_aux, num_matches);
    return num_matches;
}

/**
 * lista todas as vacinas armazenadas
 * 
 * @param geral 
 */
void listaTodasVacinas(Geral *geral) {
    if (geral->num_vacinas > 0) {
        ordenaLotes(geral->vacinas, geral->num_vacinas);
        for (int i = 0; i < geral->num_vacinas; i++)
            escreveVacina(&geral->vacinas[i]);
    }
}