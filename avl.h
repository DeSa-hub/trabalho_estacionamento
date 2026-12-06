#ifndef AVL_H
#define AVL_H

typedef struct
  {
  int inicio;     /* posicao inicial em cm */
  int tam;        /* tamanho do trecho em cm */
  int ocupado;    /* 1 = ocupado, 0 = livre */
  int id_veiculo; /* id do veiculo se ocupado, -1 se livre */
  } Trecho;

typedef struct NoAVL
  {
  Trecho dado;
  int altura;
  struct NoAVL *esq;
  struct NoAVL *dir;
  } NoAVL;

typedef int (*FuncCmp)(Trecho, Trecho);

int cmp_posicao(Trecho a, Trecho b);
int cmp_vaga(Trecho a, Trecho b);

NoAVL *inserir_avl(NoAVL *raiz, Trecho dado, FuncCmp cmp);
NoAVL *remover_avl(NoAVL *raiz, Trecho chave, FuncCmp cmp);
NoAVL *buscar_avl(NoAVL *raiz, Trecho chave, FuncCmp cmp);

NoAVL *buscar_menor_vaga(NoAVL *raiz, int tam_min);
NoAVL *antecessor_pos(NoAVL *raiz, int inicio);
NoAVL *sucessor_pos(NoAVL *raiz, int inicio);

void imprimir_mapa_em_ordem(NoAVL *raiz);
void imprimir_arvore_vagas(NoAVL *raiz);
void liberar_avl(NoAVL *raiz);

#endif
