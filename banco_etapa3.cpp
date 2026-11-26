// INF101 - Programacao de Computadores I - UNIVICOSA
// Sistema de Registro e Gestao de Contas Bancarias - ETAPA 3
// Etapa 2 + persistencia dos dados em arquivos (contas.txt e movimentacoes.txt)

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <fstream>   // ofstream e ifstream
#include <cstdlib>   // atoi e atof
using namespace std;

// ---------- Dados das contas (globais, para as funcoes enxergarem) ----------
const int MAX_CONTAS = 100;

int numeroConta[MAX_CONTAS];
string nomeCliente[MAX_CONTAS];
string cpf[MAX_CONTAS];
int tipoConta[MAX_CONTAS];      // 1 = corrente, 2 = poupanca
double saldo[MAX_CONTAS];
bool contaAtiva[MAX_CONTAS];

int quantidadeContas = 0;

// ---------- Historico de movimentacoes ----------
const int MAX_MOVIMENTACOES = 500;

int contaMovimentacao[MAX_MOVIMENTACOES];
char tipoMovimentacao[MAX_MOVIMENTACOES];   // 'D' deposito, 'S' saque
double valorMovimentacao[MAX_MOVIMENTACOES];

int quantidadeMovimentacoes = 0;

// ---------- Funcoes de arquivo ----------

// Grava TODAS as contas dos arrays em contas.txt (substitui o conteudo anterior)
// Formato de cada linha: numero;nome;cpf;tipo;saldo;ativa
void salvarContas() {
    ofstream arquivo("contas.txt");
    if (arquivo.is_open()) {
        arquivo << fixed << setprecision(2);   // saldo com 2 casas (ex.: 700.00)
        for (int i = 0; i < quantidadeContas; i++) {
            arquivo << numeroConta[i] << ";"
                    << nomeCliente[i] << ";"
                    << cpf[i] << ";"
                    << tipoConta[i] << ";"
                    << saldo[i] << ";"
                    << contaAtiva[i] << endl;
        }
        arquivo.close();
    }
    else {
        cout << "Erro ao abrir contas.txt para gravacao!" << endl;
    }
}

// Grava TODAS as movimentacoes dos arrays em movimentacoes.txt
// Formato de cada linha: conta;tipo;valor
void salvarMovimentacoes() {
    ofstream arquivo("movimentacoes.txt");
    if (arquivo.is_open()) {
        arquivo << fixed << setprecision(2);
        for (int i = 0; i < quantidadeMovimentacoes; i++) {
            arquivo << contaMovimentacao[i] << ";"
                    << tipoMovimentacao[i] << ";"
                    << valorMovimentacao[i] << endl;
        }
        arquivo.close();
    }
    else {
        cout << "Erro ao abrir movimentacoes.txt para gravacao!" << endl;
    }
}

// Le contas.txt e preenche os arrays. Se o arquivo nao existe
// (primeira execucao), o sistema simplesmente comeca sem contas.
void carregarContas() {
    ifstream arquivo("contas.txt");
    if (!arquivo.is_open()) {
        return;
    }

    string campo;
    quantidadeContas = 0;

    // getline com ';' le ate o ponto e virgula; o ultimo campo le ate o fim da linha
    while (quantidadeContas < MAX_CONTAS && getline(arquivo, campo, ';')) {
        if (campo == "") {
            continue;   // ignora linha em branco
        }
        numeroConta[quantidadeContas] = atoi(campo.c_str());

        getline(arquivo, nomeCliente[quantidadeContas], ';');
        getline(arquivo, cpf[quantidadeContas], ';');

        getline(arquivo, campo, ';');
        tipoConta[quantidadeContas] = atoi(campo.c_str());

        getline(arquivo, campo, ';');
        saldo[quantidadeContas] = atof(campo.c_str());

        getline(arquivo, campo);   // ultimo campo da linha
        contaAtiva[quantidadeContas] = (campo.size() > 0 && campo[0] == '1');

        quantidadeContas++;
    }
    arquivo.close();
}

