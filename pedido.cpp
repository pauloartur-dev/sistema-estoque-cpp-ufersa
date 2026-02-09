#define _CRT_SECURE_NO_WARNINGS // Preciso dessa macro para o Visual Studio não reclamar do strcpy/strcat!
#include "tp3.h"
// Não posso incluir <string> para não violar o requisito do trabalho, então usei <cstring> e sprintf/strcat.

using namespace std;

void processar_pedido(Estoque* estoque) {
    char nome_arquivo[100];
    cout << "Pedir" << endl;
    cout << "Arquivo: ";
    cin.ignore();
    cin.getline(nome_arquivo, 100);

    ifstream arquivo_pedido(nome_arquivo);
    if (!arquivo_pedido.is_open()) {
        cout << "Erro ao abrir arquivo de pedido: " << nome_arquivo << endl;
        return;
    }

    // --- 1. Leitura do Pedido e Consolidação ---
    char nome_lanchonete[100];
    arquivo_pedido.getline(nome_lanchonete, 100);

    ItemPedido itens_pedido[100]; // Uso um array fixo temporário para armazenar o pedido consolidado.
    int count_itens = 0;
    char nome_produto_lido[MAX_NOME_PRODUTO];
    int quantidade_pedida;

    // Processo o arquivo de pedido, consolidando itens e quantidades (ex: "empada" + "Empadas").
    while (arquivo_pedido >> nome_produto_lido >> quantidade_pedida) {
        int indice_estoque = buscar_produto(*estoque, nome_produto_lido);

        if (indice_estoque != -1) {
            bool consolidado = false;
            // Se o item já foi pedido, somo a quantidade.
            for (int i = 0; i < count_itens; ++i) {
                if (itens_pedido[i].indice_estoque == indice_estoque) {
                    itens_pedido[i].quantidade += quantidade_pedida;
                    consolidado = true;
                    break;
                }
            }
            // Se for novo, adiciono na minha lista temporária.
            if (!consolidado) {
                ItemPedido novo_item;
                strcpy(novo_item.nome, estoque->vetor[indice_estoque].nome);
                novo_item.quantidade = quantidade_pedida;
                novo_item.indice_estoque = indice_estoque;
                novo_item.preco_unitario = estoque->vetor[indice_estoque].preco;
                itens_pedido[count_itens++] = novo_item;
            }
        }
    }
    arquivo_pedido.close();

    if (count_itens == 0) {
        cout << "Pedido vazio ou com produtos nao encontrados no estoque." << endl;
        return;
    }

    // --- 2. Validação de Estoque (A etapa crítica!) ---
    bool falha_estoque = false;
    char mensagem_falha[1024] = ""; // Uso um vetor de char grande para construir a mensagem de erro.
    char buffer_linha[256];        // Buffer temporário para formatar cada linha de erro.

    // Checo se há estoque suficiente para TODOS os itens ANTES de subtrair qualquer coisa.
    for (int i = 0; i < count_itens; ++i) {
        int estoque_atual = estoque->vetor[itens_pedido[i].indice_estoque].quantidade;
        if (itens_pedido[i].quantidade > estoque_atual) {
            falha_estoque = true;

            // Uso sprintf e strcat para montar a mensagem de erro sem usar a biblioteca <string>.
            sprintf(buffer_linha, "%s: Solicitado = %d und. / Em estoque = %d und.\n",
                itens_pedido[i].nome, itens_pedido[i].quantidade, estoque_atual);

            strcat(mensagem_falha, buffer_linha);
        }
    }

    // --- 3. Ação em Caso de Falha ---
    if (falha_estoque) {
        cout << "Pedido falhou!" << endl;
        cout << mensagem_falha;
        // Se falhou, o recibo NÃO é gerado e o estoque NÃO é alterado, conforme o requisito.
        return;
    }

    // --- 4. Processamento da Compra (Atualização de Estoque e Cálculo) ---
    float valor_total_compra = 0.0f;

    for (int i = 0; i < count_itens; ++i) {
        // Se cheguei aqui, é sucesso! Agora sim, atualizo o estoque.
        estoque->vetor[itens_pedido[i].indice_estoque].quantidade -= itens_pedido[i].quantidade;

        // Calculo o subtotal e o total.
        itens_pedido[i].subtotal = (float)itens_pedido[i].quantidade * itens_pedido[i].preco_unitario;
        valor_total_compra += itens_pedido[i].subtotal;
    }

    float desconto = 0.0f;
    // Checo a regra: 10% de desconto se for R$100.00 ou mais.
    if (valor_total_compra >= 100.00f) {
        desconto = valor_total_compra * 0.10f;
    }
    float valor_a_pagar = valor_total_compra - desconto;

    // --- 5. Geração do Recibo (.nfc) ---
    // Crio o nome do arquivo de recibo (substituo .txt por .nfc).
    char nome_recibo[100];
    strcpy(nome_recibo, nome_arquivo);
    char* ponto = strrchr(nome_recibo, '.');
    if (ponto) {
        strcpy(ponto, ".nfc");
    }
    else {
        strcat(nome_recibo, ".nfc");
    }

    ofstream arquivo_recibo(nome_recibo);
    if (!arquivo_recibo.is_open()) {
        cerr << "Erro ao criar arquivo de recibo: " << nome_recibo << endl;
        return;
    }

    // Escrevo o conteúdo do recibo no formato de tabela solicitado.
    arquivo_recibo << nome_lanchonete << endl;
    arquivo_recibo << "=====================================" << endl;
    arquivo_recibo << fixed << setprecision(2);

    for (int i = 0; i < count_itens; ++i) {
        const ItemPedido& item = itens_pedido[i];
        arquivo_recibo << item.nome << ","
            << item.quantidade << ","
            << item.preco_unitario << "/und.," << ","
            << "= R$" << item.subtotal << endl;
    }

    arquivo_recibo << "-------------------------------------" << endl;
    // Totais e Desconto
    arquivo_recibo << "Compra,,=,R$" << valor_total_compra << endl;
    arquivo_recibo << "Desconto,,=,R$" << desconto << endl;
    arquivo_recibo << "Total,,=,R$" << valor_a_pagar << endl;
    arquivo_recibo.close();

    cout << "Pedido processado com sucesso. Recibo gerado em: " << nome_recibo << endl;
}