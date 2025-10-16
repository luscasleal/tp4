#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
/* coloque demais includes aqui */

/* ------------------- Nao altere estas structs ------------------------- */
struct nodo {
    int chave;
    struct nodo *prox;
};

struct lista {
    struct nodo *ini;
    struct nodo *ptr; /* ponteiro para algum nodo da lista (iterador) */
    int tamanho;

};
/* ---------------------------------------------------------------------- */

struct lista *lista_cria (){
    struct lista *l;
    l = malloc(sizeof(struct lista));
    if (!l)
        return NULL;

    l -> ini = NULL;
    l -> ptr = NULL;
    l -> tamanho = 0;

    return l;
}

void lista_destroi (struct lista **lista){
  if (!lista || !*lista)
        return;

    struct nodo *atual = (*lista)->ini;
    struct nodo *prox;

    while (atual != NULL) {
        prox = atual->prox;
        free(atual);
        atual = prox;
    }

    free(*lista);
    *lista = NULL;
    }

int lista_insere_inicio (struct lista *lista, int chave){
/*     if (!lista)
        return 0;

    struct nodo *n;
    n = malloc(sizeof(struct nodo));
    
    if(!n)
        return 0;

            
    n -> chave = chave;
    n -> prox = lista -> ini;

    lista -> ini = n;
    lista -> tamanho++;

    return 1; */

    if (!lista)
        return 0;

    struct nodo *n = malloc(sizeof(struct nodo));
    if (!n)
        return 0;

    n->chave = chave;
    n->prox = NULL; /*  // último nó termina aqui */

    if (lista->ini == NULL) {  /* // lista vazia */
        lista->ini = n;
    } else {
        struct nodo *p = lista->ini;
        while (p->prox != NULL)  /* // vai até o último nó */
            p = p->prox;
        p->prox = n;
    }

    lista->tamanho++;
    return 1;

}

int lista_insere_fim (struct lista *lista, int chave){
    struct nodo *n/* , *fim */;
    n = malloc (sizeof(struct nodo));
    if (!n)
        return 0;

    

    struct nodo **p = &lista->ini;

    while (*p != NULL)
        p = &(*p)->prox;
/* 
    if (lista -> ini == NULL)
    {
        lista -> ini = n;
        return 1;
    }
    else {
    fim = lista -> ini;

    while (fim -> prox != NULL){
        fim = fim -> prox;  
    }
 */
   /*  fim -> prox = n; */

    *p = n;

    n -> chave = chave;
    n -> prox = NULL;
    
    lista -> tamanho++;
    return 1;
    }

int lista_insere_ordenado (struct lista *lista, int chave){
    if (!lista)
        return 0;

    struct nodo *n = malloc(sizeof(struct nodo));
    if (!n)
        return 0;

    n->chave = chave;
    n->prox = NULL;

    struct nodo **p = &lista->ini;

    while (*p != NULL && (*p)->chave < chave) {
        p = &(*p)->prox;
    }

    n->prox = *p;
    *p = n;

    lista->tamanho++;
    return 1;

}

int lista_remove_ordenado (struct lista *lista, int chave){
    if (!lista || lista->ini == NULL)
        return 0;

    struct nodo **p = &lista->ini;

    while (*p != NULL && (*p)->chave < chave){
        p = &(*p)->prox;
    }

    if (*p == NULL)
        return 0;

    struct nodo *aux = *p;
    *p = (*p)->prox;
    free(aux);
    aux = NULL;

    lista->tamanho--;
    return 1;
}

int lista_remove_inicio (struct lista *lista, int *chave){
    struct nodo *n, *ini;

    if (lista -> ini == NULL)
       return 0;

    ini = lista -> ini;
    n = ini -> prox;

    *chave = ini -> chave;

    free(ini);
    ini = NULL;

    lista -> ini = n;
    lista -> tamanho--;
    return 1;    
 
    

}

int lista_remove_fim (struct lista *lista, int *chave){
    struct nodo *fim, *anterior;

    if (lista -> ini == NULL)
        return 0;

    fim = lista -> ini;

    while (fim -> prox != NULL){
        anterior = fim;
        fim = fim -> prox;
    }
    
    *chave = fim -> chave;

    if (fim){
    free(fim);
    fim = NULL;
    anterior -> prox = NULL;
    lista -> tamanho--;
    }

    if (lista -> tamanho < 0)
        lista -> ini = NULL;

    return 1;
}

int lista_vazia (struct lista *lista){
    if (lista -> ini == NULL)
        return 1;
    return 0;
}

int lista_tamanho (struct lista *lista){
    if (!lista)
        return 0;

    return (lista -> tamanho);
}

int lista_pertence (struct lista *lista, int chave){
    if (!lista || lista->ini == NULL)
        return 0;

    struct nodo **p = &(lista -> ini);
    
    while (*p != NULL && (*p) -> chave != chave){
        p = &(*p)->prox;
    }

    if (*p == NULL)
        return 0;

    return 1;
}

void lista_inicia_iterador (struct lista *lista){
    lista -> ptr = lista -> ini;
}

int lista_incrementa_iterador (struct lista *lista, int *chave){
    if (lista->ptr == NULL)
        return 0;

    *chave = lista->ptr->chave;
    lista->ptr = lista->ptr->prox;

    return 1;
}
