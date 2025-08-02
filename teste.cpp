#include <iostream>
#include <vector>
#include <string>
#include <limits> // para clear()

using namespace std;

// Armazena cada entrada do histórico
vector<string> historico;

// Função para limpar o buffer de entrada em caso de erro
void limpaBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Lê e valida um número do usuário
double leNumero(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            limpaBuffer();
            return x;
        } else {
            cout << "Entrada inválida. Tente de novo.\n";
            limpaBuffer();
        }
    }
}

// Executa uma operação e retorna o resultado
double fazCalculo(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) {
                cout << "Erro: divisão por zero!\n";
                return numeric_limits<double>::quiet_NaN();
            }
            return a / b;
        default:
            cout << "Operador desconhecido.\n";
            return numeric_limits<double>::quiet_NaN();
    }
}

// Mostra o menu e retorna a opção do usuário
int menu() {
    cout << "\n=== CALCULADORA INTERATIVA ===\n";
    cout << "1) Novo cálculo\n";
    cout << "2) Ver histórico\n";
    cout << "3) Limpar histórico\n";
    cout << "0) Sair\n";
    cout << "Escolha: ";
    int opc;
    cin >> opc;
    limpaBuffer();
    return opc;
}

// Imprime todo o histórico
void mostraHistorico() {
    if (historico.empty()) {
        cout << "Histórico vazio.\n";
        return;
    }
    cout << "\n-- Histórico de cálculos --\n";
    for (const auto& linha : historico) {
        cout << linha << "\n";
    }
}

int main() {
    bool rodando = true;
    while (rodando) {
        switch (menu()) {
            case 1: {
                double x = leNumero("Digite o primeiro número: ");
                double y = leNumero("Digite o segundo número: ");
                cout << "Operação (+ - * /): ";
                char op; 
                cin >> op; 
                limpaBuffer();

                double res = fazCalculo(x, y, op);
                if (!isnan(res)) {
                    // Registra no histórico
                    historico.push_back(
                        to_string(x) + " " + op + " " + to_string(y) +
                        " = " + to_string(res)
                    );
                    cout << "Resultado: " << res << "\n";
                }
                break;
            }
            case 2:
                mostraHistorico();
                break;
            case 3:
                historico.clear();
                cout << "Histórico limpo.\n";
                break;
            case 0:
                rodando = false;
                cout << "Encerrando calculadora. Até mais!\n";
                break;
            default:
                cout << "Opção inválida. Tente novamente.\n";
        }
    }
    return 0;
}