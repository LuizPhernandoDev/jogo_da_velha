#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "jogovelha.h"

#ifdef _WIN32
    #include <windows.h>
    #include <direct.h>
    #include <conio.h>
    #define LIMPA_TELA "cls"
    #define CRIA_PASTA(p) _mkdir(p)
    
    static int printf_utf8(const char *fmt, ...) {
        char buf[8192];
        wchar_t wbuf[8192];
        va_list ap;
        va_start(ap, fmt);
        int n = vsnprintf(buf, sizeof(buf), fmt, ap);
        va_end(ap);
        if (n < 0) return n;
        if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;

        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD modo;
        if (GetConsoleMode(h, &modo)) {
            int len = MultiByteToWideChar(CP_UTF8, 0, buf, n, wbuf, 8192);
            DWORD escritos;
            WriteConsoleW(h, wbuf, len, &escritos, NULL);
        } else {
            fwrite(buf, 1, n, stdout);
        }
        return n;
    }
    #define printf printf_utf8
#else
    #include <unistd.h>
    #include <termios.h>
    #define LIMPA_TELA "clear"
    #define CRIA_PASTA(p) mkdir(p, 0755)
#endif

#define SALVA_CURSOR      "\033" "7"
#define RESTAURA_CURSOR   "\033" "8"

struct Historco {
    char vencedor[10];
    char perdedor[10];
    char vez[2];
    int placar[2];
};

typedef struct Historco Historco;

int main() {
    srand(time(NULL));
#ifdef _WIN32
    /* Windows: saida em UTF-8 e sequencias ANSI (cores/cursor) ativadas */
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD modo = 0;
        if (GetConsoleMode(h, &modo))
            SetConsoleMode(h, modo | 0x0004); /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
    }
#else
    setlocale(LC_ALL, "pt_BR.UTF-8");
