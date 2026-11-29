#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "receita.h"

#define MAX_NOME 101
#define MAX_INSTRUCOES 201

struct _Receita{
    char medico[MAX_NOME];
    char paciente[MAX_NOME];
    char medicamento[MAX_NOME];
    char instrucoes[MAX_INSTRUCOES];
};

/*
    Função que cria uma receita e retorna o seu endereço de memória
    @param nomeMedicamento: nome do medicamento prescrito na receita
    @param nomePaciente: nome do paciente para quem a receita foi prescrita
    @param nomeMedico: nome do médico que prescreveu a receita
    @param instrucoes: instruções para o uso do medicamento
    @return: endereço de memória da receita criada
*/
Receita *criaReceita(char *nomeMedicamento, char *nomePaciente, char *nomeMedico, char *instrucoes){
    Receita *r = (Receita *)malloc(sizeof(Receita));

    strncpy(r->medicamento, nomeMedicamento, MAX_NOME - 1);
    r->medicamento[MAX_NOME - 1] = '\0';
    strncpy(r->paciente, nomePaciente, MAX_NOME - 1);
    r->paciente[MAX_NOME - 1] = '\0';
    strncpy(r->medico, nomeMedico, MAX_NOME - 1);
    r->medico[MAX_NOME - 1] = '\0';
    strncpy(r->instrucoes, instrucoes, MAX_INSTRUCOES - 1);
    r->instrucoes[MAX_INSTRUCOES - 1] = '\0';

    return r;
}
/*
    Função que lê os dados de uma receita a partir da entrada padrão de acordo com a especificação
    @return: endereço de memória da receita lida
*/
Receita *leReceita(){
    char medico[MAX_NOME], paciente[MAX_NOME];
    char medicamento[MAX_NOME], instrucoes[MAX_INSTRUCOES];
 
    scanf("%[^\n]%*c", medico);
    scanf("%[^\n]%*c", paciente);
    scanf("%[^\n]%*c", medicamento);
    scanf("%[^\n]%*c", instrucoes);
 
    return criaReceita(medicamento, paciente, medico, instrucoes);
}

/*
    Função que calcula o preço de impressão de uma receita de acordo com a especificação
    @param dado: ponteiro genérico para a receita a ser calculada
    @param precoCaractere: preço por caractere utilizado no cálculo
    @return: preço de impressão da receita
*/
float calculaPrecoImpressaoReceita(void *dado, float precoCaractere){
    Receita *r = (Receita *)dado;

    int total = strlen(r->medico) + strlen(r->paciente) + strlen(r->medicamento) + strlen(r->instrucoes);

    return total * precoCaractere;
}

/*
    Função que imprime uma receita de acordo com a especificação (veja os casos de teste)
    @param dado: ponteiro genérico para a receita a ser impressa
*/
void imprimeReceita(void *dado){
    Receita *r = (Receita *)dado;
    printf("- - RECEITA - -\n");
    printf("MEDICAMENTO: %s\n", r->medicamento);
    printf("PACIENTE: %s\n", r->paciente);
    printf("INSTRUCOES: %s\n", r->instrucoes);
    printf("MEDICO: %s\n", r->medico);
    printf("- - - - - - - -\n");
}

/*
    Função que desaloca uma receita
    @param dado: ponteiro genérico para a receita a ser desalocada
*/
void desalocaReceita(void *dado){
    free(dado);
}
