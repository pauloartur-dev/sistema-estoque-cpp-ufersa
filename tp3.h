#pragma once
#ifndef TP3_H
#define TP3_H

// Incluindo apenas o necessário. Não uso 'using namespace std' aqui para não poluir os outros arquivos.
#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <iomanip> 
#include <cctype>

#define MAX_NOME_PRODUTO 50

// ----------------------------------------------------
// Estruturas de Dados
// ----------------------------------------------------

// Minha estrutura para cada salgadinho no estoque.
struct Produto {
    char nome[MAX_NOME_PRODUTO];
    float preco;
    int quantidade;
    bool ativo; // Flag de exclusão lógica (se for false, o espaço é reutilizável).
};

// Minha estrutura para gerenciar o vetor dinâmico.
struct Estoque {
    Produto* vetor;      // O ponteiro para o vetor dinâmico de verdade.
    int capacidade;      // Tamanho total alocado (muda com a expansão).
    int tamanho_valido;  // Quantos itens estão ativos/válidos.
    int n_expansoes;     // Contador para o cálculo da expansão (2^n).
};

// Estrutura temporária só para processar um único pedido (consolidação).
struct ItemPedido {
    char nome[MAX_NOME_PRODUTO];
    int quantidade;
    int indice_estoque;
    float preco_unitario;
    float subtotal;
};

// ----------------------------------------------------
// Protótipos das Funções
// ----------------------------------------------------

// Funções de Gerenciamento de Estoque (I/O e Memória)
Estoque carregar_estoque();
void salvar_estoque(const Estoque& estoque);
void expandir_vetor(Estoque* estoque);

// Funções de Utilidade (Essencial para não diferenciar maiúsculas/minúsculas)
int buscar_produto(const Estoque& estoque, const char* nome_busca);

// Funções do Menu (CRUD)
void exibir_menu();
void adicionar_produto(Estoque* estoque);
void excluir_produto(Estoque* estoque);
void listar_produtos(const Estoque& estoque);
void processar_pedido(Estoque* estoque);

#endif // TP3_H