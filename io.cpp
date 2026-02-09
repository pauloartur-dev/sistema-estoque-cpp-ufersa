#define _CRT_SECURE_NO_WARNINGS // Macro de segurança C4996: Preciso dela aqui!
#include "tp3.h"

using namespace std;

// ----------------------------------------------------
// Implementação das Funções de IO (Persistência)
// ----------------------------------------------------

Estoque carregar_estoque() {
    Estoque estoque;
    estoque.vetor = nullptr; // Se o arquivo não existir, o vetor começa nulo.
    estoque.capacidade = 0;
    estoque.tamanho_valido = 0;
    estoque.n_expansoes = 0;

    ifstream arquivo_binario("estoque.bin", ios::binary | ios::in);

    if (arquivo_binario.is_open()) {
        int num_produtos_ativos;
        // Leio primeiro quantos produtos ativos estão salvos.
        arquivo_binario.read(reinterpret_cast<char*>(&num_produtos_ativos), sizeof(int));

        if (num_produtos_ativos > 0) {
            // Aloco o vetor dinâmico exatamente com o tamanho que preciso.
            estoque.vetor = new Produto[num_produtos_ativos];
            estoque.capacidade = num_produtos_ativos;
            estoque.tamanho_valido = num_produtos_ativos;

            // Leio todos os produtos.
            for (int i = 0; i < num_produtos_ativos; ++i) {
                arquivo_binario.read(reinterpret_cast<char*>(&estoque.vetor[i]), sizeof(Produto));
                estoque.vetor[i].ativo = true; // Garanto que está ativo
            }
        }
        arquivo_binario.close();
        cout << "Estoque carregado do arquivo binario. " << estoque.tamanho_valido << " produtos ativos." << endl;
    }
    else {
        // Arquivo não existe! Iniciei com o vetor vazio, como pede o trabalho.
        cout << "Arquivo de estoque nao encontrado. Iniciando com estoque vazio." << endl;
    }
    return estoque;
}

void salvar_estoque(const Estoque& estoque) {
    // Abrir o arquivo no modo binário e 'trunc' para sobrescrever tudo!
    ofstream arquivo_binario("estoque.bin", ios::binary | ios::out | ios::trunc);

    if (arquivo_binario.is_open()) {
        int produtos_ativos = 0;
        // Conto quantos produtos estão realmente ativos (os excluídos logicamente não contam).
        for (int i = 0; i < estoque.capacidade; ++i) {
            if (estoque.vetor[i].ativo) {
                produtos_ativos++;
            }
        }

        // 1. Escrevo o número de produtos ativos (preciso disso para carregar depois).
        arquivo_binario.write(reinterpret_cast<const char*>(&produtos_ativos), sizeof(int));

        // 2. Escrevo APENAS os produtos ativos no arquivo.
        for (int i = 0; i < estoque.capacidade; ++i) {
            if (estoque.vetor[i].ativo) {
                arquivo_binario.write(reinterpret_cast<const char*>(&estoque.vetor[i]), sizeof(Produto));
            }
        }

        arquivo_binario.close();
        cout << "Estoque salvo com sucesso no arquivo binario." << endl;
    }
    else {
        cerr << "ERRO: Nao foi possivel abrir/criar o arquivo binario de estoque." << endl;
    }
}

void expandir_vetor(Estoque* estoque) {
    // A fórmula: capacidade antiga + 2^n.
    int aumento = (int)pow(2.0, estoque->n_expansoes);
    int nova_capacidade = estoque->capacidade + aumento;

    cout << "--- EXPANSÃO DE VETOR ---" << endl;
    cout << "Capacidade Antiga: " << estoque->capacidade << endl;
    cout << "Aumento (2^n): " << aumento << endl;
    cout << "Nova Capacidade: " << nova_capacidade << endl;

    // 1. Crio o novo vetor com a nova capacidade.
    Produto* novo_vetor = new Produto[nova_capacidade];

    // 2. Copio os dados.
    for (int i = 0; i < estoque->capacidade; ++i) {
        novo_vetor[i] = estoque->vetor[i];
    }

    // 3. Inicializo os novos espaços como inativos.
    for (int i = estoque->capacidade; i < nova_capacidade; ++i) {
        novo_vetor[i].ativo = false;
    }

    // 4. Libero a memória do vetor antigo! Essencial para não vazar memória.
    delete[] estoque->vetor;

    // 5. Atualizo os ponteiros e contadores.
    estoque->vetor = novo_vetor;
    estoque->capacidade = nova_capacidade;
    estoque->n_expansoes++;
}