#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila_imp.h"
#include "receita.h"

/* ---------- Encaminhamento (definido aqui, usado pela fila via callbacks) ---------- */

typedef struct
{
    char medico[101];
    char paciente[101];
    char especialidade[51];
    char motivo[201];
} Encaminhamento;

void imprimeEncaminhamento(void *dado)
{
    Encaminhamento *e = (Encaminhamento *)dado;
    printf("- - ENCAMINHAMENTO - -\n");
    printf("PACIENTE: %s\n", e->paciente);
    printf("ESPECIALIDADE: %s\n", e->especialidade);
    printf("MOTIVO: %s\n", e->motivo);
    printf("MEDICO: %s\n", e->medico);
    printf("- - - - - - - - - - - -\n");
}

void desalocaEncaminhamento(void *dado)
{
    free(dado);
}

float calculaPrecoEncaminhamento(void *dado, float precoCaractere)
{
    Encaminhamento *e = (Encaminhamento *)dado;
    int total = strlen(e->medico) + strlen(e->paciente) +
                strlen(e->especialidade) + strlen(e->motivo);
    return total * precoCaractere;
}

/* ---------- Exame (definido aqui, usado pela fila via callbacks) ---------- */

typedef struct
{
    char medico[101];
    char paciente[101];
    char descricao[101];
} Exame;

void imprimeExame(void *dado)
{
    Exame *e = (Exame *)dado;
    printf("- - EXAME - -\n");
    printf("PACIENTE: %s\n", e->paciente);
    printf("SOLICITACAO: %s\n", e->descricao);
    printf("MEDICO: %s\n", e->medico);
    printf("- - - - - - -\n");
}

void desalocaExame(void *dado)
{
    free(dado);
}

float calculaPrecoExame(void *dado, float precoCaractere)
{
    Exame *e = (Exame *)dado;
    int total = strlen(e->medico) + strlen(e->paciente) + strlen(e->descricao);
    return total * precoCaractere;
}

/* ---------- main ---------- */

int main()
{
    char linha[512];
    float precoCaractere = 0;

    scanf("%f%*c", &precoCaractere);

    FilaImp *fila = criaFilaImp();

    while (scanf("%[^\n]%*c", linha) == 1)
    {
        if (strcmp(linha, "FIM") == 0)
            break;

        if (strcmp(linha, "RECEITA") == 0)
        {
            Receita *r = leReceita();
            insereDocumentoFilaImp(fila, r, imprimeReceita, desalocaReceita,
                                   calculaPrecoImpressaoReceita);
        }
        else if (strcmp(linha, "ENCAMINHAMENTO") == 0)
        {
            Encaminhamento *e = (Encaminhamento *)malloc(sizeof(Encaminhamento));
            scanf("%[^\n]%*c", e->medico);
            scanf("%[^\n]%*c", e->paciente);
            scanf("%[^\n]%*c", e->especialidade);
            scanf("%[^\n]%*c", e->motivo);
            insereDocumentoFilaImp(fila, e, imprimeEncaminhamento, desalocaEncaminhamento,
                                   calculaPrecoEncaminhamento);
        }
        else if (strcmp(linha, "EXAME") == 0)
        {
            Exame *e = (Exame *)malloc(sizeof(Exame));
            scanf("%[^\n]%*c", e->medico);
            scanf("%[^\n]%*c", e->paciente);
            scanf("%[^\n]%*c", e->descricao);
            insereDocumentoFilaImp(fila, e, imprimeExame, desalocaExame,
                                   calculaPrecoExame);
        }
        else if (strcmp(linha, "QUANTIDADE") == 0)
        {
            printf("- QUANTIDADE DE DOCUMENTOS NA FILA: %d\n", quantidadeDocumentosNaFilaImp(fila));
        }
        else if (strcmp(linha, "PRECO") == 0)
        {
            printf("- PRECO TOTAL DA FILA: R$ %.2f\n", precoTotalImpressaoFilaImp(fila, precoCaractere));
        }
        else if (strcmp(linha, "IMPRIME") == 0 || strcmp(linha, "IMPRIMIR") == 0)
        {
            imprimeFilaImp(fila);
        }
    }

    desalocaFilaImp(fila);
    return 0;
}