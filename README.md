# SISBere2 — Sistema de Gerenciamento de Mercearia

Sistema de PDV em Linguagem C desenvolvido como Projeto Mensal 2 da disciplina de Algoritmos e Programação do curso de Engenharia de Software da UniAmérica Centro Universitário.

Continuação e refatoração do PM1 ([Bere.c](https://github.com/deividbobato/Bere.c)), agora com controle de estoque, abertura/fechamento de caixa, sistema de descontos progressivos e organização modular do código com matrizes bidimensionais e funções parametrizadas.

## Sobre o Projeto

A Dona Berê é proprietária de uma mercearia no Bairro XPTO de Foz do Iguaçu/PR, com uma pequena padaria anexa. O controle manual gerava filas e erros de cobrança, mesmo trabalhando muito ela amargava prejuízo.
O SISBere2 automatiza o atendimento, controla estoque, gerencia caixa e gera relatórios de faturamento.

## Funcionalidades

- Menu principal com 7 opções (3 categorias de venda, pagamento, abertura e fechamento de caixa)
- Catálogo expandido com produtos e estoque inicial carregados nas variáveis do sistema:
  - Material de Limpeza (7 itens)
  - Alimentos (7 itens)
  - Padaria (7 itens, com estoque diário)
- Controle de estoque com bloqueio de venda quando o produto está esgotado
- Sistema de descontos progressivos para pagamento em dinheiro:
  - Até R$ 50,00 → 5%
  - Acima de R$ 50,00 e abaixo de R$ 200,00 → 10%
  - R$ 200,00 ou mais → percentual variável informado pela Dona Berê
- Cálculo de troco automático para pagamento em dinheiro
- Validação de cartão com possibilidade de reescolha em caso de recusa
- Abertura de caixa com registro do valor inicial (fundo de troco) e atualização do estoque diário da padaria
- Fechamento de caixa com relatório completo: faturamento total, faturamento por categoria, quantidade de vendas e dinheiro em caixa

## Conceitos e Recursos Técnicos

- Matrizes bidimensionais para armazenamento de preço e estoque dos produtos
- Vetores para acumular quantidades vendidas por sessão
- Variáveis globais para o estado do caixa e faturamento do dia
- Funções com passagem de parâmetros e retorno de valores**, abrangendo:
  - `void` sem parâmetro (`exibirMenuPrincipal`, `fechamentoCaixa`)
  - `void` com parâmetro (`atualizarEstoquePadaria`, `aberturaCaixa`)
  - Função com parâmetro e retorno `float` (`moduloVenda`, `calcularDesconto`)
  - Função com parâmetro e retorno `int` (`processarPagamento`)
- Função genérica `moduloVenda`** que serve aos 3 módulos de venda (princípio DRY)
- Validação defensiva de índices, estoque e quantidades
- `main()` enxuta focada apenas em coordenar o fluxo


## Como Compilar e Executar

Requer GCC instalado.

```bash
gcc SISBere2.c -o SISBere2
./SISBere2
```

No Windows com MinGW:

```bash
gcc SISBere2.c -o SISBere2.exe
SISBere2.exe
```

## Equipe

Trabalho em grupo desenvolvido para a UniAmérica — turma de Engenharia de Software, semestre 2026/1.

- Deivid Nunes Bobato — líder
- Mateus
- Vitor
- Gustavo
- João
