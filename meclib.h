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
    Produto *proximo; // Aponta para o próximo produto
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
    
    prod->proximo = lista.inicio; // O novo produto passa a apontar para o antigo primeiro
    lista.inicio = prod; // Atualiza o início para o novo produto
    
    return true;
}

// Procura um produto pelo código e remove ele da lista
bool remove_elemento_lista(ListaE &lista, int codigo) { 
    Produto *atual = lista.inicio;
    Produto *anterior = NULL;
    
    while (atual != NULL) { // Percorre a lista procurando o código informado
        if(atual->Codigo == codigo) { 
            if(anterior == NULL) { // Caso seja o primeiro elemento, atualiza o início
                lista.inicio = atual->proximo;
            } else {
                anterior->proximo = atual->proximo; // Liga o elemento anterior ao próximo, pulando o removido
            }
            
            delete atual; // Libera a memória do produto removido
            return true;
        }
        anterior = atual; // Avança os ponteiros para continuar a busca
        atual = atual->proximo;
    }
    
    return false;
}

// Retorna o endereço do produto que possui o código informado
Produto* consulta_codigo(ListaE &lista, int codigo) {
    Produto *atual = lista.inicio;
    
    while (atual != NULL) { // Percorre a lista até encontrar o código ou chegar ao final
        if(atual->Codigo == codigo) {
            return atual;
        }
        atual = atual->proximo;
    }
    
    return NULL;
}

// Conta quantos produtos possuem o nome informado
Produto* consulta_nome(Produto *atual, string nome) { // Procura, a partir do produto informado, o primeiro que possui o nome informado
    while(atual != NULL) { // Percorre a lista até encontrar o nome ou chegar ao final
        if(atual->Nome == nome) {
            return atual; // Retorna o endereço do produto 
        }
        atual = atual->proximo;
    }
    
    return NULL; // Retorna NULL caso não exista
}
#endif