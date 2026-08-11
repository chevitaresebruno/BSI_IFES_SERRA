#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>


#define RODADAS 5


int jogada_pc()
{
    srand(time(NULL));
    int jogada = (rand()%4)%3;

    return jogada;
}


void result(int j1, int j2, int *vit, int *der)
{
    if (j1==j2) printf("empate\n");
    
    else if((j1+1)%3 == j2)
    {
        *der+=1;
        printf("computador vence\n");
    }

    else
    {
        *vit+=1;
        printf("humano vence\n");
    }
}


int main()
{
    int j1, pc;
    int vit = 0; int der = 0;
    int i = RODADAS;

    while (i)
    {
        scanf("%d", &j1);
        pc = jogada_pc();

        result(j1, pc, &vit, &der);
        
        i--;
    }

    printf("\nvitorias: %d\nderrotas: %d\nempates: %d", vit, der, RODADAS-vit-der);

    return 0;
}

