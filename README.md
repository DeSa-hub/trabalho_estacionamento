# Sistema de Gerenciamento de Estacionamento

Aplicação desenvolvida em linguagem **C (padrão C11)** para controle e gerenciamento de fluxo de veículos em um estacionamento. O projeto aplica três estruturas de dados fundamentais trabalhando em conjunto para otimizar a busca, o armazenamento ordenado e o controle de espera.

---

## Arquitetura e Estruturas de Dados

O sistema foi modularizado para separar as responsabilidades de cada estrutura de dados:

* **Tabela Hash (`hash.c` / `hash.h`):** Utilizada para indexação e busca rápida ($O(1)$ no caso médio) dos veículos estacionados a partir da placa, evitando varreduras lineares na consulta de vagas.
* **Árvore AVL (`avl.c` / `avl.h`):** Árvore binária de busca autobalanceada responsável por manter os registros organizados de forma ordenada, garantindo complexidade $O(\log n)$ para inserções, remoções e listagens em ordem.
* **Fila (`fila.c` / `fila.h`):** Estrutura FIFO (*First-In, First-Out*) aplicada para gerenciar a fila de espera quando o estacionamento atinge sua capacidade máxima, garantindo a ordem justa de chegada.
* **Controlador Principal (`main.c`):** Responsável pela interface via terminal, leitura de entradas do usuário, validações e integração entre a Tabela Hash, a Árvore AVL e a Fila.
* **Automação de Build (`Makefile`):** Script configurado para compilação modularizada com verificação estrita de dependências entre cabeçalhos (`.h`) e códigos-fonte (`.c`).

---

## Estrutura de Diretórios

```text
trabalho_estacionamento/
├── avl.c        # Implementação das operações e rotações da Árvore AVL
├── avl.h        # Definições de structs e protótipos da Árvore AVL
├── fila.c       # Implementação das operações de enfileirar e desenfileirar
├── fila.h       # Definições de structs e protótipos da Fila
├── hash.c       # Implementação da função de espalhamento e tratamento de colisões
├── hash.h       # Definições de structs e protótipos da Tabela Hash
├── main.c       # Menu interativo e integração das estruturas
├── Makefile     # Regras de compilação e limpeza para Linux
└── README.md    # Documentação do projeto
```

---

## Pré-requisitos (Ambiente Linux)

Para compilar e executar o projeto em distribuições baseadas em Debian/Ubuntu, certifique-se de possuir o compilador `gcc` (com suporte ao padrão C11) e o utilitário `make`:

```bash
sudo apt update
sudo apt install build-essential
```

Para verificar se as ferramentas estão instaladas corretamente:

```bash
gcc --version
make --version
```

---

## Como Compilar e Executar

1. **Clone o repositório ou acesse a pasta do projeto pelo terminal:**
   ```bash
   cd trabalho_estacionamento
   ```

2. **Compile o projeto completo:**
   ```bash
   make
   ```

3. **Execute o programa gerado:**
   ```bash
   ./estacionamento
   ```

---

## Referência Completa de Comandos do Makefile

O `Makefile` foi estruturado com regras individuais e gerais utilizando as flags `-Wall -Wextra -pedantic -std=c11`. Abaixo estão todos os comandos disponíveis para uso no terminal:

| Comando | O que faz |
| :--- | :--- |
| `make` ou `make all` | Executa a regra padrão (`all`), compilando todos os módulos necessários e gerando o executável `estacionamento`. |
| `make estacionamento` | Executa a linkagem dos arquivos objeto (`main.o`, `avl.o`, `fila.o`, `hash.o`) para gerar o binário `estacionamento`. |
| `make main.o` | Compila apenas o módulo principal (`main.c`), verificando dependências com `avl.h`, `fila.h` e `hash.h`. |
| `make avl.o` | Compila apenas o módulo da Árvore AVL (`avl.c` e `avl.h`) gerando o objeto `avl.o`. |
| `make fila.o` | Compila apenas o módulo da Fila (`fila.c` e `fila.h`) gerando o objeto `fila.o`. |
| `make hash.o` | Compila apenas o módulo da Tabela Hash (`hash.c` e `hash.h`) gerando o objeto `hash.o`. |
| `make clean` | Remove todos os arquivos objeto (`main.o`, `avl.o`, `fila.o`, `hash.o`) e o executável `estacionamento` para uma compilação limpa do zero. |

---

## Padrão de Versionamento

O desenvolvimento deste repositório segue o padrão **Conventional Commits**, separando cada módulo e estrutura de dados em commits individuais (`feat` para novas funcionalidades e `docs` para documentação e configuração de build).
