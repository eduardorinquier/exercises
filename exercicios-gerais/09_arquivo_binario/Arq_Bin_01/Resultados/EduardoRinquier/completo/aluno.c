#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"

struct aluno {
    char *nomeAluno;
    char *dataNascimentoAluno;
    char *cursoUfesAluno;
    char *periodoIngressoAluno;
    int percentConclusao;
    float craAluno;
};

Aluno** CriaVetorAlunos(int numeroAlunos) {
    return (Aluno **) malloc(numeroAlunos * sizeof(Aluno *));
}

Aluno* CriaAluno(char *nome, char *dtNasc, char *cursoUfes, char *periodoIngresso, int percConclusao, float CRA) {
    Aluno *a = (Aluno *) malloc(sizeof(Aluno));

    /* copia cada string (strlen + 1 para o '\0'), pois os parametros podem ser buffers temporarios */
    a->nomeAluno = (char *) malloc(strlen(nome) + 1);
    strcpy(a->nomeAluno, nome);
    a->dataNascimentoAluno = (char *) malloc(strlen(dtNasc) + 1);
    strcpy(a->dataNascimentoAluno, dtNasc);
    a->cursoUfesAluno = (char *) malloc(strlen(cursoUfes) + 1);
    strcpy(a->cursoUfesAluno, cursoUfes);
    a->periodoIngressoAluno = (char *) malloc(strlen(periodoIngresso) + 1);
    strcpy(a->periodoIngressoAluno, periodoIngresso);

    a->percentConclusao = percConclusao;
    a->craAluno = CRA;

    return a;
}

void LeAlunos(Aluno** vetorAlunos, int numeroAlunos) {
    char nome[100], dtNasc[100], curso[100], periodo[100];
    int perc;
    float cra;

    for (int i = 0; i < numeroAlunos; i++) {
        /* O espaco antes de %[^\n] descarta o '\n' que sobrou da leitura anterior;
           %[^\n] le a linha toda, com espacos. */
        scanf(" %99[^\n]", nome);
        scanf(" %99[^\n]", dtNasc);
        scanf(" %99[^\n]", curso);
        scanf(" %99[^\n]", periodo);
        scanf("%d", &perc);
        scanf("%f", &cra);

        vetorAlunos[i] = CriaAluno(nome, dtNasc, curso, periodo, perc, cra);
    }
}

void LiberaAlunos(Aluno** alunos, int numeroAlunos) {
    for (int i = 0; i < numeroAlunos; i++) {
        free(alunos[i]->nomeAluno);
        free(alunos[i]->dataNascimentoAluno);
        free(alunos[i]->cursoUfesAluno);
        free(alunos[i]->periodoIngressoAluno);
        free(alunos[i]);
    }
    free(alunos);
}

void SalvaAlunosBinario(Aluno **alunos, char *fileName, int numeroAlunos) {
    FILE *f = fopen(fileName, "wb");
    if (!f) {
        printf("Erro ao abrir o arquivo %s\n", fileName);
        exit(1);
    }

    int bytes = 0;
    int tam;

    bytes += (int) fwrite(&numeroAlunos, sizeof(int), 1, f) * sizeof(int);

    for (int i = 0; i < numeroAlunos; i++) {
        /* cada string: int com o tamanho + os caracteres, sem o '\0' */
        tam = (int) strlen(alunos[i]->nomeAluno);
        bytes += (int) fwrite(&tam, sizeof(int), 1, f) * sizeof(int);
        bytes += (int) fwrite(alunos[i]->nomeAluno, sizeof(char), tam, f) * sizeof(char);

        tam = (int) strlen(alunos[i]->dataNascimentoAluno);
        bytes += (int) fwrite(&tam, sizeof(int), 1, f) * sizeof(int);
        bytes += (int) fwrite(alunos[i]->dataNascimentoAluno, sizeof(char), tam, f) * sizeof(char);

        tam = (int) strlen(alunos[i]->cursoUfesAluno);
        bytes += (int) fwrite(&tam, sizeof(int), 1, f) * sizeof(int);
        bytes += (int) fwrite(alunos[i]->cursoUfesAluno, sizeof(char), tam, f) * sizeof(char);

        tam = (int) strlen(alunos[i]->periodoIngressoAluno);
        bytes += (int) fwrite(&tam, sizeof(int), 1, f) * sizeof(int);
        bytes += (int) fwrite(alunos[i]->periodoIngressoAluno, sizeof(char), tam, f) * sizeof(char);

        bytes += (int) fwrite(&alunos[i]->percentConclusao, sizeof(int), 1, f) * sizeof(int);
        bytes += (int) fwrite(&alunos[i]->craAluno, sizeof(float), 1, f) * sizeof(float);
    }

    fclose(f);
    printf("Numero de bytes salvos: %d\n", bytes);
}

/* O vetor ja vem alocado pela main (CriaVetorAlunos); aqui so preenchemos. */
void CarregaAlunosBinario(Aluno **alunos, char *fileName) {
    FILE *f = fopen(fileName, "rb");
    if (!f) {
        printf("Erro ao abrir o arquivo %s\n", fileName);
        exit(1);
    }

    int n, tam, perc;
    float cra;
    char nome[100], dtNasc[100], curso[100], periodo[100];

    fread(&n, sizeof(int), 1, f);

    for (int i = 0; i < n; i++) {
        fread(&tam, sizeof(int), 1, f);
        fread(nome, sizeof(char), tam, f);
        nome[tam] = '\0';

        fread(&tam, sizeof(int), 1, f);
        fread(dtNasc, sizeof(char), tam, f);
        dtNasc[tam] = '\0';

        fread(&tam, sizeof(int), 1, f);
        fread(curso, sizeof(char), tam, f);
        curso[tam] = '\0';

        fread(&tam, sizeof(int), 1, f);
        fread(periodo, sizeof(char), tam, f);
        periodo[tam] = '\0';

        fread(&perc, sizeof(int), 1, f);
        fread(&cra, sizeof(float), 1, f);

        alunos[i] = CriaAluno(nome, dtNasc, curso, periodo, perc, cra);
    }

    fclose(f);
}

void ImprimeAlunos(Aluno** alunos, int numeroAlunos) {
    for (int i = 0; i < numeroAlunos; i++) {
        printf("Aluno %d:\n", i);
        printf("Nome: %s\n", alunos[i]->nomeAluno);
        printf("Data Nascimento: %s\n", alunos[i]->dataNascimentoAluno);
        printf("Curso: %s\n", alunos[i]->cursoUfesAluno);
        printf("Periodo Ingresso: %s\n", alunos[i]->periodoIngressoAluno);
        printf("%% Conclusao do Curso: %d\n", alunos[i]->percentConclusao);
        printf("CRA: %.2f\n", alunos[i]->craAluno);
    }
}