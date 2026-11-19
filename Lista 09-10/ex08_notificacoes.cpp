#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

class Notificacao {
protected:
    string destinatario;
    string mensagem;

public:
    Notificacao(const string& d, const string& m) : destinatario(d), mensagem(m) {}

    virtual void enviar() const = 0;

    virtual ~Notificacao() {
        cout << "  (notificacao para " << destinatario << " descartada)" << endl;
    }
};

class Email : public Notificacao {
private:
    string assunto;

public:
    Email(const string& d, const string& a, const string& m) : Notificacao(d, m), assunto(a) {}

    void enviar() const override {
        cout << "[EMAIL] Para: " << destinatario << endl;
        cout << "        Assunto: " << assunto << endl;
        cout << "        " << mensagem << endl;
    }
};

class SMS : public Notificacao {
public:
    SMS(const string& telefone, const string& m) : Notificacao(telefone, m) {}

    void enviar() const override {
        string texto = mensagem.size() > 40 ? mensagem.substr(0, 40) + "..." : mensagem;
        cout << "[SMS] Para " << destinatario << ": " << texto << endl;
    }
};

class NotificacaoPush : public Notificacao {
private:
    string aplicativo;

public:
    NotificacaoPush(const string& dispositivo, const string& app, const string& m)
        : Notificacao(dispositivo, m), aplicativo(app) {}

    void enviar() const override {
        cout << "[PUSH] " << aplicativo << " -> " << destinatario << ": " << mensagem << endl;
    }
};

class CentralNotificacoes {
private:
    vector<unique_ptr<Notificacao>> fila;

public:
    void adicionar(unique_ptr<Notificacao> n) {
        fila.push_back(move(n));
    }

    void enviarTodas() const {
        for (const auto& n : fila)
            n->enviar();
    }
};

int main() {
    CentralNotificacoes central;

    central.adicionar(make_unique<Email>("ana@email.com", "Pedido confirmado", "Seu pedido #1042 foi confirmado."));
    central.adicionar(make_unique<SMS>("(65) 99999-0000", "Seu codigo de verificacao e 482913. Nao compartilhe com ninguem."));
    central.adicionar(make_unique<NotificacaoPush>("Celular do Bruno", "LojaApp", "Seu pedido saiu para entrega!"));
    central.adicionar(make_unique<Email>("carlos@email.com", "Nova fatura", "Sua fatura de novembro esta disponivel."));

    cout << "Enviando notificacoes:" << endl << endl;
    central.enviarTodas();

    cout << endl << "Fim do programa:" << endl;
    return 0;
}
