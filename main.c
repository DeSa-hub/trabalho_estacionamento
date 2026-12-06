/*
 * Trabalho Pratico - Estacionamento em uma via
 * Disciplina: Estrutura de Dados - IFMS Campus Tres Lagoas
 * Aluno(s): [SEU NOME AQUI]
 * Arvore balanceada escolhida: Arvore AVL
 */

#include <stdio.h>
#include <stdlib.h>
#include "avl.h"
#include "hash.h"
#include "fila.h"

static void limpar_buffer(void) 
  {
  int c;
  while ((c = getchar()) != '\n' && c != EOF) 
    {
    }
  }

static int metros_para_cm(double m) 
  {
  return (int)(m * 100.0 + 0.5);
  }

static void mostrar_estado(NoAVL *arvore_pos, NoAVL *arvore_vagas,
                           TabelaHash *hash, Fila *fila,
                           int tam_via, int ocupado_cm) 
  {
  double perc = (tam_via > 0) ? ((double)ocupado_cm * 100.0 / tam_via) : 0.0;

  printf("\n--------------------------------------------------\n");
  printf("Via: %.2f m | Ocupacao: %.2f%%\n", tam_via / 100.0, perc);
  printf("Mapa: ");
  imprimir_mapa_em_ordem(arvore_pos);
  printf("\n\n");

  imprimir_hash(hash);
  printf("\nArvore AVL de vagas livres:\n");
  imprimir_arvore_vagas(arvore_vagas);
  printf("\n");
  imprimir_fila(fila);
  printf("--------------------------------------------------\n");
  }

/* aloca o veiculo no inicio da vaga escolhida e atualiza as duas arvores */
static int ocupar_vaga(NoAVL **arvore_pos, NoAVL **arvore_vagas, int *ocupado_cm,
                       int id, int tam_cm, Trecho vaga) 
  {
  NoAVL *no_pos;
  int sobra;

  *arvore_vagas = remover_avl(*arvore_vagas, vaga, cmp_vaga);

  no_pos = buscar_avl(*arvore_pos, vaga, cmp_posicao);
  if (no_pos != NULL) 
    {
    no_pos->dado.tam = tam_cm;
    no_pos->dado.ocupado = 1;
    no_pos->dado.id_veiculo = id;
    }

  sobra = vaga.tam - tam_cm;
  if (sobra > 0) 
    {
    Trecho resto;
    resto.inicio = vaga.inicio + tam_cm;
    resto.tam = sobra;
    resto.ocupado = 0;
    resto.id_veiculo = -1;

    *arvore_pos = inserir_avl(*arvore_pos, resto, cmp_posicao);
    *arvore_vagas = inserir_avl(*arvore_vagas, resto, cmp_vaga);
    }

  *ocupado_cm += tam_cm;
  return vaga.inicio;
  }

static void operacao_estacionar(NoAVL **arvore_pos, NoAVL **arvore_vagas,
                                TabelaHash *hash, Fila *fila,
                                int tam_via, int *ocupado_cm) 
  {
  int id, tam_cm;
  double tam_m;
  NoAVL *vaga;

  printf("Identificacao do veiculo (numero natural): ");
  if (scanf("%d", &id) != 1 || id < 0) 
    {
    limpar_buffer();
    printf("Identificacao invalida.\n");
    return;
    }

  printf("Tamanho do veiculo em metros (ex: 4.50): ");
  if (scanf("%lf", &tam_m) != 1) 
    {
    limpar_buffer();
    printf("Tamanho invalido.\n");
    return;
    }
  limpar_buffer();

  tam_cm = metros_para_cm(tam_m);
  if (tam_cm <= 0) 
    {
    printf("O tamanho deve ser maior que zero.\n");
    return;
    }

  if (buscar_hash(hash, id) != NULL) 
    {
    printf("Ja existe um veiculo com a identificacao %d.\n", id);
    return;
    }

  if (tam_cm > tam_via) 
    {
    printf("Nao foi possivel estacionar: veiculo excede o tamanho da via (%.2f m).\n",
           tam_via / 100.0);
    return;
    }

  vaga = buscar_menor_vaga(*arvore_vagas, tam_cm);
  if (vaga != NULL) 
    {
    Trecho escolhida = vaga->dado;
    int pos = ocupar_vaga(arvore_pos, arvore_vagas, ocupado_cm, id, tam_cm, escolhida);
    inserir_hash(hash, id, tam_cm, pos, 'E');
    printf("Veiculo %d estacionado com sucesso na posicao %.2f m.\n", id, pos / 100.0);
    }
  else 
    {
    inserir_hash(hash, id, tam_cm, -1, 'A');
    enfileirar(fila, id, tam_cm);
    printf("Sem vaga compativel no momento. Veiculo %d entrou na fila de espera.\n", id);
    }
  }

