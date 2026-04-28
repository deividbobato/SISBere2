/*  melhorias em relacao ao PM1:
- uso de matrizes para armazenar preco e estoque dos produtos
- uso de vetores para acumular quantidades vendidas por sessao
- funcoes com passagem de parametros e retorno de valores
- controle de estoque (com bloqueio quando zerado)
- abertura e fechamento de caixa
- nova regra de desconto (com percentual variavel acima de R$200)
- confirmacao de pagamento no cartao (1=OK, 0=recusado)
- funcao main() apenas coordenando o fluxo */

//   declaração de cabecalho, includes e constantes

#include <stdio.h>
#include <string.h>      //disponibiliza funcoes de string, ja que o codigo usa matrizes do tipo char

// constantes que definem o tamanho das matrizes antes da compilacao do programa!

#define N_LIMPEZA   7    // 7 produtos de limpeza (codigos 11 a 17)
#define N_ALIMENTOS 7    // 7 produtos de alimentos (codigos 21 a 27)
#define N_PADARIA   7    // 7 produtos de padaria (codigos 31 a 37)
#define COL_PRECO   0    // coluna 0 da matriz = preco
#define COL_ESTOQUE 1    // coluna 1 da matriz = estoque

/*        variaveis globais - estado do caixa
  variaveis globais que sao acessadas e alteradas por varias funcoes durante o codigo
  usar variaveis globais aqui evita ter que ficar passando as mesmas informacoes entre todas as funcoes. - guardam o acumulado do dia inteiro */

float valor_abertura    = 0;   // dinheiro inicial para troco ============= 
int   caixa_aberto      = 0;   // 0 = fechado, 1 = aberto ========== funciona como um flag, serve pra marcar um estado, sim ou nao
float faturamento_total = 0;   // soma de todas as vendas do dia ============= 
float fat_limpeza       = 0;   // faturamento total de  limpeza ============= 
float fat_alimentos     = 0;   // faturamento total de alimentos ============ 
float fat_padaria       = 0;   // faturamento total de  padaria ============ 
int   qtd_vendas        = 0;   // numero de vendas finalizadas =========== 
                                //a funcao fechamentoCaixa le todas essas pra montar o relatorio!!!

// prototipos das funcoes!!!

//declaramos aqui em cima para que a main() possa chama-las antes de elas serem definidas logo abaixo.           

void   exibirMenuPrincipal();
void   atualizarEstoquePadaria(float padaria[N_PADARIA][2], char nomes[N_PADARIA][30]); //void, com parametro. recebe a matriz da padaria e a matriz de nomes. nao retorna nada — so altera o estoque (que vai valer na main porque matrizes sao compartilhadas)
float  moduloVenda(float produtos[][2], char nomes[][30], int n_itens,
                   int codigo_base, const char *categoria, int qtd_vendida[]);   //com parametro e retorno float, recebe a matriz de produtos, de nomes, quantos itens, codigobase, uma string descritiva e o vetor de quantidades - float pro subtotal da sessao

float  calcularDesconto(float total); //com parametro e retorno float, recebe o total da compra e retorna valor do desconto
int    processarPagamento(float total_limpeza, float total_alimentos, float total_padaria); // com parametro e retorno int, recebe os 3 totais por categoria - retorna int, 1 se pagou com sucesso, funciona como sim/nao
void   aberturaCaixa(float padaria[N_PADARIA][2], char nomes_padaria[N_PADARIA][30]);//com parametro sem retorno(void), recebe as matrizes da padaria pq vai passar adiante pro atualizarEstoquePadaria - só altera o estado do caixa(globais) e o estoque(matriz)
void   fechamentoCaixa();// sem parametro, nao recebe nem retorna nada, lê tudo das globais e imprime o relatorio final

/* funcao main()

 a main esta enxuta: ela apenas inicializa os dados,
 mostra o menu e chama as funcoes corretas.
 toda a logica pesada fica nas funcoes abaixo.    */

