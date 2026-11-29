#include <stdio.h>
#include "circulo.h"

int main(){
    float cx, cy, r, px, py;
    scanf("%f %f %f %f %f", &cx, &cy, &r, &px, &py);

    tCirculo c = Circulo_Cria(cx, cy, r);
    tPonto p = Pto_Cria(px, py);

    printf("%d\n", Circulo_Interior(c, p));

    Pto_Apaga(p);
    Circulo_Apaga(c);
    return 0;
}