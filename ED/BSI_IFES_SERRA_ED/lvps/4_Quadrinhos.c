#include <stdio.h>
#include <stdlib.h>


int elemento_nao_existe(int tamanho, int elemento, int *vetor)
{
    for (int i = 0; i < tamanho; i++)
    {
        if (elemento == vetor[i]) return 0;
    }

    return 1;
}


int tamanho_do_vertor(int *vetor_um, int *vetor_dois, int tamanho_um, int tamanho_dois)
{
    int t = tamanho_um + tamanho_dois;

    for (int i = 0; i < tamanho_um; i++)
    {
        for (int k = 0; k < tamanho_dois; k++)
        {
            if (vetor_dois[k] == vetor_um[i])
            {
                t--;
                break;
            }
        }
    }

    return t;
}


int * unir_colecoes(int tamanho_herois_hq, int tamanho_acao_comics, int *colecao_herois_hq, int *colecao_acao_comics, int *tamanho_final)
{   
    int pivo = tamanho_herois_hq;

    *tamanho_final = tamanho_do_vertor(colecao_herois_hq, colecao_acao_comics, tamanho_herois_hq, tamanho_acao_comics);
    int *colecao_unificada = (int *)malloc(sizeof(int)* (*tamanho_final));

    for (int i = 0; i < tamanho_herois_hq; i++)
    {
        colecao_unificada[i] = colecao_herois_hq[i];
    }

    for (int i = 0; i < tamanho_acao_comics; i++)
    {
        if (elemento_nao_existe(tamanho_herois_hq, colecao_acao_comics[i], colecao_unificada))
        {
            colecao_unificada[pivo] = colecao_acao_comics[i];
            pivo++;
        }
    }

    return colecao_unificada;
}


void imprime_quadrinhos(int *colecao_unificada, int tamanho_colecao)
{
    printf("Colecao unificada: ");
    for (int i = 0; i < tamanho_colecao; i++)
    {
        printf("%d ", colecao_unificada[i]);
    }

    printf("\nTamanho da colecao unificada: %d", tamanho_colecao);
}


int main() 
{
    int colecao_herois_hq[4] = {101, 102, 103, 104}; // IDs das edições da Heróis HQ
    int colecao_acao_comics[3] = {201, 202, 203}; // IDs das edições da Ação Comics
    int tamanho_herois_hq = 4;
    int tamanho_acao_comics = 3;
    int tamanho_final;

    int *colecao_unificada = unir_colecoes(tamanho_herois_hq, tamanho_acao_comics, colecao_herois_hq, colecao_acao_comics, &tamanho_final);
    
    imprime_quadrinhos(colecao_unificada, tamanho_final);

    return 0;
}