int main() {

    //  matriz de produtos de LIMPEZA: {preco, estoque}
    // linhas = produtos (indice 0 = codigo 11, indice 1 = codigo 12...)

    float limpeza[N_LIMPEZA][2] = {
        {1.99f,  50},   // 11 - Detergente
        {8.99f,  30},   // 12 - Sabao em Po
        {1.50f,   0},   // 13 - Esponja (SEM ESTOQUE)
        {15.00f, 20},   // 14 - Amaciante
        {4.99f, 100},   // 15 - Bucha de Pia
        {7.99f,  15},   // 16 - Desinfetante
        {1.00f,  60}    // 17 - Sabao em Barra
    };
     /*  aqui, temos matrizes que estao "sincronizadas", uma guarda os numeros (preco e estoque) e outra guarda os textos (nomes) - se sincronizam pelos indices - linha 0 de uma = linha 0 da outra */                                                 
    
     char nomes_limpeza[N_LIMPEZA][30] = {
        "Detergente", "Sabao em Po (1kg)", "Esponja", "Amaciante (1Lt)",
        "Bucha de Pia (kit c/3)", "Desinfetante (1Lt)", "Sabao em Barra (Un)"
    };

    // matriz de produtos de ALIMENTOS: {preco, estoque}
    float alimentos[N_ALIMENTOS][2] = {
        {19.99f, 10},   // 21 - Cafe
        {5.90f,  15},   // 22 - Leite
        {4.50f,  10},   // 23 - Arroz
        {8.00f,   5},   // 24 - Feijao Preto
        {5.00f,  20},   // 25 - Acucar
        {2.00f,   6},   // 26 - Sal
        {5.00f,  15}    // 27 - Farinha de Trigo
    };
    /*  aqui, temos matrizes que estao "sincronizadas", uma guarda os numeros (preco e estoque) e outra guarda os textos (nomes) - se sincronizam pelos indices - linha 0 de uma = linha 0 da outra */
    char nomes_alimentos[N_ALIMENTOS][30] = {
        "Cafe (500g)", "Leite (cx)", "Arroz (1kg)", "Feijao Preto (1kg)",
        "Acucar (1kg)", "Sal (1kg)", "Farinha de Trigo (1kg)"
    };

    // matriz de produtos de PADARIA: {preco, estoque}
    // estoque comeca zerado e eh preenchido na abertura de caixa!!!
    float padaria[N_PADARIA][2] = {
        {9.50f,  0},   // 31 - Pao de Forma
        {12.50f, 0},   // 32 - Pao Integral
        {1.90f,  0},   // 33 - Pao Frances
        {8.50f,  0},   // 34 - Sonho
        {12.50f, 0},   // 35 - Biscoito
        {2.50f,  0},   // 36 - Pao Doce
        {17.50f, 0}    // 37 - Salgado
    };
    /*  aqui, temos matrizes que estao "sincronizadas", uma guarda os numeros (preco e estoque) e outra guarda os textos (nomes) - se sincronizam pelos indices - linha 0 de uma = linha 0 da outra */
    char nomes_padaria[N_PADARIA][30] = {
        "Pao de Forma (pct)", "Pao Integral (pct)", "Pao Frances (Un)",
        "Sonho (Un)", "Biscoito (kg)", "Pao Doce (Un)", "Salgado (Un)"
    };

    //  vetores que acumulam a quantidade vendida por item na sessao atual
    //   eles zeram depois de cada pagamento!
    int qtd_limpeza[N_LIMPEZA]     = {0};
    int qtd_alimentos[N_ALIMENTOS] = {0};  /*cada posicao do vetor acumula quantas unidades daquele produto o cliente pegou na venda atual, o indice aqui eh o mesmo das matrizes limpeza[][] e nomes_limpeza[][]. as tres estruturas (preço+estoque, nome, quantidade vendida) estão sincronizadas pelo indice */
    int qtd_padaria[N_PADARIA]  = {0};

    // totais acumulados da compra atual (antes de pagar) - sao variaveis locais, guardam a compra do cliente atual
    float total_limpeza   = 0;
    float total_alimentos = 0;   //como sao atualizados? a main chama moduloVenda(...), que retorna o subtotal vendido, e a main acumula = total_limpeza += moduloVenda(limpeza, nomes_limpeza, ...)
    float total_padaria   = 0;

    int opcao;      //apenas guarda o numero q o usuario digitou no menu

    // loop principal do sistema!
    do {
        exibirMenuPrincipal();
        scanf("%d", &opcao);      //le o dado digitado no teclado e guarda em opcao

        // trava de segurança!!!  impede operar qualquer modulo de venda e pagamento antes de abrir o caixa!!
        if ((opcao >= 1 && opcao <= 4) && caixa_aberto == 0) {
            printf("\n[!] O caixa ainda nao foi aberto! Escolha a opcao 5 primeiro.\n");
            continue;  //se a condicao acima for true, o continue pula o resto do codigo e volta pro menu
        }

        switch (opcao) {     //estrutura switch, seletor - olha o valor de opcao e pula pro case correspondente
            case 1:       // material de lmpeza
                total_limpeza += moduloVenda(limpeza, nomes_limpeza, N_LIMPEZA,
                                             11, "LIMPEZA", qtd_limpeza);
                break;

            case 2:     // venda de alimentos
                total_alimentos += moduloVenda(alimentos, nomes_alimentos, N_ALIMENTOS,
                                               21, "ALIMENTOS", qtd_alimentos);
                break;

            case 3:     // modulo de padaria
                total_padaria += moduloVenda(padaria, nomes_padaria, N_PADARIA,
                                             31, "PADARIA", qtd_padaria);
                break;

            case 4:     // pagamento!
                if (total_limpeza + total_alimentos + total_padaria <= 0) {  //verificacao se tem algo pra pagar
                    printf("\n[!] Nenhum item foi adicionado a venda ainda.\n");
                    break;
                }
                // chama pagamento: se retornar 1, a venda foi finalizada com sucesso - se pagamento deu certo, executa as chaves
                if (processarPagamento(total_limpeza, total_alimentos, total_padaria)) {  //passa os 3 totais como parametro
                    // acumula no relatorio geral do dia - variaveis globais
                    faturamento_total += total_limpeza + total_alimentos + total_padaria;
                    fat_limpeza       += total_limpeza;
                    fat_alimentos     += total_alimentos;
                    fat_padaria       += total_padaria;
                    qtd_vendas++;

                    // se pagamento deu certo, acumula nas globais e zera os totais e vetores de quantidade para a proxima venda
                    total_limpeza = total_alimentos = total_padaria = 0;
                    for (int i = 0; i < N_LIMPEZA;   i++) qtd_limpeza[i]   = 0;
                    for (int i = 0; i < N_ALIMENTOS; i++) qtd_alimentos[i] = 0;
                    for (int i = 0; i < N_PADARIA;   i++) qtd_padaria[i]   = 0;
                }
                break;

            case 5:   // abertura de caixa
                aberturaCaixa(padaria, nomes_padaria); //chama a funcao de abertura, e passa as matrizes de padaria
                break;

            case 6:    // fechamento de Caixa
                if (caixa_aberto == 0) {
                    printf("\n[!] O caixa ainda nao foi aberto hoje.\n"); //verifica se caixa ta aberto
                    break;
                }
                fechamentoCaixa();  //se caixa ta aberto, chama a funcao que imprime o relatorio, dps marca a global abaixo
                caixa_aberto = 0;   // fecha o caixa apos o relatorio - dona bere pode abrir o caixa denovo sem reiniciar o sistema!
                break;

            case 7:   // Sair
                printf("\nEncerrando o SISBere2...\n");  //mensagem de encerramento!
                break;

            default:    //se digitar opcao invalida, cai no default
                printf("\n Opcao invalida! Digite um numero de 1 a 7.\n");
        }
    } while (opcao != 7);    //continua repetindo enqnt a opcao for diferente de 7, quando o usuario digita 7, a condicao vira falsa e encerra o loop

    return 0;
}

