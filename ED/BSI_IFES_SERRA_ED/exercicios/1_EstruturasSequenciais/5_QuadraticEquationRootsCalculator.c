#include <stdio.h>
#include <math.h>


double abs_value(double value){
    if (value < 0) { return value*-1; }
    return value;
}

double delta_calculator(double a, double b, double c)
{
    return b*b - 4*a*c;
}


double root(double delta, double a, double b, int x)  // x just 1 or -1
{
    return (x*sqrt(delta) - b) / (2*a);
}


void *i_root(double *value, double delta, double a, double b, int x)  // x just 1 or -1
{
    value[0] = (sqrt(abs_value(delta))*x) / (2*a);
    value[1] = -b/ (2*a);
}


int main()
{
    double a, b, c, delta;

    printf("Valor de a: ");
    scanf("%lf", &a);
    printf("\nValor de b: ");
    scanf(" %lf", &b);
    printf("\nValor de c: ");
    scanf(" %lf", &c);
    
    delta = delta_calculator(a, b, c);

    if (delta < 0)
    {
        double x_one[2]; 
        double x_two[2];
        i_root(x_one, delta, a, b, 1);
        i_root(x_two, delta, a, b, -1);
        printf("\nx1: %.2lf + %.2lf * i", x_one[1], x_one[0]);
        printf("\nx2: %.2lf + %.2lf * i", x_two[1], x_two[0]);
    }
    
    else
    {
    printf("\nx1: %.2lf", root(delta, a, b, 1));
    printf("\nx2: %.2lf", root(delta, a, b, -1));
    }

    return 0;
}