#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void limpar_tela() {
    printf("\e[1;1H\e[2J");
}


void gerar_cartucho(int *cartucho) {
    srand(time(NULL));

    for (int i = 0; i<=7; i++) {
        cartucho[i] = rand()%2;
    }
}


void regras() {
    printf("\nCada jogador tem 3 vidas. Se a sua vida chegar a zero voce morre.\nVoce tem duas opcoes, atirar em si proprio ou atirar na outra pessoa. Caso voce atire em si proprio e nao vire uma peneira, voce atira uma vez no coleguinha.\n\nProxima opcao: \n");   
}


int jogar_novamente() {
    int opcao;
    printf("Voce deseja jogar novamente?\n[0] SIM, eu sou sadomasoquista\n[1] NAO, eu quero a minha mae");

    while (1)
    {
        scanf("%d", &opcao);

        if (opcao > 1 || opcao < 0) { printf("SUA PORTA, qual o seu problema meno? E so 0 ou 1, nao e tao dificil. QUADRUPEDE"); }
        
        else { return opcao; } 
    }
    
}


int menu_principal() {
    limpar_tela();

    int opcao;

    printf("ESCOLHA UMA OPCAO:\n [0] JOGAR!\n [1] Regras...\n [2] Ter amor a prorpia vida.\n  ");

    while (1)
    {
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 0:
            jogo();
            if (jogar_novamente()) { return 0; }
            break;
        
        case 1:
            regras();
            break;   

        case 2:
            printf("\nObrigado por jogador. Digite qualquer coisa para sair\n");
            scanf(opcao);
            return 0;     
        
        default:
            printf("Opcao Invalida.\n");
            break;
        }
    }
}


void jogo() {
    int cartucho[8]; gerar_cartucho(cartucho);
    int vez = 0;
    int bala = 0;

    int vida[2];  // vida[0] = vida do jogador 1; vida[1] = vida do jogador 2;
    vida[0] = 3; vida[1] = 3;

    int acao;

    limpar_tela();
    while (vida[0] && vida[1])
    {
        printf("\nVida Jogador 1: %d            Vida Jogador 2: %d\n", vida[0], vida[1]);
        printf("\nVez do Jogador %d: ", vez+1);
        printf("\n----ACOES----\n[0] Atirar em si proprio\n[1] Atirar no coleguinha\n ");

        while (1)
        {
            scanf("%d", &acao);
            
            if (acao < 0 || acao > 1) {
                printf("Oh pateta, escolhe valores entre 0 e 1.\n");
            }

            else { break; }
        }

        limpar_tela();

        switch (acao)
        {
        case 0:
            if (cartucho[bala]){
                printf("Voce explodiu a propria cara\n");
                vida[vez] --;
            }
            else {
                printf("Voce atirou em si proprio e nao levou pipoco, voce joga novamente\n");
                vez --;
            }
            
            break;
        
        case 1:
            if (cartucho[bala]) {
            printf("Voce tem sangue em suas maos!\n");
            vida[(vez+1)%2] --;
            }
            else { printf("Voce nao transformou seu amiginho em uma peneira. :("); }
            break;
        }
        
        vez = (vez + 1) % 2;
        bala ++;
        
        if (bala == 8)
        {
            bala = 0;
            gerar_cartucho(cartucho);
        }
    }

    int v = 1;
    if (vida[1]) {
        v = 2;
    }
    printf("FIM DE JOGO, OTARIO!\nO jogador %d foi o vencedor", v);
    
}


int main() {
    return menu_principal();
}

o