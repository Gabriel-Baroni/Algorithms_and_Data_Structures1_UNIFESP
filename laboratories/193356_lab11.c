#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 11

typedef struct noArv{
    char nome[MAX];
    struct noArv* irmao;
    struct noArv* filho;  
}NoArv; 


NoArv* cria_arv(){
    NoArv* raiz = malloc(sizeof(NoArv));
    if(raiz==NULL){
        return NULL; 
    }
    strcpy(raiz->nome, "root");
    raiz->filho = NULL;
    raiz->irmao = NULL;  
    return raiz;
}

NoArv* buscar(NoArv* raiz, char* nome_diretorio){
    if(raiz==NULL){
        return NULL;
    }
    NoArv* p = raiz->irmao;
    NoArv* f =  raiz->filho;
    NoArv* resultado = NULL; 
    if(strcmp(raiz->nome, nome_diretorio) == 0){
        return raiz; 
    }
    if( f!= NULL){
        resultado = buscar(f, nome_diretorio); 
        if(resultado != NULL){
            return resultado;
        }
    }
    if( p != NULL){
        resultado = buscar(p, nome_diretorio); 
        if(resultado != NULL){
            return resultado;
        }
    }
    return NULL; 
}


NoArv* buscarAnterior(NoArv* raiz, char* nome_diretorio){
      if(raiz==NULL){
        return NULL;
    }
    NoArv* p = raiz->irmao;
    NoArv* f =  raiz->filho;
    NoArv* resultado = NULL; 

    if(raiz->filho !=NULL){
        if(strcmp(raiz->filho->nome, nome_diretorio) == 0){
            return raiz; 
        }
    }

    if(raiz->irmao != NULL){
        if(strcmp(raiz->irmao->nome, nome_diretorio) == 0){
            return raiz; 
        }
    }

    if( f!= NULL){
        resultado = buscarAnterior(f, nome_diretorio); 
        if(resultado != NULL){
            return resultado;
        }
    }

    if( p != NULL){
        resultado = buscarAnterior(p, nome_diretorio); 
        if(resultado != NULL){
            return resultado;
        }
    }
    return NULL; 
}

NoArv* insere(NoArv* raiz, char* nome_arquivo, char* nome_diretorio){
    NoArv* diretorio = buscar(raiz, nome_diretorio);
    if(diretorio){
        NoArv* novo = malloc(sizeof(NoArv));
        novo->filho = NULL; 
        strcpy(novo->nome, nome_arquivo); 
        novo->irmao = diretorio->filho;
        diretorio->filho = novo;
    }
    return raiz; 
}

NoArv* apagarPosOrdem(NoArv* raiz){
    if(raiz==NULL) return NULL;
    NoArv* p = raiz;
    if(p->filho != NULL){
        p->filho = apagarPosOrdem(p->filho);
    }
    if(p->irmao != NULL){
        p->irmao = apagarPosOrdem(p->irmao); 
    }
    free(p);
    return NULL; 
}

NoArv* remover(NoArv* raiz, char* nome_arquivo){
    NoArv* removido = buscar(raiz, nome_arquivo);
    NoArv* anterior = NULL; 
    if(removido){
        removido->filho = apagarPosOrdem(removido->filho);
        if(raiz == removido){
            free(removido);
            return NULL; 
        } 
        anterior = buscarAnterior(raiz, nome_arquivo); 
        if(anterior->filho == removido){
            anterior->filho = removido->irmao;
            free(removido);
        } else if(anterior->irmao == removido){
            anterior->irmao = removido->irmao; 
            free(removido);
        }
    }
    return raiz; 
}

NoArv* mover(NoArv* raiz, char* nome_arquivo, char* nome_diretorio){
    if(raiz == NULL) return NULL; 
    NoArv* movido = buscar(raiz, nome_arquivo);
    NoArv* anterior = NULL; 
    if(movido){
        if(raiz == movido){
            return raiz; 
        }
        NoArv* destino = buscar(raiz, nome_diretorio); 
        if(destino){
            anterior = buscarAnterior(raiz, nome_arquivo); 
            if(anterior->filho == movido){
                anterior->filho = movido->irmao;
            } else if(anterior->irmao == movido){
                anterior->irmao = movido->irmao; 
            }
            movido->irmao = destino->filho;
            destino->filho = movido; 
        }
    }
    return raiz; 
}

int imprimirInverso(NoArv* raiz, char* arquivo){
    if(raiz == NULL) return 0;

    if(strcmp(raiz->nome, arquivo) == 0){
        printf("%s", raiz->nome);
        return 1; 
    }

    if(imprimirInverso(raiz->filho, arquivo) == 1){
        printf("<-%s", raiz->nome);
        return 1;
    }
    if(imprimirInverso(raiz->irmao, arquivo) == 1){
        return 1; 
    } 
    return 0;
}


int main(){
    int n; 
    char op[3], arquivo[MAX], diretorio[MAX], buscado[MAX]; 
    NoArv* arvore = cria_arv(); 
    scanf("%d", &n); 
    for(int i = 0; i<n; i++){
        scanf(" %2s", &op);
        if(strcmp(op, "-i") == 0){
            scanf(" %10s", &arquivo);
            scanf(" %10s", &diretorio);
            arvore = insere(arvore, arquivo, diretorio); 
        } else if(strcmp(op, "-m") == 0){
            scanf(" %10s", &arquivo);
            scanf(" %10s", &diretorio);
            arvore = mover(arvore, arquivo, diretorio);
        }else if(strcmp(op, "-r") == 0){
            scanf(" %10s", &arquivo);
            arvore = remover(arvore, arquivo); 
        }
    }
    scanf(" %10s", &buscado);
    if(buscar(arvore, buscado) != NULL){
        imprimirInverso(arvore, buscado); 
    } else{
        printf("Arquivo nao encontrado");
    }
    arvore = apagarPosOrdem(arvore);
    return 0;
}