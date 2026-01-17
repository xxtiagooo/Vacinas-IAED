/**
 * Sistema de gestão de vacinas e as suas inoculações
 * @file project.c
 * @author Tiago Andrês (ist1113875)
 * @date 2024-2025
 *
 * * Contém as funções que implementam os comandos do sistema:
 * - c: cria vacina
 * - l: lista vacinas
 * - a: aplica dose
 * - r: retira disponibilidade
 * - d: apaga registo
 * - u: lista aplicações
 * - t: avança tempo
 */

#include "project.h"
#include "outros.h"
#include "verificacoes.h"
#include <stdio.h>
#include <stdlib.h>

/**
 *
 * @param argc
 * @param argv
 * @return int - EXIT_SUCCESS ou EXIT_FAILURE
 */
int main(int argc, const char *argv[]) {
    char buf[BUFMAX];
    Geral *geral = criaGeral();
    Inoculacao *inoculacao = malloc(sizeof(Inoculacao));

    if ((geral == NULL) || (inoculacao == NULL))
        return EXIT_FAILURE;

    alocaInoculacao(&inoculacao, geral->num_inoculacoes);
    geral->idioma = ((argc > 1) && strcmp(argv[1], "pt") == 0) ? PT : EN;

    while (fgets(buf, BUFMAX, stdin)) {
        if (!processaComando(geral, &inoculacao, buf))
            break;
    }
    libertaTudo(geral, inoculacao);
    return EXIT_SUCCESS;
}

/**
 * pega no input do utilizador e manda para a função indicada
 *
 * @param geral
 * @param inoculacao
 * @param buf
 * @return int - TRUE para continuar o programa e FALSE para acabar
 */
int processaComando(Geral *geral, Inoculacao **inoculacao, char *buf) {
    switch (buf[0]) {
        case 'q':
            return FALSE;
        case 'c':  // cria nova vacina
            criaVacina(geral, buf);
            return TRUE;
        case 'l':  // lista as vacinas existentes
            listaVacinas(geral, buf);
            return TRUE;
        case 'a':  // aplica dose de vacina a um user
            aplicaDose(geral, inoculacao, buf);
            return TRUE;
        case 'r':  // retira a disponibilidade de uma vacina
            retiraDisponibilidade(geral, buf);
            return TRUE;
        case 'd':  // apaga registo de aplicações de uma vacina
            apagaRegisto(geral, inoculacao, buf);
            return TRUE;
        case 'u':  // lista as aplicações
            listaAplicacoes(geral, inoculacao, buf);
            return TRUE;
        case 't':  // avança o tempo simulado
            avancaTempo(geral, buf);
            return TRUE;
        default:  // passa comando desconhecido
            return TRUE;
    }
}

/**
 * comando 'c'
 * cria e armazena a informação sobre uma vacina
 * @param geral - base de dados do sistema
 * @param buf - input do stdin
 */
void criaVacina(Geral *geral, char *buf) {
    char novo_lote[MAX_LOTE + 1];
    char novo_nome[MAX_NOME + 1];
    Data novo_data;
    int novo_doses;

    buf += 2;  // saltar espaco
    sscanf(buf, "%21s %d-%d-%d %d %51s", novo_lote, &novo_data.dia,
           &novo_data.mes, &novo_data.ano, &novo_doses, novo_nome);

    // verificacoes e atribuicoes
    if (verificaVacinas(geral) && novoLote(geral, novo_lote) &&
        verificaLote(geral, novo_lote) && verificaNome(geral, novo_nome) &&
        verificaData(geral, novo_data) && verificaDoses(geral, novo_doses)) {
        // atualizar
        geral->vacinas[geral->num_vacinas].doses_aplicadas = 0;
        strcpy(geral->vacinas[geral->num_vacinas].nome, novo_nome);
        strcpy(geral->vacinas[geral->num_vacinas].lote, novo_lote);
        geral->vacinas[geral->num_vacinas].data = novo_data;
        geral->vacinas[geral->num_vacinas].doses_disponiveis = novo_doses;

        printf("%s\n", geral->vacinas[geral->num_vacinas].lote);
        geral->num_vacinas++;  // aumentar o número de vacinas no sistema
    }
}

/**
 * comando 'l'
 * lista as vacinas existentes, com possibilidade de pesquisar por vacinas
 * @param geral - base de dados do sistema
 * @param buf - input do stdin
 */
void listaVacinas(Geral *geral, char *buf) {
    // o input é apenas "l\n"
    if ((strlen(buf) == 2) && (buf[1] == '\n')) {
        listaTodasVacinas(geral);
    } else {
        buf += 2;  // saltar espaco
        char *nome;
        Geral *geral_aux = geral;
        // ate encontrar espaço, le o nome
        if ((nome = strtok(buf, " "))) {
            while (nome != NULL) {  // fim do strtok
                removerNewLine(nome);
                // nome invalido ou não existente levanta erro
                if ((verificaNome(geral, nome) == FALSE) ||
                    (novoNome(geral, nome) == TRUE)) {
                    geral->idioma ? printf("%s: %s\n", nome, ENOVAC_PT)
                                  : printf("%s: %s\n", nome, ENOVAC_EN);
                } else {  // nome na base de dados
                    geral_aux = filtraNomes(geral, nome);
                    if (geral_aux != NULL) {
                        listaVacinasFiltradas(geral_aux);
                        libertaGeral(geral_aux);
                        geral_aux = NULL;
                    }
                }
                nome = strtok(NULL, " ");  // le proximo
            }
        }
        free(nome);
    }
}

