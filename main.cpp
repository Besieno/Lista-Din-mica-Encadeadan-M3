#include <iostream>
#include <fstream>
#include <string>
#include "meclib.h"
using namespace std;

int lerOpcao() { // Lê a opção do menu e repete a leitura enquanto o valor estiver fora do intervalo permitido
    int opcao;
	cin >> opcao;
	return opcao;
}

void listar_elementos_lista(Produto *atual) {
    if(atual == NULL) {
        return;
    }

    cout << "Código: " << atual->Codigo << endl;
    cout << "Nome: " << atual->Nome << endl;
    cout << "Preço: R$ " << atual->Preco << endl;
    cout << "--------------------------" << endl;

    listar_elementos_lista(atual->proximo);
}

int chamarMenu(ListaE lista) {
    cout << "\033c";
    cout << "===================================================\n";
    cout << "              SISTEMA DE PRODUTOS\n";
    cout << "===================================================\n";
    cout << "\n";
    cout << "\tPRODUTOS CADASTRADOS:\n";
    cout << "\n";
    
    if(lista.inicio == NULL) {
        cout << "\tAinda está vazio...\n";
    } else {
        listar_elementos_lista(lista.inicio);
    }
    
    
    cout << "\n";
    cout << "===================================================\n";
    cout << "              MENU DE OPÇÕES\n";
    cout << "===================================================\n";
    cout << "\n";
    cout << "   [1]  Inserir produto\n";
    cout << "   [2]  Excluir produto\n";
    cout << "   [3]  Consultar produto\n";
    cout << "   [4]  Encerrar\n";
    cout << "\n";
    cout << "---------------------------------------------------\n";

	int opcao;
	cout << "\n\tEscolha uma opção: ";
	opcao = lerOpcao(); // Reutiliza a função responsável pela validação do menu
	return opcao;
}

void consultar_produto(ListaE lista) {
    int opcao;

    cout << "[1] Consultar por código\n";
    cout << "[2] Consultar por nome\n";
    cout << "Escolha: ";
    cin >> opcao;

    if(opcao == 1) {
        int codigo;
        cout << "Código: ";
        cin >> codigo;

        Produto *resultado = consulta_codigo(lista, codigo);

        if(resultado != NULL) {
            cout << "Produto: " << resultado->Nome << endl;
            cout << "Preço: R$ " << resultado->Preco << endl;
        } else {
            cout << "0\n";
        }
    } else if(opcao == 2) {
        string nome;
        cin.ignore();
    
        cout << "Nome: ";
        getline(cin, nome);
    
        int quantidade = consulta_nome(lista.inicio, nome);
    
        if(quantidade > 0) {
            Produto *atual = lista.inicio;
            
            cout << endl;
            while(atual != NULL) {
                if(atual->Nome == nome) {
                    cout << "Código: " << atual->Codigo << endl;
                    cout << "Preço: R$ " << atual->Preco << endl;
                    cout << "-------------------\n";
                }
    
                atual = atual->proximo;
            }
        } else {
            cout << "0\n";
        }
    }
}

int validaId(ListaE lista) {
    int codigo;

    do {
        cin >> codigo;

        if(consulta_codigo(lista, codigo) != NULL) {
            cout << "Código já cadastrado! Digite outro...\n";
        }
        else if(codigo < 0) {
            cout << "Código inválido! Digite outro...\n";
        }

    } while(consulta_codigo(lista, codigo) != NULL or codigo < 0);

    return codigo;
}

float validaPreco() {
    float preco;

    do {
        cin >> preco;

        if(preco <= 0) {
            cout << "Preço inválido! Digite outro...\n";
        }

    } while(preco <= 0);

    return preco;
}

string validaNome() {
    string nome;

    do {
        getline(cin, nome);

        if(nome == "\0" or nome == " ") {
            cout << "nome inválido! Digite outro...\n";
        }

    } while(nome == "\0" or nome == " ");

    return nome;
}


void inserir_produto(ListaE &lista) {
    Produto *novo = new Produto;

    cout << "Código: ";
    novo->Codigo = validaId(lista);
    
    cin.ignore();
    
    cout << "Nome: ";
    novo->Nome = validaNome();

    cout << "Preço: ";
    novo->Preco = validaPreco();

    insere_elemento_lista(lista, novo);

    cout << "Produto cadastrado com sucesso!\n";
}

void excluir_produto(ListaE &lista) {
    int codigo;
    
    cout << "Informe o código do produto: ";
    cin >> codigo;

    if(remove_elemento_lista(lista, codigo)) {
        cout << "Produto removido com sucesso!\n";
    } else {
        cout << "Produto não encontrado!\n";
    }
}

void salvar_lista(ListaE lista, ofstream &file) {
    Produto *atual = lista.inicio;

    while(atual != NULL) {
        file << atual->Codigo << ";" << atual->Nome << ";" << atual->Preco << endl;

        atual = atual->proximo;
    }
}

void carregar_lista(ListaE &lista) {
    ifstream file("produtos.txt");
    if(!file.is_open()) {
        cout << "Erro ao abrir o arquivo... Tentando novamente.";
        
        file.open("produto.txt");
        
        if(!file.is_open()) {
            cout << "\nNão foi possível abrir o arquivo.";
        }
        return;
    }

    string codigo, nome, preco;
    Produto *ultimo = NULL;

    while(getline(file, codigo, ';')) {
        if(!getline(file, nome, ';') or !getline(file, preco)) {
            break;
        }

        Produto *novo = new Produto;

        novo->Codigo = stoi(codigo);
        novo->Nome = nome;
        novo->Preco = stof(preco);
        novo->proximo = NULL;

        if(lista.inicio == NULL) {
            lista.inicio = novo;
        } else {
            ultimo->proximo = novo;
        }
        ultimo = novo;
    }
    file.close();
}



int main() {
    ListaE lista;
    int opcao;

    inicializa_lista(lista);
    carregar_lista(lista);

    do {

        opcao = chamarMenu(lista);

        switch(opcao) {

            case 1:
                inserir_produto(lista);
                break;

            case 2:
                excluir_produto(lista);
                break;

            case 3:
                consultar_produto(lista);
                break;

            case 4:
                cout << "Encerrando programa...\n";
                break;

            default:
                cout << "Opção inválida!\n";
        }

        if(opcao != 4) {
            cout << "\nPressione ENTER para continuar...";
            cin.ignore();
            cin.ignore();
        }

    } while(opcao != 4);

    ofstream file("produtos.txt");

    if(file.is_open()) {
        salvar_lista(lista, file);
        file.close();
    }

    return 0;
}