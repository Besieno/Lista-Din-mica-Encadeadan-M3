#ifndef meclib_h
#define meclib_h

#include <iostream>
#include <string>
using namespace std;

//estrutura do produto
struct Produto{
    int Codigo;
    string Nome = " ";
    float Preco;
    Produto *proximo;
};

//estrutura da lista
struct ListaE{
    Produto *inicio;
};

//inicializa lista
bool inicializa_lista (ListaE &lista){
    lista.inicio = NULL;
    return true;
}

//Insere produto no início da lista
bool insere_elemento_lista(ListaE &lista, Produto *prod) {
    if(prod == NULL) {
        return false;
    }
    prod->proximo = lista.inicio;
    lista.inicio = prod;
    
    return true;
}

bool remove_elemento_lista(ListaE &lista, int codigo) {
    Produto *atual = lista.inicio;
    Produto *anterior = NULL;
    
    while (atual != NULL) {
        if(atual->Codigo == codigo) {
            if(anterior == NULL) {
                lista.inicio = atual->proximo;
            } else {
                anterior->proximo = atual->proximo;
            }
            
            delete atual;
            return true;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    
    return false;
}

Produto* consulta_codigo(ListaE &lista, int codigo) {
    Produto *atual = lista.inicio;
    while (atual != NULL) {
        if(atual->Codigo == codigo) {
            return atual;
        }
        atual = atual->proximo;
    }
    
    return NULL;
}

int consulta_nome(Produto *atual, string nome) {
    int achou = 0;
    while(atual != NULL) {
        if(atual->Nome == nome) {
            achou++;
        }

        atual = atual->proximo;
    }

    return achou;
}
#endif