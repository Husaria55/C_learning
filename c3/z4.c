#include<stdio.h>


long silniaIter(int n);
long silniaRekur(int n);
//dopisz poniżej tylko definicje powyższych funkcji

long silniaIter(int n){
    if(n<=0) return 0;
    if(n==1) return 1;
    long a=1,i;
    for(i=2;i<=n;i++){
        a*=i;
    }
    return a;
}
long silniaRekur(int n){
    if(n<=0) return 0;
    if(n==1) return 1;
    return n * silniaRekur(n-1);
}