/* funcao exibirMenuPrincipal

apenas exibe o menu na tela, nao recebe nem retorna nada
exemplo de funcao VOID sem parametro.                     */

void exibirMenuPrincipal() {
    printf("\n== MENU PRINCIPAL - SISBere2 ==\n");
    printf("1. Material de Limpeza\n");
    printf("2. Venda de Alimentos\n");
    printf("3. Padaria\n");
    printf("4. Pagamento\n");
    printf("5. Abertura de Caixa\n");
    printf("6. Fechamento de Caixa\n");
    printf("7. Sair\n");
    printf("Escolha uma opcao: ");
}

/*            funcao: atualizarEstoquePadaria
  a padaria tem estoque diario, entao toda vez que o caixa abre, o sistema pergunta quantas unidades de cada item foram produzidas hoje.

   parametros:
padaria - matriz de produtos da padaria
nomes - nomes dos produtos, para exibir ao usuario
 
observacao: em C, matrizes passadas como parametro sao automaticamente "compartilhadas" com a funcao, entao
quando alteramos padaria[i][...] aqui dentro, a alteracao vale tambem na main
 
   exemplo de funcao VOID com parametro.  */
void atualizarEstoquePadaria(float padaria[N_PADARIA][2], char nomes[N_PADARIA][30]) {
    printf("\n Atualizacao do Estoque Diario da Padaria\n");
    printf("Informe a quantidade produzida hoje de cada item:\n");     //cabecalho

    int qtd;    //guarda cada numero digitado
    for (int i = 0; i < N_PADARIA; i++) {          //loop q percorre os 7 produtos
        printf("  %d - %-25s: ", 31 + i, nomes[i]);//imprime o codigo do produto (31 + i reconstrói 31, 32, 33...) e o nome alinhado em 25 caracteres
        scanf("%d", &qtd);
        if (qtd < 0) qtd = 0;   // protege contra valor negativo no estoque - assume 0 se digitar errado
        padaria[i][COL_ESTOQUE] = (float) qtd;  //grava na matriz na column de estoque! e converte qtd para float, pq a matriz eh float
    }
    printf("Estoque da padaria atualizado com sucesso!\n");
}

