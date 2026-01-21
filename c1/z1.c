#include <stdio.h>
#include <stdbool.h> 

int main() {
  int num;
  int u;
  u = scanf("%d", &num);
  if (u==0){
    printf("Error");
    return 0;
  }
  for (int i=2; i < num; i++){
    if (num % i == 0){
        printf("To nie jest liczba pierwsza");
        return 0;
    }
  }
  if (num > 1){
    printf("Liczba pierwsza");
    return 0;
  }
  printf("Error");
  return 0;
} 