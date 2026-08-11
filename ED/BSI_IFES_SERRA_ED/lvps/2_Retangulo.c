#include <stdio.h>
#include <math.h>


void calc_info_retangulo(float comp, float larg, float *area, float *peri, float *diag) {
    *area = comp*larg;
    *peri = comp*2 + larg*2;
    *diag = sqrt(larg*larg + comp*comp);
}


int main()
{
    float comp, larg, area, peri, diag;
    
    printf("Insira o Comprimento do retângulo: ");
    scanf("%f", &comp);
    printf("Insira a Largura do retângulo: ");
    scanf("%f", &larg);
    
    calc_info_retangulo(comp, larg, &area, &peri, &diag);
    
    printf("%.2f", area);
    printf("\n%.2f", peri);
    printf("\n%.2f", diag);
    
    return 0;
}