/*            funcao: moduloVenda (genérica)

  uma unica funcao serve para os 3 modulos de venda (limpeza, alimentos e padaria), porque a logica eh a mesma: listar
  produtos, pedir codigo, verificar estoque, calcular subtotal
 
  parametros:

produtos - matriz [preco, estoque]
nomes - nomes dos produtos
n_itens - quantos produtos tem na categoria
codigo_base - primeiro codigo (11, 21 ou 31)
categoria - string para exibir no cabecalho
qtd_vendida - vetor que acumula a quantidade vendida
 
  retorno: valor total (float) vendido nesta sessao do modulo
 
  exemplo de funcao com parametro e com retorno  */
float moduloVenda(float produtos[][2], char nomes[][30], int n_itens,
                  int codigo_base, const char *categoria, int qtd_vendida[]) {
    int   codigo, quantidade, indice;
    int   codigo_sair = codigo_base + n_itens; // ex: limpeza=18, alim=28, pad=38
    float subtotal_sessao = 0;

    while (1) {
        // lista todos os produtos com preco e estoque atual
        printf("\n--- MODULO: %s ---\n", categoria);
        for (int i = 0; i < n_itens; i++) {
            if (produtos[i][COL_ESTOQUE] <= 0) {
                printf("  %d - %-25s R$ %6.2f  [S/Estoque]\n",
                       codigo_base + i, nomes[i], produtos[i][COL_PRECO]);
            } else {
                printf("  %d - %-25s R$ %6.2f  (estoque: %.0f)\n",
                       codigo_base + i, nomes[i],
                       produtos[i][COL_PRECO], produtos[i][COL_ESTOQUE]);
            }
        }
        printf("  %d - Voltar ao Menu Principal\n", codigo_sair);

        printf("\nDigite o codigo do produto: ");
        scanf("%d", &codigo);

        // condicao de saida: usuario digitou o codigo "voltar"
        if (codigo == codigo_sair) break;

        // converte o codigo para o indice na matriz (ex: 23 - 21 = 2)
        indice = codigo - codigo_base;

        // valida se o codigo digitado existe
        if (indice < 0 || indice >= n_itens) {
            printf("[!] Codigo invalido! Tente novamente.\n");
            continue;
        }

        // verifica se o produto tem estoque
        if (produtos[indice][COL_ESTOQUE] <= 0) {
            printf("[!] Produto '%s' esta sem estoque!\n", nomes[indice]);
            continue;
        }

        printf("Digite a quantidade: ");
        scanf("%d", &quantidade);

        if (quantidade <= 0) {
            printf("[!] Quantidade invalida.\n");
            continue;
        }

        // bloqueia venda se pedir mais do que tem no estoque
        if (quantidade > produtos[indice][COL_ESTOQUE]) {
            printf("[!] Estoque insuficiente! Disponivel: %.0f\n",
                   produtos[indice][COL_ESTOQUE]);
            continue;
        }

        // tudo ok: calcula subtotal, desconta estoque, acumula vetor
        float valor_item = quantidade * produtos[indice][COL_PRECO];
        subtotal_sessao += valor_item;
        produtos[indice][COL_ESTOQUE] -= quantidade;
        qtd_vendida[indice]           += quantidade;

        printf("+ %dx %s = R$ %.2f  |  Subtotal da sessao: R$ %.2f\n",
               quantidade, nomes[indice], valor_item, subtotal_sessao);
    }

    printf("\nTotal adicionado em %s nesta sessao: R$ %.2f\n", categoria, subtotal_sessao);
    return subtotal_sessao;
}