static void verificar_fila(NoAVL **arvore_pos, NoAVL **arvore_vagas,
                           TabelaHash *hash, Fila *fila, int *ocupado_cm) 
  {
  while (!fila_vazia(fila)) 
    {
    int id_frente = fila->inicio->id;
    NoHash *reg = buscar_hash(hash, id_frente);
    NoAVL *vaga;
    Trecho escolhida;
    char resp;

    if (reg == NULL) 
      {
      desenfileirar(fila);
      continue;
      }

    vaga = buscar_menor_vaga(*arvore_vagas, reg->tam);
    if (vaga == NULL) 
      {
      break;
      }

    escolhida = vaga->dado;
    printf("\nExiste vaga compativel (%.2f m em %.2f) para o veiculo %d (%.2f m) da fila.\n",
           escolhida.tam / 100.0, escolhida.inicio / 100.0, reg->id, reg->tam / 100.0);
    printf("Estacionar esse veiculo agora? (s/n): ");
    if (scanf(" %c", &resp) != 1) 
      {
      limpar_buffer();
      break;
      }
    limpar_buffer();

    if (resp == 's' || resp == 'S') 
      {
      int pos;
      desenfileirar(fila);
      pos = ocupar_vaga(arvore_pos, arvore_vagas, ocupado_cm, reg->id, reg->tam, escolhida);
      /* altera apenas o estado na tabela hash, sem remover e reinserir */
      reg->inicio = pos;
      reg->estado = 'E';
      printf("Veiculo %d saiu da fila e estacionou em %.2f m.\n", reg->id, pos / 100.0);
      }
    else 
      {
      printf("Veiculo %d permanecera aguardando na fila.\n", reg->id);
      break;
      }
    }
  }

static void operacao_saida(NoAVL **arvore_pos, NoAVL **arvore_vagas,
                           TabelaHash *hash, Fila *fila, int *ocupado_cm) 
  {
  int id, pos_ini, tam_carro;
  int tem_ant_livre, tem_suc_livre;
  int novo_inicio, novo_tam;
  NoHash *reg;
  NoAVL *no_ant, *no_suc, *alvo;
  Trecho chave_pos = {0, 0, 0, -1};
  Trecho ant_dado = {0, 0, 0, -1};
  Trecho suc_dado = {0, 0, 0, -1};
  Trecho nova_vaga;

  printf("Identificacao do veiculo para saida: ");
  if (scanf("%d", &id) != 1) 
    {
    limpar_buffer();
    printf("Identificacao invalida.\n");
    return;
    }
  limpar_buffer();

  reg = buscar_hash(hash, id);
  if (reg == NULL) 
    {
    printf("Veiculo %d nao encontrado.\n", id);
    return;
    }
  if (reg->estado != 'E') 
    {
    printf("Veiculo %d nao esta estacionado (esta na fila de espera).\n", id);
    return;
    }

  pos_ini = reg->inicio;
  tam_carro = reg->tam;
  remover_hash(hash, id);
  *ocupado_cm -= tam_carro;

  chave_pos.inicio = pos_ini;
  no_ant = antecessor_pos(*arvore_pos, pos_ini);
  no_suc = sucessor_pos(*arvore_pos, pos_ini);

  /* copia os dados dos vizinhos antes de alterar a arvore */
  tem_ant_livre = (no_ant != NULL && !no_ant->dado.ocupado);
  tem_suc_livre = (no_suc != NULL && !no_suc->dado.ocupado);
  if (tem_ant_livre) ant_dado = no_ant->dado;
  if (tem_suc_livre) suc_dado = no_suc->dado;

  novo_inicio = pos_ini;
  novo_tam = tam_carro;

  if (tem_ant_livre) 
    {
    *arvore_vagas = remover_avl(*arvore_vagas, ant_dado, cmp_vaga);
    novo_inicio = ant_dado.inicio;
    novo_tam += ant_dado.tam;
    }
  if (tem_suc_livre) 
    {
    *arvore_vagas = remover_avl(*arvore_vagas, suc_dado, cmp_vaga);
    novo_tam += suc_dado.tam;
    }

  if (tem_ant_livre) 
    {
    *arvore_pos = remover_avl(*arvore_pos, chave_pos, cmp_posicao);
    if (tem_suc_livre) 
      {
      *arvore_pos = remover_avl(*arvore_pos, suc_dado, cmp_posicao);
      }
    alvo = buscar_avl(*arvore_pos, ant_dado, cmp_posicao);
    if (alvo != NULL) 
      {
      alvo->dado.tam = novo_tam;
      }
    }
  else 
    {
    if (tem_suc_livre) 
      {
      *arvore_pos = remover_avl(*arvore_pos, suc_dado, cmp_posicao);
      }
    alvo = buscar_avl(*arvore_pos, chave_pos, cmp_posicao);
    if (alvo != NULL) 
      {
      alvo->dado.tam = novo_tam;
      alvo->dado.ocupado = 0;
      alvo->dado.id_veiculo = -1;
      }
    }

  nova_vaga.inicio = novo_inicio;
  nova_vaga.tam = novo_tam;
  nova_vaga.ocupado = 0;
  nova_vaga.id_veiculo = -1;
  *arvore_vagas = inserir_avl(*arvore_vagas, nova_vaga, cmp_vaga);

  printf("Saida do veiculo %d registrada. Vaga livre resultante: %.2f m em %.2f.\n",
         id, novo_tam / 100.0, novo_inicio / 100.0);

  verificar_fila(arvore_pos, arvore_vagas, hash, fila, ocupado_cm);
  }

