#include <stdlib.h>
#include "fila_imp.h"

typedef struct _Celula Celula;
 
struct _Celula
{
    Documento *doc;
    Celula *prox;
};

struct _FilaImp
{
    Celula *primeiro;
    Celula *ultimo;
    int qtd;
};

/*
    Função que cria uma fila de impressão e retorna o seu endereço de memória
    @return: endereço de memória da fila de impressão criada
*/
FilaImp *criaFilaImp(){
    FilaImp *f = (FilaImp *)malloc(sizeof(FilaImp));
    f->primeiro = NULL;
    f->ultimo = NULL;
    f->qtd = 0;
    return f;
}

/*
    Função que desaloca uma fila de impressão
    @param f: ponteiro para a fila de impressão a ser desalocada
*/
void desalocaFilaImp(FilaImp *f){
    if(!f){
        return;
    }

    Celula *c = f->primeiro;
    while(c){
        Celula *prox = c->prox;
        desalocaDocumento(c->doc);
        free(c);
        c = prox;
    }

    free(f);
}

/*
    Função que insere um documento na fila de impressão de acordo com a especificação
    @param f: ponteiro para a fila de impressão onde o documento será inserido
    @param dado: ponteiro genérico para o dado do documento a ser inserido
    @param imprime: ponteiro para a função de impressão do dado do documento genérico
    @param desaloca: ponteiro para a função de desalocação do dado do documento genérico
    @param calculaPreco: ponteiro para a função de cálculo do preço do dado do documento genérico
*/
void insereDocumentoFilaImp(FilaImp *f, void *dado, func_ptr_imprime imprime,
                            func_ptr_desaloca desaloca, func_ptr_calculaPreco calculaPreco){
    Celula *c = (Celula *)malloc(sizeof(Celula));
    c->doc = criaDocumento(dado, imprime, desaloca, calculaPreco);
    c->prox = NULL;

    if(f->ultimo){
        f->ultimo->prox = c;
    }else{
        f->primeiro = c;
    }

    f->ultimo = c;
    f->qtd++;
}

/*
    Função que retorna a quantidade de documentos na fila de impressão
    @param f: ponteiro para a fila de impressão
    @return: quantidade de documentos na fila de impressão
*/
int quantidadeDocumentosNaFilaImp(FilaImp *f){
    return f->qtd;
}

/*
    Função que calcula o preço total de impressão de todos os documentos na fila de impressão
    @param f: ponteiro para a fila de impressão
    @param precoCaractere: preço por caractere utilizado no cálculo
    @return: preço total de impressão da fila
*/
float precoTotalImpressaoFilaImp(FilaImp *f, float precoCaractere){
    float total = 0;

    for(Celula *c = f->primeiro; c; c = c->prox){
        total += calculaPrecoImpressaoDocumento(c->doc, precoCaractere);
    }

    return total;
}

/*
    Função que imprime toda a fila de impressão
    Obviamente, se não houver elementos na fila, a função não deve fazer nada.
    @param f: ponteiro para a fila de impressão
*/
void imprimeFilaImp(FilaImp *f){
    for(Celula *c = f->primeiro; c; c = c->prox){
        imprimeDocumento(c->doc);
    }
}