/*             funcao calcularDesconto
 calcula o valor do desconto a ser aplicado em pagamentos em dinheiro:
   - Ate R$ 50,00 - 5%
   - Entre R$ 50 e R$ 200 - 10%
   - R$ 200,00 ou mais - percentual informado pela dona Bere

 parametro: total da compra (float)
 retorno: valor (em R$) do desconto

 exemplo de funcao com parametro e com retorno */
 
float calcularDesconto(float total) {
    float percentual;

    if (total <= 50.0f) {
        return total * 0.05f;
    } else if (total < 200.0f) {
        return total * 0.10f;
    } else {
        printf("Compra acima de R$ 200,00. Informe o %% de desconto: ");
        scanf("%f", &percentual);
        if (percentual < 0) percentual = 0;
        return total * (percentual / 100.0f);
    }
}

/*     funcao processarPagamento
 mostra o resumo da compra e permite escolher forma de pagamento, se o cartao for recusado, volta a perguntar.

parametros: totais por categoria (float)
 retorno: 1 se o pagamento foi concluido com sucesso

 exemplo de funcao com parametro e com retorno (int). */

int processarPagamento(float total_limpeza, float total_alimentos, float total_padaria) {
    float total_geral = total_limpeza + total_alimentos + total_padaria;

    printf("\n========= RESUMO DA COMPRA =========\n");                
    printf("  Limpeza  : R$ %8.2f\n", total_limpeza);
    printf("  Alimentos: R$ %8.2f\n", total_alimentos);
    printf("  Padaria  : R$ %8.2f\n", total_padaria);       // %8.2f pra alinhar o relatório final bonitinho.
    printf("  ---------------------------------\n");
    printf("  TOTAL    : R$ %8.2f\n", total_geral);
    printf("====================================\n");

    int forma;
    // loop que permite escolher outra vez a forma de pagamento em caso de recusa
    while (1) {
        printf("\nForma de pagamento:\n");
        printf("  1 - Dinheiro (com desconto)\n");
        printf("  2 - Cartao\n");
        printf("Escolha: ");
        scanf("%d", &forma);

        if (forma == 1) {
            float desconto    = calcularDesconto(total_geral);
            float total_final = total_geral - desconto;
            float valor_pago, troco;

            printf("\nDesconto aplicado: R$ %.2f\n", desconto);
            printf("Total a pagar    : R$ %.2f\n", total_final);
            printf("Valor recebido   : R$ ");
            scanf("%f", &valor_pago);

            if (valor_pago < total_final) {
                printf("[!] Valor insuficiente! Escolha a forma de pagamento novamente.\n");
                continue;
            }
            troco = valor_pago - total_final;
            printf("Troco a devolver: R$ %.2f\n", troco);
            printf(">>> Compra finalizada com sucesso!\n");
            return 1;

        } else if (forma == 2) {
            int status;
            printf("Passe o cartao na maquininha.\n");
            printf("Informe: 1 = Pagamento OK  |  0 = Recusado: ");
            scanf("%d", &status);

            if (status == 1) {
                printf(">>> Pagamento no cartao aprovado! Compra finalizada!\n");
                return 1;
            } else {
                printf("[!] Cartao recusado. Escolha a forma de pagamento novamente.\n");
                continue;
            }

        } else {
            printf("[!] Opcao invalida. Tente novamente.\n");
        }
    }
}

