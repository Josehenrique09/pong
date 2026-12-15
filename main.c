#include "bibtela.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <locale.h>

#define LINHAS 24
#define COLUNAS 80
#define TAM_RAQUETE 4
#define PONTOS_VITORIA 5

int menu(void) {
    int opcao;

    definir_espera(1);

    do {
        clear_screen();

        xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);

        xyprint(5, 33, "PONG GAME");
        xyprint(9, 25, "1 - Um jogador");
        xyprint(11, 25, "2 - Dois jogadores");
        xyprint(13, 25, "3 - Sair");

        atualizar_tela();

        opcao = ler_tecla();

    } while (opcao != '1' && opcao != '2' && opcao != '3');

    definir_espera(0);

    return opcao - '0';
}

int main(void) {
    setlocale(LC_ALL, "");
    srand((unsigned int) time(NULL));

    init_screen(LINHAS, COLUNAS);

    iniciar_interatividade();

    iniciar_cores();

    int modo = menu();

    if (modo == 3) {
        end_screen();
        return 0;
    }

    int novamente;

    do { // Posições iniciais das raquetes na matriz
    int r1_x = 10;
    int r2_x = 10;

    // Coordenadas da bola (centro da matriz)
    int bola_x = LINHAS / 2;
    int bola_y = COLUNAS / 2;

    // Vetores de velocidade da bola
    int vx = (rand() % 2 == 0) ? 1 : -1;
    int vy = (rand() % 2 == 0) ? 1 : -1;

    // Placar
    int pontos_p1 = 0;
    int pontos_p2 = 0;


    int sair = 0;

    while (!sair && pontos_p1 < PONTOS_VITORIA &&
       pontos_p2 < PONTOS_VITORIA) {
        clear_screen();

        // Desenha a borda da quadra
        xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);

        // Renderiza Placar
        ativar_cor(4);

        xyprintint(1, 25, "P1: %d", pontos_p1);
        xyprint(1, 38, "|");
        xyprintint(1, 45, "P2: %d", pontos_p2);

        desativar_cor(4);
        // Desenha a rede central pontilhada
        for (int i = 2; i < LINHAS - 1; i += 2) {
            xyprint(i, COLUNAS / 2, "|");
        }

        // Renderiza as Raquetes

        ativar_cor(1);
        xyvline(3, r1_x, r1_x + TAM_RAQUETE - 1, "█");
        desativar_cor(1);

        ativar_cor(2);
        xyvline(COLUNAS - 4, r2_x, r2_x + TAM_RAQUETE - 1, "█");
        desativar_cor(2);

        // Renderiza a Bola na matriz
        ativar_cor(3);

        xyprintch(bola_x, bola_y, 'O');

        desativar_cor(3);

        atualizar_tela();

        // Movimentação autônoma das raquetes (Simulação de jogo)
        int tecla;
        while ((tecla = ler_tecla()) != ERR) {
            switch (tecla) {
                case 'w': case 'W':
                    mover_raquete(&r1_x, -1, TAM_RAQUETE, LINHAS);
                    break;
                case 's': case 'S':
                    mover_raquete(&r1_x, 1, TAM_RAQUETE, LINHAS);
                    break;
                case KEY_UP:
                    if (modo == 2)
                    mover_raquete(&r2_x, -1, TAM_RAQUETE, LINHAS);
                    break;
                case KEY_DOWN:
                    if (modo == 2)
                        mover_raquete(&r2_x, 1, TAM_RAQUETE, LINHAS);
                    break;
                case 'q': case 'Q':
                    sair = 1;
                    break;
            }
        }

        if(sair)
            break;
        if (modo == 1) {
            if (bola_x > r2_x + 1)
                mover_raquete(&r2_x, 1, TAM_RAQUETE, LINHAS);

            else if (bola_x < r2_x + 1)
                mover_raquete(&r2_x, -1, TAM_RAQUETE, LINHAS);
        }
        // Atualização da posição da bola
        bola_x += vx;
        bola_y += vy;

        //Atualização da colisão das bolas
        if (bola_x <= 2 || bola_x >= LINHAS - 2)
            vx = -vx;
        
        if (vy < 0 && bola_y == 4 && bola_x >= r1_x &&
            bola_x <= r1_x + TAM_RAQUETE - 1)
            vy = -vy;
        
        if (vy > 0 && bola_y == COLUNAS - 5 && bola_x >= r2_x &&
            bola_x <= r2_x + TAM_RAQUETE - 1)
            vy = -vy;

        // Ponto do Jogador 2 (Bola passou da esquerda)
        if (bola_y <= 1) {
            pontos_p2++;
            bola_x = LINHAS / 2;
            bola_y = COLUNAS / 2;
            vy = 1;
            vx = (rand() % 2 == 0) ? 1 : -1;
        }

        // Ponto do Jogador 1 (Bola passou da direita)
        if (bola_y >= COLUNAS - 2) {
            pontos_p1++;
            bola_x = LINHAS / 2;
            bola_y = COLUNAS / 2;
            vy = -1;
            vx = (rand() % 2 == 0) ? 1 : -1;
        }

        usleep(40000); // 40ms por frame (~25 FPS)
    }

    // Tela de encerramento
    if (sair) break;

    clear_screen();

    xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 1);

    xyprint(10, 28, pontos_p1 == PONTOS_VITORIA ?
            "Jogador 1 venceu!" : "Jogador 2 venceu!");

    xyprintint(11, 25, "P1: %d", pontos_p1);
    xyprintint(11, 45, "P2: %d", pontos_p2);

    xyprint(13, 24, "Jogar novamente? S/N");

    atualizar_tela();

    definir_espera(1);

    flushinp();

        do {
            novamente = ler_tecla();
        } while (novamente != 's' && novamente != 'S' &&
                 novamente != 'n' && novamente != 'N');

        definir_espera(0);

    } while (novamente == 's' || novamente == 'S');

    end_screen();
    return 0;
}