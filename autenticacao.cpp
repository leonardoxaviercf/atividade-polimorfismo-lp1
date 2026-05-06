#include <iostream>
#include <string>
using namespace std;

class Autenticacao {
public:
    void autenticar() {
        coletarDados();

        if (validarDados()) {
            iniciarSessao();
        } else {
            cout << "Falha na autenticacao. Dados invalidos." << endl;
        }
    }

protected:
    virtual void coletarDados() = 0;
    virtual bool validarDados() = 0;

    void iniciarSessao() {
        cout << "Autenticacao realizada com sucesso!" << endl;
        cout << "Sessao do usuario iniciada." << endl;
    }
};

class LoginSenha : public Autenticacao {
private:
    string login;
    string senha;

protected:
    void coletarDados() override {
        cout << "\n=== Login com usuario e senha ===" << endl;
        cout << "Digite o login: ";
        cin >> login;

        cout << "Digite a senha: ";
        cin >> senha;
    }

    bool validarDados() override {
        return login.length() > 4 && senha.length() > 8;
    }
};

class GoogleAuth : public Autenticacao {
private:
    string email;

protected:
    void coletarDados() override {
        cout << "\n=== Login com Google ===" << endl;
        cout << "Digite seu e-mail Google: ";
        cin >> email;
    }

    bool validarDados() override {
        string dominio = "@gmail.com";

        if (email.length() < dominio.length()) {
            return false;
        }

        return email.substr(email.length() - dominio.length()) == dominio;
    }
};

class QRCodeAuth : public Autenticacao {
private:
    string codigo;

protected:
    void coletarDados() override {
        cout << "\n=== Login com QR Code ===" << endl;
        cout << "Digite o codigo do QR Code: ";
        cin >> codigo;
    }

    bool validarDados() override {
        return codigo == "QR12345";
    }
};

int main() {
    int opcao;
    Autenticacao* autenticacao = nullptr;

    cout << "==============================" << endl;
    cout << " Sistema de Login - Discord" << endl;
    cout << "==============================" << endl;
    cout << "1 - Login e senha" << endl;
    cout << "2 - Google" << endl;
    cout << "3 - QR Code" << endl;
    cout << "Escolha uma opcao: ";
    cin >> opcao;

    switch (opcao) {
        case 1:
            autenticacao = new LoginSenha();
            break;

        case 2:
            autenticacao = new GoogleAuth();
            break;

        case 3:
            autenticacao = new QRCodeAuth();
            break;

        default:
            cout << "Opcao invalida." << endl;
            return 0;
    }

    autenticacao->autenticar();

    delete autenticacao;

    return 0;
}