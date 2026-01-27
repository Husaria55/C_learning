/* Napisz program liczący najmniejszą wspólną wielokrotność liczb naturalnych(NWW). Jeśli błąd w danych wypisz "Error".

Przykład:

We: 2 3

Wy: 6*/

#include <stdio.h>
int euclid_algo_gcd(int a, int b);

int main()
{
    int a, b;
    int gcd, lcm;
    int is_success = scanf("%d %d", &a, &b);
    if (is_success != 2)
    {
        printf("Error");
        return 1;
    }
    gcd = euclid_algo_gcd(a, b);
    lcm = (a * b) / gcd;
    printf("%d", lcm);
    return 0;
}

int euclid_algo_gcd(int a, int b)
{
    int remainder;
    while (b != 0)
    {
        remainder = a % b;
        a = b;
        b = remainder;
    }
    if (a < 0)
    {
        return -a;
    }
    return a;
}
