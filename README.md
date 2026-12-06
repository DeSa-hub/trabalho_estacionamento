# Sistema de Gerenciamento de Estacionamento

Projeto desenvolvido em linguagem C (padrão C11) para o gerenciamento de estacionamento utilizando estruturas de dados: Árvore AVL, Tabela Hash e Fila.

## Estrutura do Projeto

* `main.c`: Arquivo principal contendo o menu e o controle de fluxo do sistema.
* `avl.c` / `avl.h`: Implementação da Árvore AVL para organização e consulta ordenada.
* `hash.c` / `hash.h`: Implementação da Tabela Hash para busca rápida de veículos.
* `fila.c` / `fila.h`: Implementação da Fila para controle de espera.
* `Makefile`: Automação de compilação modularizada com verificação de dependências.

## Pré-requisitos (Linux)

Certifique-se de ter o compilador `gcc` (com suporte a C11) e o utilitário `make` instalados no sistema:

```bash
sudo apt update
sudo apt install build-essential# trabalho_estacionamento
