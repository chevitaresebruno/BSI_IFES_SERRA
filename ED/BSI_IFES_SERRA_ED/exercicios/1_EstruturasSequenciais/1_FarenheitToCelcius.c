#include <stdio.h>
#include <stdlib.h>


float temperature_converter(int farenheint) {
    float celcius = 5 * (farenheint - 32)/9;

    return celcius;
}


int main() {
    int farenheint;

    scanf("%d", &farenheint);

    printf("%.2f", temperature_converter(farenheint));
    return 0;
}