int main(void) 
  {
  NoAVL *arvore_pos = NULL;
  NoAVL *arvore_vagas = NULL;
  TabelaHash hash;
  Fila fila;
  Trecho inicial;
  double via_m;
  int tam_via = 0;
  int ocupado_cm = 0;
  int opcao = -1;

  do 
    {
    printf("Informe o comprimento M da via em metros (ex: 20.00): ");
    if (scanf("%lf", &via_m) != 1) 
      {
      limpar_buffer();
      via_m = 0.0;
      }
    else 
      {
      limpar_buffer();
      }
    tam_via = metros_para_cm(via_m);
    if (tam_via <= 0) 
      {
      printf("Valor invalido. Digite um numero positivo.\n");
      }
    }
  while (tam_via <= 0);

  inicializar_hash(&hash, 7);
  inicializar_fila(&fila);

  inicial.inicio = 0;
  inicial.tam = tam_via;
  inicial.ocupado = 0;
  inicial.id_veiculo = -1;

  arvore_pos = inserir_avl(arvore_pos, inicial, cmp_posicao);
  arvore_vagas = inserir_avl(arvore_vagas, inicial, cmp_vaga);

  mostrar_estado(arvore_pos, arvore_vagas, &hash, &fila, tam_via, ocupado_cm);

  while (opcao != 0) 
    {
    printf("\n1 - Estacionar veiculo\n");
    printf("2 - Saida de veiculo\n");
    printf("0 - Encerrar\n");
    printf("Opcao: ");

    if (scanf("%d", &opcao) != 1) 
      {
      limpar_buffer();
      printf("Opcao invalida.\n");
      opcao = -1;
      continue;
      }
    limpar_buffer();

    if (opcao == 1) 
      {
      operacao_estacionar(&arvore_pos, &arvore_vagas, &hash, &fila, tam_via, &ocupado_cm);
      mostrar_estado(arvore_pos, arvore_vagas, &hash, &fila, tam_via, ocupado_cm);
      }
    else if (opcao == 2) 
      {
      operacao_saida(&arvore_pos, &arvore_vagas, &hash, &fila, &ocupado_cm);
      mostrar_estado(arvore_pos, arvore_vagas, &hash, &fila, tam_via, ocupado_cm);
      }
    else if (opcao != 0) 
      {
      printf("Opcao invalida.\n");
      }
    }

  liberar_avl(arvore_pos);
  liberar_avl(arvore_vagas);
  liberar_hash(&hash);
  liberar_fila(&fila);

  printf("Programa encerrado e memoria liberada.\n");
  return 0;
  }
