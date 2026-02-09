#define _CRT_SECURE_NO_WARNINGS // Macro de segurança C4996: Preciso dela aqui!
#include "tp3.h"

using namespace std;

// ----------------------------------------------------
// Implementação da Função de Utilidade (Buscar)
// ----------------------------------------------------

/**
 * @brief Busca um produto no estoque de forma case-insensitive, comparando nomes.
 * @return O índice do produto no vetor, ou -1 se não encontrado.
 */
int buscar_produto(const Estoque& estoque, const char* nome_busca) {
    // Prepara o nome de busca para comparação case-insensitive (minúsculas).
    char temp_busca[MAX_NOME_PRODUTO];
    strncpy(temp_busca, nome_busca, MAX_NOME_PRODUTO - 1);
    temp_busca[MAX_NOME_PRODUTO - 1] = '\0';
    for (int i = 0; temp_busca[i]; i++) {
        temp_busca[i] = tolower(temp_busca[i]);
    }

    for (int i = 0; i < estoque.capacidade; ++i) {
        if (estoque.vetor[i].ativo) {
            // Prepara o nome do estoque para comparação case-insensitive.
            char temp_estoque[MAX_NOME_PRODUTO];
            strncpy(temp_estoque, estoque.vetor[i].nome, MAX_NOME_PRODUTO - 1);
            temp_estoque[MAX_NOME_PRODUTO - 1] = '\0';
            for (int j = 0; temp_estoque[j]; j++) {
                temp_estoque[j] = tolower(temp_estoque[j]);
            }

            // Realiza a comparação.
            if (strcmp(temp_busca, temp_estoque) == 0) {
                return i;
            }
        }
    }
    return -1;
}

// ----------------------------------------------------
// Implementação das Funções do Menu
// ----------------------------------------------------

void adicionar_produto(Estoque* estoque) {
    char nome_produto[MAX_NOME_PRODUTO];
    float preco;
    int quantidade;

    cout << "Adicionar" << endl;
    cout << "Produto: ";
    cin.ignore();
    cin.getline(nome_produto, MAX_NOME_PRODUTO);

    cout << "Preco: ";
    if (!(cin >> preco)) {
        cerr << "Entrada invalida para preco." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "Quantidade: ";
    if (!(cin >> quantidade)) {
        cerr << "Entrada invalida para quantidade." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    int indice = buscar_produto(*estoque, nome_produto);

    if (indice != -1) {
        // Produto existe: Atualizo o preço e adiciono a quantidade.
        estoque->vetor[indice].preco = preco;
        estoque->vetor[indice].quantidade += quantidade;
        cout << "Produto \"" << estoque->vetor[indice].nome << "\" atualizado no estoque." << endl;
    }
    else {
        // Produto novo: Busca espaço livre ou expande.
        int indice_livre = -1;

        // 1. Procura por espaço inativo (reaproveitamento de exclusões lógicas).
        for (int i = 0; i < estoque->capacidade; ++i) {
            if (!estoque->vetor[i].ativo) {
                indice_livre = i;
                break;
            }
        }

        // 2. Verifica se a expansão é necessária.
        if (indice_livre == -1 && estoque->tamanho_valido == estoque->capacidade) {
            expandir_vetor(estoque);
            indice_livre = estoque->tamanho_valido;
        }

        // Se ainda for -1, usa o próximo índice do tamanho válido (adiciona no fim).
        if (indice_livre == -1) {
            indice_livre = estoque->tamanho_valido;
        }

        // 3. Insere o novo produto no índice encontrado.
        if (indice_livre < estoque->capacidade) {
            Produto novo_produto;
            strcpy(novo_produto.nome, nome_produto);
            novo_produto.preco = preco;
            novo_produto.quantidade = quantidade;
            novo_produto.ativo = true;

            // Atualiza o tamanho válido apenas se o novo produto for adicionado no final.
            if (indice_livre == estoque->tamanho_valido) {
                estoque->tamanho_valido++;
            }

            estoque->vetor[indice_livre] = novo_produto;

            cout << "Produto \"" << nome_produto << "\" adicionado ao estoque." << endl;
        }
        else {
            cerr << "ERRO FATAL: Falha na logica de alocacao." << endl;
        }
    }
}

void excluir_produto(Estoque* estoque) {
    if (estoque->tamanho_valido == 0) {
        cout << "Estoque vazio. Nada para excluir." << endl;
        return;
    }

    cout << "Excluir" << endl;
    int contador = 0;

    // Alocação dinâmica para mapear o número da lista (1, 2, 3...) para o índice real. 
    // Isso resolve o erro de VLA (E0028).
    int* indices_validos = new int[estoque->capacidade];

    // 1. Lista os produtos ativos.
    for (int i = 0; i < estoque->capacidade; ++i) {
        if (estoque->vetor[i].ativo) {
            contador++;
            cout << contador << ") " << estoque->vetor[i].nome << endl;
            indices_validos[contador - 1] = i;
        }
    }

    if (contador == 0) {
        cout << "Nenhum produto ativo encontrado." << endl;
        delete[] indices_validos;
        return;
    }

    int numero_escolhido;
    cout << "Numero do produto: ";
    if (!(cin >> numero_escolhido)) {
        cerr << "Entrada invalida." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        delete[] indices_validos;
        return;
    }

    if (numero_escolhido < 1 || numero_escolhido > contador) {
        cout << "Numero invalido." << endl;
        delete[] indices_validos;
        return;
    }

    int indice_real = indices_validos[numero_escolhido - 1];
    char confirmacao;

    cout << "Deseja excluir \"" << estoque->vetor[indice_real].nome << "\" (S/N)? ";
    cin >> confirmacao;

    if (confirmacao == 's' || confirmacao == 'S') {
        // Exclusão lógica: apenas marca o registro como inativo.
        estoque->vetor[indice_real].ativo = false;
        estoque->tamanho_valido--;
        cout << "\"" << estoque->vetor[indice_real].nome << "\" excluido com sucesso." << endl;
    }
    else {
        cout << "Exclusao cancelada." << endl;
    }

    // Libera a memória alocada.
    delete[] indices_validos;
}

void listar_produtos(const Estoque& estoque) {
    cout << "Listagem" << endl;
    if (estoque.tamanho_valido == 0) {
        cout << "Estoque vazio." << endl;
        return;
    }

    // Configura a saída para duas casas decimais (formato R$X.XX).
    cout << fixed << setprecision(2);

    for (int i = 0; i < estoque.capacidade; ++i) {
        if (estoque.vetor[i].ativo) {
            const Produto& p = estoque.vetor[i];
            cout << p.nome << endl;
            cout << "R$" << p.preco << endl;
            cout << p.quantidade << " und." << endl;
        }
    }
}