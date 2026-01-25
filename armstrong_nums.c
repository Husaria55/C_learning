#include <stdio.h>

int is_armstrong(int num);
int pow_to_three(int num);

int main () {
    int num;
    scanf("%d", &num);
    if (is_armstrong(num)==1){
        printf("It's armstrong number");
    } else {
        printf("It's not an armstrong number");
    }
    return 0;
}

int pow_to_three(int num){
    return num*num*num;
}

int is_armstrong(int num){
    int sum_of_digits = 0;
    int digit;
    int cp_num = num;
    while (num > 0){
        digit = num % 10;
        num /= 10;
        sum_of_digits += pow_to_three(digit);
    }
    if (sum_of_digits == cp_num){
        return 1;
    } else {
        return 0;
    }
}