#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Produto {
    string nome;
    double preco;

public:
    virtual void imprimir() {
        cout << "Nome: " << nome << " | Preco: " << preco << endl;
    }

    Produto(string n, double p) : nome(n), preco(p) {
        cout << "Produto criado." << endl;
    }

    virtual ~Produto() {
        cout << "Objeto destruido." << endl;
    }
};

class ProdutoLimpeza : public Produto {
    string tipoUso;

public:
    void imprimir() override {
        Produto::imprimir();
        cout << "Tipo uso: " << tipoUso << endl;
    }

    ProdutoLimpeza(string n, double p, string t) : Produto(n, p), tipoUso(t) {
        cout << "Produto limpeza criado." << endl;
    }

    ~ProdutoLimpeza() {
        cout << "Produto limpeza destruido." << endl;
    }
};

class ProdutoAlimenticio : public Produto {
    string dataValidade;

public:
    void imprimir() override {
        Produto::imprimir();
        cout << "Data de validade: " << dataValidade << endl;
    }

    ProdutoAlimenticio(string n, double p, string dv) : Produto(n, p), dataValidade(dv) {
        cout << "Produto alimenticio criado." << endl;
    }

    ~ProdutoAlimenticio() {
        cout << "Produto alimenticio destruido." << endl;
    }
};

class ProdutoEletronico : public Produto {
    double voltagem;
    double garantia;

public:
    void imprimir() override {
        Produto::imprimir();
        cout << "Voltagem: " << voltagem << " volts" << endl;
        cout << "Garantia: " << garantia << " anos" << endl;
    }

    ProdutoEletronico(string n, double p, double v, double g) : Produto(n, p), voltagem(v), garantia(g) {
        cout << "Produto eletronico criado." << endl;
    }

    ~ProdutoEletronico() {
        cout << "Produto eletronico destruido." << endl;
    }
};

int main() {
    vector<Produto*> listaProdutos;
    int opc;

    do {
        cout << "\n=== Sistema de Cadastro ===" << endl;
        cout << "1. Cadastrar Produto de Limpeza" << endl;
        cout << "2. Cadastrar Produto Alimenticio" << endl;
        cout << "3. Cadastrar Produto Eletronico" << endl;
        cout << "4. Exibir Todos os Produtos" << endl;
        cout << "0. Sair" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opc;

        if (opc == 1) {
            string nome, tipoUso;
            double preco;

            cout << "Nome: ";
            cin >> ws;
            getline(cin, nome);

            cout << "Preco: ";
            cin >> preco;

            cout << "Tipo uso: ";
            cin >> ws;
            getline(cin, tipoUso);

            listaProdutos.push_back(new ProdutoLimpeza(nome, preco, tipoUso));
            cout << "Produto cadastrado!" << endl;
        } else if (opc == 2) {
            string nome, dataValidade;
            double preco;

            cout << "Nome: ";
            cin >> ws;
            getline(cin, nome);

            cout << "Preco: ";
            cin >> preco;

            cout << "Data validade: ";
            cin >> ws;
            getline(cin, dataValidade);

            listaProdutos.push_back(new ProdutoAlimenticio(nome, preco, dataValidade));
            cout << "Produto cadastrado" << endl;
        } else if (opc == 3) {
            string nome;
            double preco, voltagem, garantia;

            cout << "Nome: ";
            cin >> ws;
            getline(cin, nome);

            cout << "Preco: ";
            cin >> preco;

            cout << "Voltagem: ";
            cin >> voltagem;

            cout << "Garantia: ";
            cin >> garantia;

            listaProdutos.push_back(new ProdutoEletronico(nome, preco, voltagem, garantia));
            cout << "Produto cadastrado!" << endl;
        } else if (opc == 4) {
            cout << "\n--- Produtos Cadastrados ---" << endl;

            for (Produto* p : listaProdutos) {
                p->imprimir();
                cout << "----------------------------" << endl;
            }
        } else if (opc == 0) {
            cout << "Encerrando o sistema..." << endl;
        } else {
            cout << "Digite uma opcao valida!" << endl;
        }
    } while (opc != 0);

    for (Produto* p : listaProdutos) {
        delete p;
    }
    listaProdutos.clear();

    return 0;
}