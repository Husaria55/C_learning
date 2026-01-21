#include<stdio.h>

int main() {
    int n, u;
    scanf("%d", &n);
    if (u == 0 || n < 1) {
        printf("Error");
        return 0;
    }
    int a,b;
    a=1;
    b=1;
    
    for (int i = 1; i <= n; i++) {
        printf("%d ", a);
        int next = a + b;
        a = b;
        b = next;
    }
}