#include <stdio.h>
#include <stdlib.h>


float temperature_converter(int celcius) {
    float farenheint = celcius*9/5 + 32;

    return farenheint;
}


int main() {
    int celcius;

    scanf("%d", &celcius);

    printf("%.2f", temperature_converter(celcius));
    return 0;
}

