#include <stdio.h>
#include <stdlib.h>
#include "aluno.h"

int main(){
    int n;

    printf("Digite o numero de alunos: ");
    scanf("%d", &n);

    Aluno **alunos = CriaVetorAlunos(n);
    LeAlunos(alunos, n);
    SalvaAlunosBinario(alunos, "alunos.bin", n);
    LiberaAlunos(alunos, n);

    alunos = CriaVetorAlunos(n);
    CarregaAlunosBinario(alunos, "alunos.bin");
    ImprimeAlunos(alunos, n);
    LiberaAlunos(alunos, n);

    return 0;
}