// Le movimentacoes.txt e preenche os arrays do historico
void carregarMovimentacoes() {
    ifstream arquivo("movimentacoes.txt");
    if (!arquivo.is_open()) {
        return;
    }

    string campo;
    quantidadeMovimentacoes = 0;

    while (quantidadeMovimentacoes < MAX_MOVIMENTACOES && getline(arquivo, campo, ';')) {
        if (campo == "") {
            continue;
        }
        contaMovimentacao[quantidadeMovimentacoes] = atoi(campo.c_str());

        getline(arquivo, campo, ';');
        tipoMovimentacao[quantidadeMovimentacoes] = campo[0];

        getline(arquivo, campo);
        valorMovimentacao[quantidadeMovimentacoes] = atof(campo.c_str());

        quantidadeMovimentacoes++;
    }
    arquivo.close();
}

// ---------- Programa principal ----------
int main() {
    // Ao iniciar, recupera os dados gravados em execucoes anteriores
    carregarContas();
    carregarMovimentacoes();

    int opcao;
    cout << fixed << setprecision(2);   // valores com 2 casas decimais na tela

    do {
        cout << "\n===== BANCO INF101 =====" << endl;
        cout << "1 - Cadastrar conta" << endl;
        cout << "2 - Listar contas" << endl;
        cout << "3 - Consultar conta" << endl;
        cout << "4 - Depositar" << endl;
        cout << "5 - Sacar" << endl;
        cout << "6 - Transferir" << endl;
        cout << "7 - Extrato" << endl;
        cout << "0 - Sair" << endl;
        cout << "Opcao: ";
        cin >> opcao;

        // Se o usuario digitar letra, limpa o erro e volta ao menu
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida!" << endl;
            opcao = -1;
            continue;
        }

        switch (opcao) {

        // ------------------------------------------------------------
        case 1: { // CADASTRAR CONTA
            if (quantidadeContas >= MAX_CONTAS) {
                cout << "Limite de contas atingido!" << endl;
                break;
            }

            int numero;
            cout << "Numero da conta: ";
            cin >> numero;

            // Verifica se o numero ja existe
            bool existe = false;
            for (int i = 0; i < quantidadeContas; i++) {
                if (numeroConta[i] == numero) {
                    existe = true;
                }
            }
            if (existe) {
                cout << "Ja existe uma conta com esse numero!" << endl;
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpa o ENTER
            cout << "Nome do cliente: ";
            getline(cin, nomeCliente[quantidadeContas]);
            cout << "CPF: ";
            getline(cin, cpf[quantidadeContas]);

            // O ';' e o separador do arquivo, entao nao pode aparecer nos textos
            if (nomeCliente[quantidadeContas].find(';') != string::npos ||
                cpf[quantidadeContas].find(';') != string::npos) {
                cout << "Nome e CPF nao podem conter ponto e virgula!" << endl;
                break;
            }

            cout << "Tipo da conta (1 - Corrente, 2 - Poupanca): ";
            cin >> tipoConta[quantidadeContas];
            if (tipoConta[quantidadeContas] != 1 && tipoConta[quantidadeContas] != 2) {
                cout << "Tipo de conta invalido!" << endl;
                break;
            }

            cout << "Saldo inicial: R$ ";
            cin >> saldo[quantidadeContas];
            if (saldo[quantidadeContas] < 0) {
                cout << "Saldo inicial nao pode ser negativo!" << endl;
                break;
            }

            numeroConta[quantidadeContas] = numero;
            contaAtiva[quantidadeContas] = true;
            quantidadeContas++;

            salvarContas();   // grava no arquivo

            cout << "Conta cadastrada com sucesso!" << endl;
            break;
        }

        // ------------------------------------------------------------
        case 2: { // LISTAR CONTAS
            if (quantidadeContas == 0) {
                cout << "Nenhuma conta cadastrada." << endl;
                break;
            }
            cout << "\n--- Contas cadastradas ---" << endl;
            for (int i = 0; i < quantidadeContas; i++) {
                cout << "Conta: " << numeroConta[i]
                     << " | Cliente: " << nomeCliente[i]
                     << " | CPF: " << cpf[i]
                     << " | Tipo: " << (tipoConta[i] == 1 ? "Corrente" : "Poupanca")
                     << " | Saldo: R$ " << saldo[i]
                     << " | " << (contaAtiva[i] ? "Ativa" : "Inativa") << endl;
            }
            break;
        }

        // ------------------------------------------------------------
        case 3: { // CONSULTAR CONTA PELO NUMERO
            int numero;
            cout << "Numero da conta: ";
            cin >> numero;

            // Busca sequencial: indice fica -1 se nao encontrar
            int indice = -1;
            for (int i = 0; i < quantidadeContas; i++) {
                if (numeroConta[i] == numero) {
                    indice = i;
                }
            }

            if (indice == -1) {
                cout << "Conta nao encontrada!" << endl;
                break;
            }

            cout << "\n--- Dados da conta ---" << endl;
            cout << "Numero: " << numeroConta[indice] << endl;
            cout << "Cliente: " << nomeCliente[indice] << endl;
            cout << "CPF: " << cpf[indice] << endl;
            cout << "Tipo: " << (tipoConta[indice] == 1 ? "Corrente" : "Poupanca") << endl;
            cout << "Saldo: R$ " << saldo[indice] << endl;
            cout << "Situacao: " << (contaAtiva[indice] ? "Ativa" : "Inativa") << endl;
            break;
        }

        // ------------------------------------------------------------
        case 4: { // DEPOSITO
            int numero;
            double valor;
            cout << "Numero da conta: ";
            cin >> numero;

            int indice = -1;
            for (int i = 0; i < quantidadeContas; i++) {
                if (numeroConta[i] == numero) {
                    indice = i;
                }
            }

            if (indice == -1) {
                cout << "Conta nao encontrada!" << endl;
                break;
            }
            if (!contaAtiva[indice]) {
                cout << "Conta inativa!" << endl;
                break;
            }

            cout << "Valor do deposito: R$ ";
            cin >> valor;
            if (valor <= 0) {
                cout << "O valor deve ser positivo!" << endl;
                break;
            }
            // Garante espaco no historico
            if (quantidadeMovimentacoes >= MAX_MOVIMENTACOES) {
                cout << "Historico de movimentacoes cheio!" << endl;
                break;
            }

            saldo[indice] = saldo[indice] + valor;

            contaMovimentacao[quantidadeMovimentacoes] = numeroConta[indice];
            tipoMovimentacao[quantidadeMovimentacoes] = 'D';
            valorMovimentacao[quantidadeMovimentacoes] = valor;
            quantidadeMovimentacoes++;

            salvarContas();           // grava o novo saldo
            salvarMovimentacoes();    // grava a nova movimentacao

            cout << "Deposito realizado! Novo saldo: R$ " << saldo[indice] << endl;
            break;
        }

        // ------------------------------------------------------------
        case 5: { // SAQUE
            int numero;
            double valor;
            cout << "Numero da conta: ";
            cin >> numero;

            int indice = -1;
            for (int i = 0; i < quantidadeContas; i++) {
                if (numeroConta[i] == numero) {
                    indice = i;
                }
            }

            if (indice == -1) {
                cout << "Conta nao encontrada!" << endl;
                break;
            }
            if (!contaAtiva[indice]) {
                cout << "Conta inativa!" << endl;
                break;
            }

            cout << "Valor do saque: R$ ";
            cin >> valor;
            if (valor <= 0) {
                cout << "O valor deve ser positivo!" << endl;
                break;
            }
            if (valor > saldo[indice]) {
                cout << "Saldo insuficiente!" << endl;
                break;
            }
            if (quantidadeMovimentacoes >= MAX_MOVIMENTACOES) {
                cout << "Historico de movimentacoes cheio!" << endl;
                break;
            }

            saldo[indice] = saldo[indice] - valor;

            contaMovimentacao[quantidadeMovimentacoes] = numeroConta[indice];
            tipoMovimentacao[quantidadeMovimentacoes] = 'S';
            valorMovimentacao[quantidadeMovimentacoes] = valor;
            quantidadeMovimentacoes++;

            salvarContas();
            salvarMovimentacoes();

            cout << "Saque realizado! Novo saldo: R$ " << saldo[indice] << endl;
            break;
        }

        // ------------------------------------------------------------
        case 6: { // TRANSFERENCIA
            int numeroOrigem, numeroDestino;
            double valor;

            cout << "Numero da conta de origem: ";
            cin >> numeroOrigem;
            cout << "Numero da conta de destino: ";
            cin >> numeroDestino;

            if (numeroOrigem == numeroDestino) {
                cout << "Origem e destino devem ser contas diferentes!" << endl;
                break;
            }

            // Localiza as duas contas
            int indiceOrigem = -1;
            int indiceDestino = -1;
            for (int i = 0; i < quantidadeContas; i++) {
                if (numeroConta[i] == numeroOrigem) {
                    indiceOrigem = i;
                }
                if (numeroConta[i] == numeroDestino) {
                    indiceDestino = i;
                }
            }

            if (indiceOrigem == -1 || indiceDestino == -1) {
                cout << "Uma das contas nao foi encontrada!" << endl;
                break;
            }
            if (!contaAtiva[indiceOrigem] || !contaAtiva[indiceDestino]) {
                cout << "Ambas as contas devem estar ativas!" << endl;
                break;
            }

            cout << "Valor da transferencia: R$ ";
            cin >> valor;
            if (valor <= 0) {
                cout << "O valor deve ser positivo!" << endl;
                break;
            }
            if (valor > saldo[indiceOrigem]) {
                cout << "Saldo insuficiente na conta de origem!" << endl;
                break;
            }
            // A transferencia gera 2 registros: precisa de 2 posicoes livres
            if (quantidadeMovimentacoes + 2 > MAX_MOVIMENTACOES) {
                cout << "Historico sem espaco para a transferencia!" << endl;
                break;
            }

            // Atualiza os saldos
            saldo[indiceOrigem] = saldo[indiceOrigem] - valor;
            saldo[indiceDestino] = saldo[indiceDestino] + valor;

            // Registro 1: saida na conta de origem
            contaMovimentacao[quantidadeMovimentacoes] = numeroConta[indiceOrigem];
            tipoMovimentacao[quantidadeMovimentacoes] = 'S';
            valorMovimentacao[quantidadeMovimentacoes] = valor;
            quantidadeMovimentacoes++;

            // Registro 2: entrada na conta de destino
            contaMovimentacao[quantidadeMovimentacoes] = numeroConta[indiceDestino];
            tipoMovimentacao[quantidadeMovimentacoes] = 'D';
            valorMovimentacao[quantidadeMovimentacoes] = valor;
            quantidadeMovimentacoes++;

            salvarContas();           // grava os dois saldos
            salvarMovimentacoes();    // grava os dois registros

            cout << "Transferencia realizada com sucesso!" << endl;
            cout << "Saldo origem (" << numeroConta[indiceOrigem] << "): R$ " << saldo[indiceOrigem] << endl;
            cout << "Saldo destino (" << numeroConta[indiceDestino] << "): R$ " << saldo[indiceDestino] << endl;
            break;
        }

        // ------------------------------------------------------------
        case 7: { // EXTRATO
            int numero;
            cout << "Numero da conta: ";
            cin >> numero;

            int indice = -1;
            for (int i = 0; i < quantidadeContas; i++) {
                if (numeroConta[i] == numero) {
                    indice = i;
                }
            }

            if (indice == -1) {
                cout << "Conta nao encontrada!" << endl;
                break;
            }

            cout << "\n--- Extrato da conta " << numero << " (" << nomeCliente[indice] << ") ---" << endl;

            // Percorre o historico mostrando so as movimentacoes desta conta
            bool temMovimentacao = false;
            for (int i = 0; i < quantidadeMovimentacoes; i++) {
                if (contaMovimentacao[i] == numero) {
                    temMovimentacao = true;
                    if (tipoMovimentacao[i] == 'D') {
                        cout << "Deposito: R$ " << valorMovimentacao[i] << endl;
                    }
                    else if (tipoMovimentacao[i] == 'S') {
                        cout << "Saque: R$ " << valorMovimentacao[i] << endl;
                    }
                }
            }
            if (!temMovimentacao) {
                cout << "Nenhuma movimentacao registrada." << endl;
            }
            cout << "Saldo atual: R$ " << saldo[indice] << endl;
            break;
        }

        // ------------------------------------------------------------
        case 0:
            cout << "Encerrando o programa..." << endl;
            break;

        default:
            cout << "Opcao invalida!" << endl;
        }

    } while (opcao != 0);

    return 0;
}