#endif

    CRIA_PASTA("dados");
    CRIA_PASTA("dados/partida");

    char vez, posicao, novamente, VezJogador1, NumUsuario, MelhorDe, tipoHitorico;
    int c;
    char usuario[10], jogadores[3][10], velha[9], HistoricoUsuario[2][10];
    char ptsX = 0, ptsO = 0, qtdUsuarios = 0;
    char menu = '1';
    char NovoJogador[50] = "user";
    int disponivel, jogadas, vitoria, i, j, k = 0, dado[2], tam, qtdPartidas, qtdHistorico;
    Historco Jogadores;
    char NomeArquivo[50];
    FILE *f;

    int rodando = 1;

    while (rodando) {
        EscolhaMenu(&menu);

        f = fopen("dados/usuarios.txt", "r");
        qtdUsuarios = 0;
        if (f != NULL) {
            do {
                if (fscanf(f, "%9s", usuario) == 1) {
                    c = fgetc(f);
                    qtdUsuarios++;
                } else {
                    break;
                }
            } while (c != EOF);
            fclose(f);
        }
        NumUsuario = 0;

        if (menu == '1') {
            int voltarMenu = 0;

            for (j = 0; j < 2; j++) {
                do {
                    ImprimeUsuarios(qtdUsuarios, NumUsuario, &voltarMenu);

                    if (voltarMenu)
                        break;

                    printf(RESTAURA_CURSOR);

                    NumUsuario = getchar();
                    if (NumUsuario == '\n')
                        NumUsuario = getchar();
                    else
                        limpaBuffer();

                    system(LIMPA_TELA);

                    if (NumUsuario == 'V' || NumUsuario == 'v') {
                        voltarMenu = 1;
                        break;
                    }
                } while (!(NumUsuario >= '1' && NumUsuario <= qtdUsuarios + 48) || (j == 1 && NumUsuario - 48 == k));

                if (voltarMenu) break;

                f = fopen("dados/usuarios.txt", "r");
                if (f != NULL) {
                    for (k = 0; k < NumUsuario - 48; k++)
                        fscanf(f, "%s", jogadores[j]);
                    fclose(f);
                }
            }

            if (voltarMenu) continue;

            MelhorDe = '1';
            do {
                if (!(MelhorDe >= '1' && MelhorDe <= '3'))
                    printf("%55sInv\xC3\xA1""lido!\n", "");

                printf("%36sEscolha uma op\xC3\xA7\xC3\xA3""o da quantidade de partida: " SALVA_CURSOR "\n\n", "");
                printf("%49s\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90"" \xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90""\n", "");
                printf("%49s\xE2\x94\x82"" 1 \xE2\x94\x82""-\xE2\x94\x82""  Melhor de 3  \xE2\x94\x82""\n", "");
                printf("%49s\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98"" \xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98""\n", "");
                printf("%49s\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90"" \xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90""\n", "");
                printf("%49s\xE2\x94\x82"" 2 \xE2\x94\x82""-\xE2\x94\x82""  Melhor de 5  \xE2\x94\x82""\n", "");
                printf("%49s\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98"" \xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98""\n", "");
                printf("%49s\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90"" \xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90""\n", "");
                printf("%49s\xE2\x94\x82"" 3 \xE2\x94\x82""-\xE2\x94\x82""  Melhor de 7  \xE2\x94\x82""\n", "");
                printf("%49s\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98"" \xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98""\n", "");
                printf("%49s\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90"" \xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90""\n", "");
                printf("%49s\xE2\x94\x82"" V \xE2\x94\x82""-\xE2\x94\x82""  Voltar menu  \xE2\x94\x82""\n", "");
                printf("%49s\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98"" \xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98""\n", "");

                printf(RESTAURA_CURSOR);

                MelhorDe = getchar();
                if (MelhorDe == '\n')
                    MelhorDe = getchar();
                else
                    limpaBuffer();

                system(LIMPA_TELA);
                if (MelhorDe == 'V' || MelhorDe == 'v') {
                    voltarMenu = 1;
                    break;
                }

            } while (!(MelhorDe >= '1' && MelhorDe <= '3'));

            if (voltarMenu) continue;

            switch (MelhorDe) {
                case '1': MelhorDe = 3; break;
                case '2': MelhorDe = 5; break;
                case '3': MelhorDe = 7; break;
            }

            do {
                for (j = 0; j < 2; j++) {
                    ImprimeInicial();
                    printf("\033[97m%*s\033[m gire o dado\n\n", (int)(54 + strlen(jogadores[j]) / 2), jogadores[j]);
                    printf("%37s", "");
                    pausa();
                    system(LIMPA_TELA);

                    dado[j] = rand() % 6 + 1;

                    ImprimeInicial();
                    printf("\033[97m%*s\033[m tirou %d no dado\n\n", (int)(52 + strlen(jogadores[j]) / 2), jogadores[j], dado[j]);
                    printf("%37s", "");
                    pausa();
                    system(LIMPA_TELA);
                }
            } while (dado[0] == dado[1]);

            snprintf(jogadores[2], sizeof(jogadores[2]), "%s", jogadores[(dado[0] > dado[1]) ? 0 : 1]);

            do {
                ImprimeInicial();
                printf("\033[97m%*s\033[m pressione [X] ou [O] para come\xC3\xA7""ar: \n\n", (int)(43 + strlen(jogadores[2]) / 2), jogadores[2]);
                printf("%59s", "");

                vez = getchar();
                if (vez == '\n')
                    vez = getchar();
                else
                    limpaBuffer();

                system(LIMPA_TELA);

                if (vez != 'x' && vez != 'o' && vez != 'X' && vez != 'O')
                    printf("%55sInv\xC3\xA1""lido!\n", "");
                else if (vez == 'x' || vez == 'o')
                    vez -= 32;

            } while (vez != 'X' && vez != 'O');

            VezJogador1 = (dado[0] > dado[1]) ? vez : (vez == 'X') ? 'O' : 'X';

            ptsX = ptsO = 0;
            do {
                vitoria = 0;
                jogadas = 1;

                for (int i = 0; i < 9; i++)
                    velha[i] = '1' + i;

                do {
                    do {
                        disponivel = 0;

                        printf("\n\n\n");
                        ImprimeLayout(velha, sizeof(velha));

                        printf("\n\n%41s\xC3\x89"" a vez de ", "");
                        if (vez == 'X')
                            printf("\033[91m");
                        else
                            printf("\033[94m");
                        printf("%s\033[m jogar, escolha a posi\xC3\xA7\xC3\xA3""o: \n", jogadores[2]);
                        printf("%36sDispon\xC3\xAD""veis: ", "");

                        for (int i = 0; i < 9; i++)
                            if (velha[i] == '1' + i)
                                printf("[%c] ", velha[i]);
                        printf("\n");

                        printf("\n%59s", "");

                        posicao = getchar();
                        if (posicao == '\n')
                            posicao = getchar();
                        else
                            limpaBuffer();

                        for (int i = 0; i < 9; i++)
                            if (velha[i] == posicao)
                                disponivel++;

                        system(LIMPA_TELA);

                        if (posicao < '1' || posicao > '9' || !(disponivel))
                            printf("%55sInv\xC3\xA1""lido!\n", "");
                        else
                            velha[posicao - '1'] = vez;

                    } while (posicao < '1' || posicao > '9' || !(disponivel));

                    CondicaoVitoria(velha, sizeof(velha), &vitoria);
                    if (vitoria) {
                        (vez == 'X') ? ptsX++ : ptsO++;
                        break;
                    }
                    vez = (vez == 'X') ? 'O' : 'X';
                    if (!strcmp(jogadores[2], jogadores[0]))
                        snprintf(jogadores[2], sizeof(jogadores[2]), "%s", jogadores[1]);
                    else
                        snprintf(jogadores[2], sizeof(jogadores[2]), "%s", jogadores[0]);
                    jogadas++;

                } while (jogadas <= 9);

                if (vitoria) {
                    printf("%55sParab\xC3\xA9""ns!\n", "");
                    printf("%49s", "");
                    if (vez == 'X')
                        printf("\033[91m");
                    else
                        printf("\033[94m");
                    printf("%s\033[0m venceu\n\n", jogadores[2]);
                } else {
                    printf("%53sDeu empate!\n\n", "");
                }

                resultado(velha, sizeof(velha), vitoria, vez);

                imprimePlacar(ptsX, ptsO, jogadores[0], jogadores[1], VezJogador1);

                printf("%37s", "");
                pausa();
                system(LIMPA_TELA);

                if (vitoria) {
                    vez = (vez == 'X') ? 'O' : 'X';
                    if (!strcmp(jogadores[2], jogadores[0]))
                        snprintf(jogadores[2], sizeof(jogadores[2]), "%s", jogadores[1]);
                    else
                        snprintf(jogadores[2], sizeof(jogadores[2]), "%s", jogadores[0]);
                }

            } while (ptsX < MelhorDe / 2 + 1 && ptsO < MelhorDe / 2 + 1);

            tam = strlen(jogadores[0]);

            printf("\n\n\n\n\n\n\n\n");
            printf("%49sParab\xC3\xA9""ns \033[97m%s\033[0m, voc\xC3\xAA"" ganhou!\n", "", (strcmp(jogadores[0], jogadores[2])) ? jogadores[0] : jogadores[1]);
            printf("%57sPLACAR FINAL\n", "");
            imprimeCartao(jogadores[0], (VezJogador1 == 'X') ? "\033[91m" : "\033[94m", jogadores[1], (VezJogador1 == 'X') ? "\033[94m" : "\033[91m",
                          (VezJogador1 == 'X') ? ptsX : ptsO, (VezJogador1 == 'X') ? ptsO : ptsX);
            printf("\n\n");

            printf("%40s", "");
            pausa();
            system(LIMPA_TELA);

            snprintf(Jogadores.vencedor, sizeof(Jogadores.vencedor), "%s", (strcmp(jogadores[2], jogadores[0])) ? jogadores[0] : jogadores[1]);
            snprintf(Jogadores.perdedor, sizeof(Jogadores.perdedor), "%s", (strcmp(jogadores[2], jogadores[0])) ? jogadores[1] : jogadores[0]);
            snprintf(Jogadores.vez, sizeof(Jogadores.vez), "%s", (vez == 'X') ? "OX" : "XO");
            Jogadores.placar[0] = (vez == 'X') ? ptsO : ptsX;
            Jogadores.placar[1] = (vez == 'X') ? ptsX : ptsO;

            for (i = 0; i < 2; i++) {
                snprintf(NomeArquivo, sizeof(NomeArquivo), "dados/partida/%s.txt", jogadores[i]);

                f = fopen(NomeArquivo, "ab+");

                if (f != NULL) {
                    fwrite(&Jogadores, sizeof(Historco), 1, f);
                    fclose(f);
                } else {
                    printf("%37sErro ao abrir o arquivo! Certifique-se de que a pasta 'dados/partida' existe.\n", "");
                }
            }

        } else if (menu == '2') {
            do {
                if (strlen(NovoJogador) > 9)
                    printf("%42sO nome deve ter menos de 9 caracteres!\n", "");
                printf("%46sDigite o nome do novo usu\xC3\xA1""rio\n\n", "");
                printf("%55s", "");
                fgets(NovoJogador, sizeof(NovoJogador), stdin);

                NovoJogador[strcspn(NovoJogador, "\n")] = '\0';

                if (strlen(NovoJogador) > sizeof(NovoJogador))
                    limpaBuffer();
                system(LIMPA_TELA);
            } while (strlen(NovoJogador) > 9 || strlen(NovoJogador) == 0);

            f = fopen("dados/usuarios.txt", "a+");
            if (f != NULL) {
                fprintf(f, "%s\n", NovoJogador);
                fclose(f);
            }

        } else if (menu == '3') {
            tipoHitorico = '1';
            do {
                if (tipoHitorico != '1' && tipoHitorico != '2')
                    printf("%55sInv\xC3\xA1""lido!\n", "");

                printf("%41sEscolha uma op\xC3\xA7\xC3\xA3""o para ver o hist\xC3\xB3""rico: " SALVA_CURSOR "\n\n", "");
                printf("%50s\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90"" \xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90""\n", "");
                printf("%50s\xE2\x94\x82"" 1 \xE2\x94\x82""-\xE2\x94\x82"" Personalizada \xE2\x94\x82""\n", "");
                printf("%50s\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98"" \xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98""\n", "");
                printf("%50s\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90"" \xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x90""\n", "");
                printf("%50s\xE2\x94\x82"" 2 \xE2\x94\x82""-\xE2\x94\x82""    Pessoal    \xE2\x94\x82""\n", "");
                printf("%50s\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98"" \xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x98""\n", "");

                printf(RESTAURA_CURSOR);
                tipoHitorico = getchar();
                if (tipoHitorico == '\n')
                    tipoHitorico = getchar();
                else
                    limpaBuffer();
                system(LIMPA_TELA);
            } while (tipoHitorico != '1' && tipoHitorico != '2');

            qtdHistorico = 0;
            int voltarMenu = 0;

            if (tipoHitorico == '1') {
                for (int j = 0; j < 2; j++) {
                    do {
                        ImprimeUsuarios(qtdUsuarios, NumUsuario, &voltarMenu);

                        if (voltarMenu) {
                            break;
                        }

                        printf(RESTAURA_CURSOR);

                        NumUsuario = getchar();
                        if (NumUsuario == '\n')
                            NumUsuario = getchar();
                        else
                            limpaBuffer();
                        system(LIMPA_TELA);

                        if (NumUsuario == 'V' || NumUsuario == 'v') {
                            voltarMenu = 1;
                            break;
                        }
                    } while (!(NumUsuario >= '1' && NumUsuario <= qtdUsuarios + 48) || (j == 1 && NumUsuario - 48 == k));

                    if (voltarMenu) break;

                    f = fopen("dados/usuarios.txt", "r");
                    if (f != NULL) {
                        for (k = 0; k < NumUsuario - 48; k++)
                            fscanf(f, "%s", HistoricoUsuario[j]);
                        fclose(f);
                    }
                }

                if (voltarMenu) continue;

                snprintf(NomeArquivo, sizeof(NomeArquivo), "dados/partida/%s.txt", HistoricoUsuario[0]);
                f = fopen(NomeArquivo, "rb");
                if (f == NULL) {
                    printf("\n\n\n\n\n\n\n\n\n\n%37s", "");
                    printf("Erro: O jogador n\xC3\xA3""o possui hist\xC3\xB3""rico de partida.\n\n\n");
                } else {
                    qtdPartidas = 0;
                    while (fread(&Jogadores, sizeof(Historco), 1, f) == 1) {
                        qtdPartidas++;
                    }
                    for (i = 0; i < qtdPartidas; i++) {
                        fseek(f, i * sizeof(Historco), SEEK_SET);
                        fread(&Jogadores, sizeof(Historco), 1, f);

                        if ((!strcmp(HistoricoUsuario[0], Jogadores.vencedor)) ^ (!strcmp(HistoricoUsuario[1], Jogadores.perdedor)) || (!strcmp(HistoricoUsuario[1], Jogadores.vencedor)) ^ (!strcmp(HistoricoUsuario[0], Jogadores.perdedor))) {

                            if (i == qtdPartidas - 1 && !qtdHistorico) {
                                printf("\n\n\n\n\n\n\n\n\n\n%37s", "");
                                printf("Erro: Os jogadores n\xC3\xA3""o possuem hist\xC3\xB3""rico de partida.\n\n\n");
                            }
                            continue;
                        }
                        qtdHistorico++;
                        tam = strlen(HistoricoUsuario[0]);

                        imprimeCartao(HistoricoUsuario[0], (!strcmp(HistoricoUsuario[0], Jogadores.vencedor)) ? ((Jogadores.vez[0] == 'X') ? "\033[91m" : "\033[94m") : ((Jogadores.vez[0] == 'X') ? "\033[94m" : "\033[91m"), HistoricoUsuario[1], (!strcmp(HistoricoUsuario[1], Jogadores.vencedor)) ? ((Jogadores.vez[0] == 'X') ? "\033[91m" : "\033[94m") : ((Jogadores.vez[0] == 'X') ? "\033[94m" : "\033[91m"),
                                      (!strcmp(HistoricoUsuario[0], Jogadores.vencedor)) ? Jogadores.placar[0] : Jogadores.placar[1],
                                      (!strcmp(HistoricoUsuario[1], Jogadores.vencedor)) ? Jogadores.placar[0] : Jogadores.placar[1]);
                    }
                    fclose(f);
                }
                printf("%39s", "");
                pausa();
                system(LIMPA_TELA);

            } else if (tipoHitorico == '2') {
                do {
                    ImprimeUsuarios(qtdUsuarios, NumUsuario, &voltarMenu);

                    if (voltarMenu)
                        break;

                    printf(RESTAURA_CURSOR);

                    NumUsuario = getchar();
                    if (NumUsuario == '\n')
                        NumUsuario = getchar();
                    else
                        limpaBuffer();
                    system(LIMPA_TELA);

                    if (NumUsuario == 'V' || NumUsuario == 'v') {
                        voltarMenu = 1;
                        break;
                    }
                } while (!(NumUsuario >= '1' && NumUsuario <= qtdUsuarios + 48));

                if (voltarMenu) continue;

                f = fopen("dados/usuarios.txt", "r");
                if (f != NULL) {
                    for (k = 0; k < NumUsuario - 48; k++)
                        fscanf(f, "%s", HistoricoUsuario[0]);
                    fclose(f);
                }

                snprintf(NomeArquivo, sizeof(NomeArquivo), "dados/partida/%s.txt", HistoricoUsuario[0]);

                f = fopen(NomeArquivo, "rb");
                if (f == NULL) {
                    printf("\n\n\n\n\n\n\n\n\n\n%37s", "");
                    printf("Erro: O jogador n\xC3\xA3""o possui hist\xC3\xB3""rico de partida.\n\n\n");
                } else {
                    qtdPartidas = 0;
                    while (fread(&Jogadores, sizeof(Historco), 1, f) == 1) {
                        qtdPartidas++;
                    }
                    for (i = 0; i < qtdPartidas; i++) {
                        fseek(f, i * sizeof(Historco), SEEK_SET);
                        fread(&Jogadores, sizeof(Historco), 1, f);
                        snprintf(HistoricoUsuario[1], sizeof(HistoricoUsuario[1]), "%s", (strcmp(HistoricoUsuario[0], Jogadores.vencedor)) ? Jogadores.vencedor : Jogadores.perdedor);

                        tam = strlen(HistoricoUsuario[0]);

                        imprimeCartao(HistoricoUsuario[0], (!strcmp(HistoricoUsuario[0], Jogadores.vencedor)) ? ((Jogadores.vez[0] == 'X') ? "\033[91m" : "\033[94m") : ((Jogadores.vez[0] == 'X') ? "\033[94m" : "\033[91m"), HistoricoUsuario[1], (!strcmp(HistoricoUsuario[1], Jogadores.vencedor)) ? ((Jogadores.vez[0] == 'X') ? "\033[91m" : "\033[94m") : ((Jogadores.vez[0] == 'X') ? "\033[94m" : "\033[91m"),
                                      (!strcmp(HistoricoUsuario[0], Jogadores.vencedor)) ? Jogadores.placar[0] : Jogadores.placar[1],
                                      (!strcmp(HistoricoUsuario[1], Jogadores.vencedor)) ? Jogadores.placar[0] : Jogadores.placar[1]);
                    }
                    fclose(f);
                }
                printf("%39s", "");
                pausa();
                system(LIMPA_TELA);
            }
        }
    }

    return 0;
}