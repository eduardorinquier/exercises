#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "base_alunos.h"
#include "aluno.h"

/**
 * @brief Estrutura para representar uma base de alunos.
 */
struct BaseAlunos{
    tAluno **alunos;
    int qtdAlunos;
};

/**
 * @brief Função para criar uma nova base de alunos.
 * 
 * @return Um ponteiro para a base de alunos recém-criada. Se houver erro na alocação de memória, o programa é encerrado.
 */
tBaseAlunos* CriarBaseAlunos(){
    tBaseAlunos *baseAlunos = (tBaseAlunos *) malloc (sizeof(tBaseAlunos));

    baseAlunos->alunos = NULL;
    baseAlunos->qtdAlunos = 0;

    return baseAlunos;
}

/**
 * @brief Função para destruir uma base de alunos.
 * 
 * @param baseAlunos A base de alunos a ser destruída.
 */
void DestruirBaseAlunos(tBaseAlunos* baseAlunos){
    for(int i = 0; i < baseAlunos->qtdAlunos; i++){
        DestruirAluno(baseAlunos->alunos[i]);
    }
    free(baseAlunos->alunos);
    free(baseAlunos);
}

/**
 * @brief Função para ler uma base de alunos de um arquivo binário.
 * 
 * @param baseAlunos A base de alunos para ler o arquivo.
 * @param nomeArquivo O nome do arquivo a ser lido.
 */
void LerBaseAlunos(tBaseAlunos* baseAlunos, char* nomeArquivo){
    FILE *arq = fopen(nomeArquivo, "rb");
    if(arq == NULL){
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        exit(1);
    }

    fread(&baseAlunos->qtdAlunos, sizeof(int), 1, arq);

    baseAlunos->alunos = (tAluno**) malloc(baseAlunos->qtdAlunos * sizeof(tAluno*));
    if (baseAlunos->alunos == NULL) {
        printf("Erro na alocacao de memoria\n");
        exit(1);
    }

    for(int i = 0; i < baseAlunos->qtdAlunos; i++){
        baseAlunos->alunos[i] = LeAluno(arq);
    }

    fclose(arq);
}

/**
 * @brief Função para obter o coeficiente de rendimento médio de uma base de alunos.
 * 
 * @param baseAlunos A base de alunos para obter o coeficiente de rendimento médio.
 * @return O coeficiente de rendimento médio da base de alunos.
 */
float GetCoeficienteRendimentoMedioBaseAlunos(tBaseAlunos* baseAlunos){
    if(baseAlunos->qtdAlunos == 0){
        return 0;
    }
    float soma = 0;

    for(int i = 0; i < baseAlunos->qtdAlunos; i++){
        soma += GetCoeficienteRendimentoAluno(baseAlunos->alunos[i]);
    }

    return soma/baseAlunos->qtdAlunos;
}

// _BASE_ALUNOS_H_