/*         funcao aberturaCaixa
abre o caixa: pede o valor inicial (fundo de troco) e depois pede a atualizacao do estoque diario da padaria

 usa as variaveis globais valor_abertura e caixa_aberto para registrar o estado do caixa

exemplo de funcao VOID com parametro  */
void aberturaCaixa(float padaria[N_PADARIA][2], char nomes_padaria[N_PADARIA][30]) {
    if (caixa_aberto == 1) {   // variavel flag = passa a valer 1 e o caixa esta aberto !!! quando bere fecha o caixa, passa a valer 0 em fechamentoCX
        printf("\n[!] O caixa ja esta aberto com R$ %.2f.\n", valor_abertura); 
        return;     
    }  //verifica caixa_aberto == 1, é falso, entao segue abaixo

    printf("\n--- ABERTURA DE CAIXA ---\n");
    printf("Informe o valor inicial em caixa (fundo de troco): R$ ");
    scanf("%f", &valor_abertura);

    if (valor_abertura < 0) valor_abertura = 0;

    caixa_aberto = 1;
    printf("Caixa aberto com R$ %.2f\n", valor_abertura);

    // lembrete obrigatorio: atualizar o estoque diario da padaria!!
    printf("\n LEMBRETE: a padaria tem estoque diario!\n");
    atualizarEstoquePadaria(padaria, nomes_padaria);
}

/*      funcao fechamentoCaixa

gera o relatorio final do dia com abertura, faturamento total e faturamento por categoria
Le as variaveis globais para montar o relatorio!
 
 exemplo de funcao VOID sem parametro.  */
void fechamentoCaixa() {
    printf("\n========= FECHAMENTO DE CAIXA =========\n");
    printf("  Valor de abertura    : R$ %8.2f\n", valor_abertura);
    printf("  Qtd. de vendas       : %d\n",        qtd_vendas);
    printf("  ---------------------------------\n");
    printf("  Faturamento Limpeza  : R$ %8.2f\n", fat_limpeza);
    printf("  Faturamento Alimentos: R$ %8.2f\n", fat_alimentos);            // %8.2f pra alinhar o relatório final bonitinho
    printf("  Faturamento Padaria  : R$ %8.2f\n", fat_padaria);              
    printf("  ---------------------------------\n");
    printf("  FATURAMENTO TOTAL    : R$ %8.2f\n", faturamento_total);
    printf("  Dinheiro em caixa    : R$ %8.2f\n", valor_abertura + faturamento_total);
    printf("=======================================\n");
    printf("Caixa fechado com sucesso!\n");
}