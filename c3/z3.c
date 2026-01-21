#include<stdio.h>


int fiboIter(int n);
int fiboRekur(int n);
//dopisz tylko definicje powyższych funkcji
int fiboIter(int n){
    if(n<=0) return 0;
    if(n==1) return 1;
    int a=0,b=1,c,i;
    for(i=2;i<=n;i++){
        c=a+b;
        a=b;
        b=c;
    }
    return b;
}
int fiboRekur(int n){
    if(n<=0) return 0;
    if(n==1) return 1;
    return fiboRekur(n-1)+fiboRekur(n-2);
}