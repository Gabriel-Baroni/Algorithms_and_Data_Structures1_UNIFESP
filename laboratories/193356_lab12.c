#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int info;
    struct no* prox; 
}No; 

typedef struct grafo {
    int n_vert; // numero de vertices
    No** adj; // lista de adjacencias
}Grafo;

No* cria_no(int n){
    No* novo = malloc(sizeof(No));
    novo->info = n;
    novo->prox = NULL;
    return novo;
}

Grafo* cria_grafo(int n_vertices){
    Grafo* novo = malloc(sizeof(Grafo));
    novo->n_vert = n_vertices;
    novo->adj = malloc(n_vertices*sizeof(No*));
    for(int i=0; i<n_vertices; i++){
        novo->adj[i] = NULL; 
    }
    return novo; 
}

Grafo* adiciona_aresta(Grafo* grafo, int v1, int v2){
    if(grafo == NULL) return NULL; 
    if(v1 >= grafo->n_vert || v1 < 0 || v2 >= grafo->n_vert || v2 < 0) return grafo;
    No* no1 = cria_no(v1);
    No* no2 = cria_no(v2);
    no2->prox = grafo->adj[v1];
    grafo->adj[v1] = no2;
    no1->prox = grafo->adj[v2];
    grafo->adj[v2] = no1;
    return grafo; 
}

int temCaminho(Grafo* grafo, int v1, int v2, int* visitados){
    No* p = grafo->adj[v1];
    if(v1 == v2){
        return 1;
    } else{
        visitados[v1] = 1; 
    }
    for(p; p!=NULL; p=p->prox){
        if(visitados[p->info] == 0){
          if(temCaminho(grafo, p->info, v2, visitados) == 1){
            return 1;
            }
        }
    }
    return 0; 
}

void liberarGrafo(Grafo* grafo){
    if(grafo == NULL) return;
    for(int i =0; i<grafo->n_vert; i++){
        No* p = grafo->adj[i];
        while(p!=NULL){
            No* aux = p->prox;
            free(p);
            p=aux; 
        }
    }
    free(grafo->adj);
    free(grafo); 

}

int main(){
    int n, m, v1, v2;
    scanf("%d", &n);
    scanf("%d", &m);

    int* visitados = malloc(n*sizeof(int));
    for(int i = 0; i<n; i++){
        visitados[i] = 0; 
    }

    Grafo* grafo = cria_grafo(n);
    for(int i = 0; i<m; i++){
        scanf("%d %d", &v1, &v2);
        grafo = adiciona_aresta(grafo, v1, v2);
    }
    scanf("%d %d", &v1, &v2);
    printf("%d",temCaminho(grafo, v1, v2, visitados));
    liberarGrafo (grafo);
    free(visitados); 
    return 0;
}