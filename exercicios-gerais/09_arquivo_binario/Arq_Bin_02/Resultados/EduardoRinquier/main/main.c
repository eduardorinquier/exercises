#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"
#include "base_alunos.h"

int main(){
    char nomeArquivo[1000];
    scanf("%s", nomeArquivo);

    tBaseAlunos *base = CriarBaseAlunos();
    LerBaseAlunos(base, nomeArquivo);

    printf("Coeficiente de Rendimento Medio da base de alunos: %.2f\n", GetCoeficienteRendimentoMedioBaseAlunos(base));

    DestruirBaseAlunos(base);

    return 0;
}