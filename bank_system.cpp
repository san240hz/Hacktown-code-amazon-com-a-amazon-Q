// bank_system.cpp
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <ctime>
#include <iomanip>
#include <stdexcept>

using namespace std;

// -----------------------
// Estruturas de dados
// -----------------------
struct Transaction {
    string timestamp;
    string type;
    double amount;
    double balanceAfter;
};

class Account {
private:
    int id;
    string owner;
    double balance;
    vector<Transaction> history;

    // Gera timestamp atual
    static string now() {
        time_t t = time(nullptr);
        tm* lt = localtime(&t);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
        return string(buf);
    }

    void record(const string& kind, double amt) {
        history.push_back({ now(), kind, amt, balance });
    }

public:
    Account(int id, const string& owner)
        : id(id), owner(owner), balance(0.0) {
        record("Account created", 0.0);
    }

    int    getId()      const { return id; }
    string getOwner()   const { return owner; }
    double getBalance() const { return balance; }

    void deposit(double amt) {
        if (amt <= 0) throw invalid_argument("Valor deve ser positivo.");
        balance += amt;
        record("Deposit", amt);
    }

    void withdraw(double amt) {
        if (amt <= 0) throw invalid_argument("Valor deve ser positivo.");
        if (amt > balance) throw invalid_argument("Saldo insuficiente.");
        balance -= amt;
        record("Withdraw", amt);
    }

    void transferTo(Account& dest, double amt) {
        if (dest.id == id) throw invalid_argument("Não é possível transferir para a mesma conta.");
        withdraw(amt);
        dest.deposit(amt);
        record("Transfer to " + to_string(dest.id), amt);
        dest.history.back().type = "Transfer from " + to_string(id);
    }

    void printSummary() const {
        cout << "ID: " << setw(3) << id
             << " │ Dono: " << setw(15) << owner
             << " │ Saldo: R$ " << fixed << setprecision(2) << balance
             << "\n";
    }

    void printHistory() const {
        cout << "\n—— Histórico da conta " << id << " (" << owner << ") ——\n";
        for (auto& t : history) {
            cout << t.timestamp
                 << " │ " << setw(15) << t.type
                 << " │ R$ " << setw(8)  << t.amount
                 << " │ Saldo: R$ " << setw(8) << t.balanceAfter
                 << "\n";
        }
        cout << "———————————————\n\n";
    }
};

// -----------------------
// Funções auxiliares de I/O
// -----------------------
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            clearInput();
            return x;
        }
        cout << "Entrada inválida. Digite um número inteiro.\n";
        clearInput();
    }
}

double readDouble(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            clearInput();
            return x;
        }
        cout << "Entrada inválida. Digite um número (ex: 123.45).\n";
        clearInput();
    }
}

string readString(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

Account* findAccount(vector<Account>& accounts, int id) {
    for (auto& acc : accounts)
        if (acc.getId() == id)
            return &acc;
    return nullptr;
}

// -----------------------
// Menu principal
// -----------------------
void printMenu() {
    cout << "\n====== BANCO C++ INTERATIVO ======\n"
         << "1) Criar nova conta\n"
         << "2) Listar contas\n"
         << "3) Depositar\n"
         << "4) Sacar\n"
         << "5) Transferir\n"
         << "6) Ver histórico de conta\n"
         << "0) Sair\n"
         << "Escolha: ";
}

int main() {
    vector<Account> accounts;
    int nextId = 1;

    while (true) {
        printMenu();
        int opc = readInt("");
        try {
            switch (opc) {
                case 1: {
                    string nome = readString("Nome do titular: ");
                    accounts.emplace_back(nextId, nome);
                    cout << "Conta criada com ID " << nextId << ".\n";
                    nextId++;
                    break;
                }
                case 2:
                    if (accounts.empty()) {
                        cout << "Nenhuma conta cadastrada.\n";
                    } else {
                        cout << "\n—— Lista de Contas ——\n";
                        for (auto& acc : accounts)
                            acc.printSummary();
                        cout << "—————————————\n";
                    }
                    break;

                case 3: {
                    int id = readInt("ID da conta para depósito: ");
                    auto* acc = findAccount(accounts, id);
                    if (!acc) throw invalid_argument("Conta não encontrada.");
                    double v = readDouble("Valor a depositar: R$ ");
                    acc->deposit(v);
                    cout << "Depósito realizado.\n";
                    break;
                }
                case 4: {
                    int id = readInt("ID da conta para saque: ");
                    auto* acc = findAccount(accounts, id);
                    if (!acc) throw invalid_argument("Conta não encontrada.");
                    double v = readDouble("Valor a sacar: R$ ");
                    acc->withdraw(v);
                    cout << "Saque realizado.\n";
                    break;
                }
                case 5: {
                    int from = readInt("ID da conta origem: ");
                    int to   = readInt("ID da conta destino: ");
                    auto* a1 = findAccount(accounts, from);
                    auto* a2 = findAccount(accounts, to);
                    if (!a1 || !a2) throw invalid_argument("Conta origem ou destino não encontrada.");
                    double v = readDouble("Valor a transferir: R$ ");
                    a1->transferTo(*a2, v);
                    cout << "Transferência concluída.\n";
                    break;
                }
                case 6: {
                    int id = readInt("ID da conta para histórico: ");
                    auto* acc = findAccount(accounts, id);
                    if (!acc) throw invalid_argument("Conta não encontrada.");
                    acc->printHistory();
                    break;
                }
                case 0:
                    cout << "Obrigado por usar o Banco C++! Até logo.\n";
                    return 0;
                default:
                    cout << "Opção inválida. Tente novamente.\n";
            }
        }
        catch (const exception& e) {
            cout << "Erro: " << e.what() << "\n";
        }
    }
}