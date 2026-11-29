#include <iostream>
#include <fstream>
#include <string>
#include "meclib.h"
using namespace std;

int lerOpcao() { // Lê a opção escolhida no menu
    int opcao;
	cin >> opcao;
	return opcao;
}

void listar_elementos_lista(Produto *atual) { // Exibe os produtos cadastrados utilizando recursividade
    if(atual == NULL) {
        return;
    }

    cout << "Código: " << atual->Codigo << endl;
    cout << "Nome: " << atual->Nome << endl;
    cout << "Preço: R$ " << atual->Preco << endl;
    cout << "--------------------------" << endl;

    listar_elementos_lista(atual->proximo); // Chama a função novamente passando o próximo produto
}

int chamarMenu(ListaE lista) { // Exibe os produtos cadastrados e apresenta as opções do sistema
    cout << "\033c";
    cout << "===================================================\n";
    cout << "              SISTEMA DE PRODUTOS\n";
    cout << "===================================================\n";
    cout << "\n";
    cout << "\tPRODUTOS CADASTRADOS:\n";
    cout << "\n";
    
    if(lista.inicio == NULL) {  // Verifica se existem produtos cadastrados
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
	opcao = lerOpcao(); // Utiliza a função responsável pela leitura da opção
	return opcao;
}

void consultar_por_codigo(ListaE lista) { // Consulta um produto pelo código e exibe suas informações
    int codigo;

    cout << "Código: ";
    cin >> codigo;

    Produto *resultado = consulta_codigo(lista, codigo); // Recebe o endereço do produto encontrado ou NULL caso não exista    

    if(resultado != NULL) {
        cout << "\033c";
        cout << endl;
        cout << "\n\tProduto encontrado!\n";
        cout << "\n\tProduto: " << resultado->Nome;
        cout << "\n\tPreço: R$ " << resultado->Preco << endl;
    } else {
        cout << "\n\t0\n";
    }
}

void consultar_por_nome(ListaE lista) { // Consulta os produtos pelo nome informado
    string nome;
    
    cin.ignore();
    
    cout << "Nome: ";
    getline(cin, nome);

    Produto *atual = consulta_nome(lista.inicio, nome); // Primeiro produto com o nome informado

    if(atual == NULL) {
        cout << "\n\t0\n";
        return;
    }

    cout << "\033c";
    cout << endl;

    while(atual != NULL) { // Exibe o produto e continua a busca a partir do próximo da lista
        cout << "\n\tProduto encontrado!\n";
        cout << "\n\tCódigo: " << atual->Codigo;
        cout << "\n\tPreço: R$ " << atual->Preco << endl;
        cout << "-------------------\n";

        atual = consulta_nome(atual->proximo, nome);
    }
}

int escolhaOpc() { // Apresenta as opções de consulta e valida a escolha
    int opcao;
    
        cout << "[1] Consultar por código\n";
        cout << "[2] Consultar por nome\n";
        cout << "Escolha: ";
    do {
        cin >> opcao;
        
        if (opcao != 1 and opcao != 2) {
            cout << "\tOpção inválida. Digite novamente: ";
        }
    } while (opcao != 1 and opcao != 2);
    return opcao;
}

void consultar_produto(ListaE lista, int opcao) { // Direciona a consulta conforme a opção escolhida
    if(opcao == 1) {
        consultar_por_codigo(lista);
    } else if(opcao == 2) {
        consultar_por_nome(lista);
    } else {
        cout << "Opção inválida!\n";
    }
}

int validaId(ListaE lista) { // Verifica se o código já existe e se é válido
    int codigo;
    Produto *existe;

    do {
        cin >> codigo;
        existe = consulta_codigo(lista, codigo);

        if(existe != NULL) { // Impede o cadastro de códigos duplicados
            cout << "\n\tCódigo já cadastrado! Digite outro: ";
        }
        else if(codigo < 0) {
            cout << "\n\tCódigo inválido! Digite outro: ";
        }

    } while(existe != NULL or codigo < 0);

    return codigo;
}

float validaPreco() { // Valida o preço antes de retornar o valor informado
    float preco;

    do {
        cin >> preco;

        if(preco <= 0) {
            cout << "\n\tPreço inválido! Digite outro: ";
        }

    } while(preco <= 0);

    return preco;
}

string validaNome() { // Recebe o nome e verifica se não está vazio
    string nome;

    do {
        getline(cin, nome);

        if(nome == "\0" or nome == " ") {
            cout << "\n\tNome inválido! Digite outro: ";
        }

    } while(nome == "\0" or nome == " ");

    return nome;
}


Produto* cadastrar_produto(ListaE &lista) { // Aloca memória e preenche os dados de um novo produto
    Produto *novo = new Produto;
    cout << "\n\tEscreva um código para o produto.";
    cout << "\n\tCódigo: ";
    novo->Codigo = validaId(lista);
    
    cin.ignore();
    
    cout << "\tNome: ";
    novo->Nome = validaNome();

    cout << "\tPreço: ";
    novo->Preco = validaPreco();

    return novo;
}

void excluir_produto(ListaE &lista) { // Solicita o código e remove o produto correspondente
    int codigo;
    cout << "\n\tInforme o código do produto: ";
    cin >> codigo;

    if(remove_elemento_lista(lista, codigo)) {
        cout << "\n\tProduto removido com sucesso!\n";
    } else {
        cout << "\n\tProduto não encontrado!\n";
    }
}

void salvar_lista(ListaE lista, ofstream &file) { // Percorre a lista e grava os dados dos produtos no arquivo
    Produto *atual = lista.inicio;

    while(atual != NULL) {
        file << atual->Codigo << ";" << atual->Nome << ";" << atual->Preco << endl;  // Salva os campos separados por ponto e vírgula 

        atual = atual->proximo;
    }
}

void carregar_lista(ListaE &lista) { // Lê os produtos salvos no arquivo e reconstrói a lista
    ifstream file("produtos.txt");
    if(!file.is_open()) {  // Verifica se o arquivo foi aberto corretamente
        cout << "\tErro ao abrir o arquivo... Tentando novamente.";
        
        file.open("produtos.txt");
        
        if(!file.is_open()) {
            cout << "\n\tNão foi possível abrir o arquivo.";
        }
        return;
    }

    string codigo, nome, preco;
    Produto *ultimo = NULL;

    while(getline(file, codigo, ';')) { // Lê cada campo até chegar ao final do arquivo
        if(!getline(file, nome, ';') or !getline(file, preco)) {
            break;
        }

        Produto *novo = new Produto; // Cria um novo produto e recupera seus dados

        novo->Codigo = stoi(codigo);
        novo->Nome = nome;
        novo->Preco = stof(preco);
        novo->proximo = NULL;

        if(lista.inicio == NULL) { // Insere o primeiro produto ou liga ao último da lista
            lista.inicio = novo;
        } else {
            ultimo->proximo = novo;
        }
        ultimo = novo; // Atualiza o ponteiro para o último produto inserido
    }
    file.close();
}

void liberar_lista(ListaE &lista) {
    while(lista.inicio != NULL) {
        Produto *prox = lista.inicio->proximo; // guarda o próximo ANTES de apagar
        delete lista.inicio;
        lista.inicio = prox;
    }
}

int main() {
    ListaE lista;
    int opcao, opc;
    Produto *dado;

    inicializa_lista(lista); // Inicializa a lista 
    carregar_lista(lista); // recupera os produtos salvos anteriormente

    do {

        opcao = chamarMenu(lista);

        switch(opcao) {

            case 1:
                dado = cadastrar_produto(lista); // Cadastra o produto 
                
                insere_elemento_lista(lista, dado); // insere no início da lista

                cout << "\tProduto cadastrado com sucesso!\n";
                break;

            case 2:
                excluir_produto(lista);
                break;

            case 3 : {
                opc = escolhaOpc();
                
                consultar_produto(lista, opc);
                break;
            }
            case 4:
                cout << "\tEncerrando programa...\n";
                break;

            default:
                cout << "\tOpção inválida!\n";
        }

        if(opcao != 4) {
            cout << "\nPressione ENTER para continuar...";
        
            if(!(opcao == 3 and opc == 2)) { // Na consulta por nome o getline já consumiu o ENTER
                cin.ignore(); // Descarta o ENTER que sobrou da leitura com cin
            }
            cin.ignore(); // Aguarda o ENTER do usuário
        }

    } while(opcao != 4);
 
    ofstream file("produtos.txt"); // Abre o arquivo para salvar a lista antes de encerrar

    if(file.is_open()) {
        salvar_lista(lista, file);
        file.close();
    }
    
    liberar_lista(lista);

    return 0;
}