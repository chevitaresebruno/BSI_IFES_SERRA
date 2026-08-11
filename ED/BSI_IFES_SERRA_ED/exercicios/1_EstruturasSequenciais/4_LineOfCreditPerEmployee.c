#include <stdio.h>
#include <stdlib.h>


float get_wage() {
    float wage;

    scanf("%f", &wage);

    return wage;
}


float max_credit(float wage) {
    return wage*0.3;
}


int main() {
    float wage = get_wage();
    printf("O credito maximo para esse funcionario e: %.2f R$", max_credit(wage));

    return 0;
}

