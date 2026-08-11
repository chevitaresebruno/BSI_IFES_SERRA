#include <stdio.h>
#include <stdlib.h>
#include <time.h>


// Variaveis que armazenam o placar da partida. Vic sao as vitorias do jogador e lose as perdas     
int vic, lose;


const char * number_to_choice(int choice) {
    // Associa um numero a um texto, no caso associa 0 a pedra, 1 a papel e 2 a tesoura

    switch (choice)
    {
    case 0:
        return "Pedra";
    case 1:
        return "Papel";
    case 2:
        return "Tesoura";
    }
}


int winner_choice() {    
    // Define se o jogador vai ganhar, perder ou empatar

    srand(time(NULL));
    
    int winner = rand()%3;

    return winner;
}


void result(int player_choice) {
    // Imprime para o usuario o resultado da disputa

    int win = winner_choice();
    int pc_choice;

    printf("Voce escolheu %s\nEu escolhi ", number_to_choice(player_choice));

    switch (win)
    {
    case 0:
        pc_choice = (player_choice+2) % 3;
        printf("%s...\nPutz, perdi!", number_to_choice(pc_choice));
        vic ++;
        break;
    case 1:
        pc_choice = (player_choice+1) % 3;
        printf("%s...\nRa, ganhei seu trouxa!", number_to_choice(pc_choice));
        lose ++;
        break;
    case 2:
        pc_choice = (player_choice) % 3;
        printf("%s...\nEmpatamos!", number_to_choice(pc_choice));
        break;
    }
}


void print_instructions() {
    // Imprime instrucoes para o usuario saber como jogar

    printf("Vamos Jogar Jo-Ken-Po (Pedra, Papel e Tesoura)\n");
    printf("Escolha 0 para Pedra\n");
    printf("Escolha 1 para Papel\n");
    printf("Escolha 2 para Tesoura\n");
}


int get_player_choice() {
    // Pega a escolha do usuario (pedra, papel ou tesoura) e assegura que o usuario escolheu uma dessas opcoes

    int choice;

    while (1)
    {
        printf("\nSua Escolha: ");
        scanf("%d", &choice);

        if (choice < 0 || choice > 2) {
            printf("\nAtencao, digite apenas valores entre 0 e 2");
        }
        else {
            return choice;
        }
    }
    
}


int play_again() {
    // Verifica se o jogador quer jogar novamente

    int d;

    printf("\nQuer Jogar Novamente?\n0 = N e 1 = S\n");
    scanf("%d", &d);

    return d;
}


void clear_screen() {
    // Limpa a tela do terminal
    printf("\e[1;1H\e[2J");
}


int main() {
    // Executa o jogo em loop infinito e, ao final, indica o placar final da disputa

    while (1)
    {
        print_instructions();

        int player_choice = get_player_choice();

        result(player_choice);

        if (!play_again()) { break; }

        clear_screen();
    }

    printf("Placar Final: Vitorias: %d, Derrotas: %d", vic, lose);
    printf("\nDigite algo para encerrar a execucao\n");
    scanf("%s");

    return 0;
}

