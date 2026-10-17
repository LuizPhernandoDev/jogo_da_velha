#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <sys/types.h>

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

void ImprimeUsuarios(char qtdUsuarios, char NumUsuario, int *NaoPode);

void EscolhaMenu(char *menu);

void ImprimeLayout(char velha[], int n);

void ImprimeInicial();

void CondicaoVitoria(char velha[], int n, int *vitoria);

void resultado(char velha[], int n, int vitoria, char vez);

void limpaBuffer();

void pausa();

void imprimeCartao(const char *n1, const char *c1, const char *n2, const char *c2, int p1, int p2);

void imprimePlacar(int ptsX, int ptsO, const char *jogador1, const char *jogador2, const char VezJogador1);