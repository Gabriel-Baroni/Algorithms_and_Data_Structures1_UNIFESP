#include <stdio.h>
#include <stdlib.h>

typedef struct arv{
    int info;
    struct arv* esq;
    struct arv* dir;
}Arv;
typedef struct noFila{
    Arv* info;
    struct noFila* prox;
}NoFila;

typedef struct fila{
    NoFila* prim;
    NoFila* fim;
}Fila;

Fila* criar_fila(){
    Fila* f = malloc(sizeof(Fila));
    f->prim = NULL;
    f->fim = NULL;
    return f; 
}

void inserir_fila(Fila* f, Arv* v){
    NoFila* no = malloc(sizeof(NoFila));
    no->info = v;
    no->prox = NULL; 
    if(f->prim== NULL){
        f->prim = no;
    }else{
        f->fim->prox = no;
    }
    f->fim = no; 
}

Arv* retira_fila(Fila* f){
    if(f->prim == NULL){
        return NULL; 
    }
    Arv* retira = f->prim->info;
    NoFila* excluido = f->prim;
    f->prim = f->prim->prox; 
    if(f->prim == NULL){
        f->fim = NULL;
    }
    free(excluido);
    return retira; 
}

Arv* criar_arv(){
    return NULL;
}

int arv_vazia(Arv* raiz){
    return raiz==NULL;
}

Arv* insere_arv(Arv* raiz, int v){
    if(arv_vazia(raiz)){
        raiz = malloc(sizeof(Arv)); 
        raiz->info = v;
        raiz->esq = NULL;
        raiz->dir = NULL;  
    }else if(raiz->info > v){
        raiz->esq = insere_arv(raiz->esq, v);
    }else{
        raiz->dir = insere_arv(raiz->dir, v); 
    }
    return raiz; 
}

void libera_fila(Fila* f){
    if(f==NULL) return; 
   NoFila* p = f->prim;
    while(p!=NULL){
        NoFila* aux = p->prox;
        free(p);
        p=aux; 
    }
    free(f); 
}

Arv* remover(Arv* raiz, int v){
    if (arv_vazia(raiz)) return NULL;
    Arv* prox = raiz;
    Arv* ant= NULL; 
    while(prox!=NULL && prox->info != v){
        if(prox->info > v){
            ant=prox;
            prox = prox->esq; 
        } else{
            ant=prox; 
            prox = prox->dir; 
        }
    }
    if(prox==NULL){
        return raiz; 
    }

    if(prox->dir==NULL && prox->esq==NULL){
        if(prox == raiz){
            free(prox);
            return NULL; 
        }
        if(ant->info > prox->info){
            ant->esq = NULL;
        }else{
            ant->dir = NULL; 
        }
        free(prox);

    }else if(prox->dir == NULL){
        if(prox == raiz){
            raiz = raiz->esq; 
            free(prox);
            return raiz; 
        }
        Arv* t = prox->esq; 
        free(prox);
        if(ant->info > t->info){
            ant->esq = t;
        }else{
            ant->dir = t; 
        }
    } else if(prox->esq == NULL){
         if(prox == raiz){
            raiz = raiz->dir; 
            free(prox);
            return raiz; 
        }
        Arv* t = prox->dir; 
        free(prox);
        if(ant->info > t->info){
            ant->esq = t;
        }else{
            ant->dir = t; 
        }
    }else{
        Arv* p = prox->dir;
        Arv* anterior_p = prox; 
        while(p->esq != NULL){
            anterior_p = p; 
            p=p->esq;
        }
        prox->info = p->info;
        Arv* t = p->dir; 
        if(anterior_p->esq == p){
                anterior_p->esq = t;
        }else{
            anterior_p->dir = t;
        }
        free(p); 
    }
    return raiz;
}


void imprimir(Arv* raiz){
    if(arv_vazia(raiz)) return;
    Fila* fila = criar_fila();
    inserir_fila(fila, raiz); 
    while(fila->prim != NULL){
        Arv* atual = retira_fila(fila); 
        if(atual->esq != NULL){
            inserir_fila(fila, atual->esq);
        }
        if(atual->dir != NULL){
            inserir_fila(fila, atual->dir);
        }
        printf("%d", atual->info); 
    }
    libera_fila(fila); 
}

int conta_nos(Arv* raiz){
    if(raiz==NULL) return 0;
    return 1+ conta_nos(raiz->esq) + conta_nos(raiz->dir); 
}

void liberar_arv(Arv* raiz){
    if(raiz == NULL) return;
    liberar_arv(raiz->esq);
    liberar_arv(raiz->dir);
    free(raiz); 
}


int main(){
    int n, m, c, valor, *lista;  
    Arv* arvore = criar_arv();
    scanf("%d", &n);
    for(int i = 0; i<n; i++){
        scanf("%d", &valor);
        arvore = insere_arv(arvore, valor); 
    }
    scanf("%d", &m);
    lista = malloc(m*sizeof(int));
    for(int i = 0; i<m; i++){
        scanf("%d", &lista[i]); 
    }

    imprimir(arvore); 
    printf("\n");

    for(int i = 0; i<m; i++){
        arvore = remover(arvore, lista[i]);
    }

    c=conta_nos(arvore);
    printf("%d\n", c); 
    liberar_arv(arvore); 
    free(lista);
    return 0;
}