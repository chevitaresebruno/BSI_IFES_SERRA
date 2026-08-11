#include <stdio.h>
#include <stdlib.h>


void get_three_grades(float *n1, float *n2, float *n3) {
    scanf("%f", n1);
    scanf("%f", n2);
    scanf("%f", n3);
}


float average_three_numbers(float n1, float n2, float n3) {
    float average = (n1 + n2 + n3) / 3;

    return average;
}


int main() {
    float n1, n2, n3;

    get_three_grades(&n1, &n2, &n3);

    printf("%.2f", average_three_numbers(n1, n2, n3));
    
    return 0;
}

