#define _CRT_SECURE_NO_WARNINGS // Macro de segurança C4996: Preciso dela aqui para usar strcpy, etc.
#include "tp3.h"

using namespace std; // Agora posso usar cout e cin direto!

// ----------------------------------------------------
// Função de Menu (Interface do Usuário)
// ----------------------------------------------------

void exibir_menu() {
    // Esse é o menu que o Joãozinho vai usar!
    cout << "\nSalgadinhos & Cia" << endl;
    cout << "==================" << endl;
    cout << "[P]edir" << endl;
    cout << "[A]dicionar" << endl;
    cout << "[E]xcluir" << endl;
    cout << "[L]istar" << endl;
    cout << "[S]air" << endl;
    cout << "==" << endl;
}

// ----------------------------------------------------
// Função Principal (Função main)
// ----------------------------------------------------

int main() {
    // 1. Primeira coisa: tentar carregar o estoque do arquivo binário.
    Estoque estoque = carregar_estoque();

    char opcao;
    bool sair = false;

    // O loop principal roda até a opção 'S' (Sair) ser escolhida.
    while (!sair) {
        exibir_menu();
        cout << "Opcao: ";

        if (!(cin >> opcao)) {
            break;
        }

        // Deixo a opção minúscula para aceitar 'p' ou 'P', 'a' ou 'A', etc.
        opcao = tolower(opcao);

        switch (opcao) {
        case 'p': // Processar Pedido
            processar_pedido(&estoque);
            break;
        case 'a': // Adicionar Salgadinho
            adicionar_produto(&estoque);
            break;
        case 'e': // Excluir
            excluir_produto(&estoque);
            break;
        case 'l': // Listar
            listar_produtos(estoque);
            break;
        case 's': // Sair!
            // Opa, antes de sair, PRECISO salvar tudo de volta no binário!
            salvar_estoque(estoque);

            // Agora sim, libero a memória do vetor dinâmico.
            if (estoque.vetor != nullptr) {
                delete[] estoque.vetor;
                estoque.vetor = nullptr;
            }
            sair = true;
            cout << "Saindo do sistema..." << endl;
            break;
        default:
            cout << "Opcao invalida. Tente novamente." << endl;
            break;
        }

        // Limpo o buffer para não dar problema nas próximas leituras.
        if (!sair) {
            cin.ignore(10000, '\n');
        }
    }

    return 0;
}