/**
 * comando 'a'
 * aplica a vacina a um utente
 * @param geral - base de dados do sistema
 * @param inoculacao - base das inoculações
 * @param buf - input do stdin
 */
void aplicaDose(Geral *geral, Inoculacao **inoculacao, char *buf) {
    char *user = NULL;
    char nome_vacina[MAX_NOME + 1] = {0};

    // Ler input
    if (!leInputAplicaDose(buf, &user, nome_vacina)) {
        geral->idioma ? puts(ENOMEMORY_PT) : puts(ENOMEMORY_EN);
        return;
    }

    // Validar aplicação
    if (!validaAplicacao(geral, *inoculacao, user, nome_vacina)) {
        free(user);
        return;
    }

    // Alocar espaço se necessário
    alocaInoculacao(inoculacao, geral->num_inoculacoes + 1);

    // Aplicar vacina disponível
    if (!aplicaVacinaDisponivel(geral, *inoculacao, user, nome_vacina)) {
        geral->idioma ? puts(ENOSTOCK_PT) : puts(ENOSTOCK_EN);
    }

    free(user);
}

/**
 * comando 'r'
 * retira a disponibilidade de uma vacina
 * @param geral - base de dados do sistema
 * @param buf - input do stdin
 */
void retiraDisponibilidade(Geral *geral, char *buf) {
    char lote[MAX_LOTE + 1];
    int encontrado;

    buf += 2;  // Saltar comando e espaço
    sscanf(buf, "%21s", lote);
    // Verificar se o lote existe

    encontrado = encontraEAtualizaLote(geral, lote);
    if (!encontrado) {
        geral->idioma ? printf("%s: %s\n", lote, ELOTEINEX_PT)
                      : printf("%s: %s\n", lote, ELOTEINEX_EN);
    }
}

/**
 * comando 'd'
 * apaga o registo de uma aplicação
 * @param geral - base de dados do sistema
 * @param inoculacao - base das inoculações
 * @param buf - input do stdin
 */
void apagaRegisto(Geral *geral, Inoculacao **inoculacao, char *buf) {
    char *user = NULL;
    char lote[MAX_LOTE + 1] = {0};
    Data data = {0};
    int conta_input = processaInputApagaRegisto(buf, &user, lote, &data);

    if (user == NULL) {
        geral->idioma ? puts(ENOMEMORY_PT) : puts(ENOMEMORY_EN);
        return;
    }

    if (!validaInputApagaRegisto(geral, *inoculacao, user, lote, &data,
                                 conta_input)) {
        free(user);
        return;
    }

    int original = geral->num_inoculacoes;
    geral->num_inoculacoes =
        removeRegistos(inoculacao, original, user, data, lote, conta_input);
    printf("%d\n", original - geral->num_inoculacoes);
    free(user);
}

/**
 * comando 'u'
 * lista as aplicações, com possibilidade de pesquisar por user
 * @param geral - base de dados do sistema
 * @param inoculacao - base das inoculações
 * @param buf - input do stdin
 */
void listaAplicacoes(Geral *geral, Inoculacao **inoculacao, char *buf) {
    int i;
    if ((strlen(buf) == 2) && (buf[1] == '\n')) {
        if (geral->num_inoculacoes > 0) {
            // ordenar por ordem cronologica de aplicacao
            ordenaDatas(*inoculacao, geral->num_inoculacoes);
            for (i = 0; i < geral->num_inoculacoes; i++) {
                if ((*inoculacao)[i].nome_user != NULL)
                    escreveInoculacao(&(*inoculacao)[i]);
            }
        }
    } else {
        buf += 2;
        char *user = malloc(BUFMAX * sizeof(char));
        leUser(buf, user);
        // user invalido ou não existente levanta erro
        if (novoUtente(geral, *inoculacao, user)) {
            geral->idioma ? printf("%s: %s\n", user, ENOUSER_PT)
                          : printf("%s: %s\n", user, ENOUSER_EN);
        } else {  // user na base de dados
            Inoculacao *inoculacao_aux = NULL;
            alocaInoculacao(&inoculacao_aux, geral->num_inoculacoes);
            int tamanho = filtraUser(geral, *inoculacao, &inoculacao_aux, user);
            if (inoculacao_aux == NULL)
                geral->idioma ? puts(ENOMEMORY_PT) : puts(ENOMEMORY_EN);
            for (i = 0; i < tamanho; i++)
                escreveInoculacao(&inoculacao_aux[i]);
            libertaInoculacoes(inoculacao_aux, tamanho);
        }
        free(user);
    }
}

/**
 * comando 't'
 * atualiza e mostra a data atual
 * @param geral - base de dados do sistema
 * @param buf - input do stdin
 */
void avancaTempo(Geral *geral, char *buf) {
    Data nova_data;
    // se não há argumentos devolve a data atual
    if ((strlen(buf) == 2) && (buf[1] == '\n')) {
        escreveData(geral->data);
        putchar('\n');
    } else {
        buf += 2;  // saltar o espaco
        nova_data = leData(buf);
        if (verificaData(geral, nova_data)) {
            atualizaData(geral, nova_data);
            escreveData(geral->data);
            putchar('\n');
        }
    }
}
