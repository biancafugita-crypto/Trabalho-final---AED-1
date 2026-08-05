#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filmes.h"

struct noFilme {
    char titulo[100];
    char categoria[100];
    struct noFilme *prox;
    struct noFilme *ant;
};

struct noUsuario {
    char nome[100];
    Filme* inicioFilmes;
    struct noUsuario *prox;
    struct noUsuario *ant;
};

// Função auxiliar para achar usuario
Usuario* buscaUsuario(Usuario *inicio, char *nome) {
    Usuario *aux = inicio;
    
    while(aux != NULL && strcmp(aux->nome, nome) != 0){
        aux = aux->prox;
    }
    
    return aux;
}

// ----Lista de Usuários---- //

Usuario* criaLista(){
    Usuario* novo = NULL;
    return novo;
}

Usuario* criaNoUsuario (char *nome){
    Usuario* novo = (Usuario*) malloc (sizeof(Usuario));
    if (novo != NULL) {
        strcpy(novo->nome, nome);
        novo->inicioFilmes = NULL;
        novo->prox = novo->ant = NULL;
    }
    
    return novo;
}

void cadastraUsuario(Usuario **inicio, char *nome){
    Usuario *novo = criaNoUsuario(nome);
    
    novo->prox = *inicio;
    
    if(*inicio != NULL){        // Lista não vazia precisa arrumar     
        (*inicio)->ant = novo;  // o ponteiro anterior do nó existente //
    }
    
    *inicio = novo;
    
    printf("Usuario %s cadastrado\n", novo->nome);
}

void removeUsuario(Usuario **inicio, char *nome){
    if (*inicio == NULL) return;

    Usuario *atual = buscaUsuario(*inicio, nome);
    
    if (atual == NULL) {
        printf("Erro: Usuario '%s' nao encontrado para remocao.\n", nome);
        return; // Interrompe a função aqui para não dar erro de memória
    }

    if (atual == *inicio) {
        *inicio = atual->prox;
        
        if (*inicio != NULL) {
            (*inicio)->ant = NULL;
        }
        
    } else {
        atual->ant->prox = atual->prox;
    }

    if (atual->prox != NULL) {
        atual->prox->ant = atual->ant;
    }

    Filme *f = atual->inicioFilmes;
    while (f != NULL) {
        Filme *temp = f;
        f = f->prox;
        free(temp);
    }

    free(atual);
}

void exibeUsuarios(Usuario *inicio){
    Usuario *aux = inicio;
    
    if(aux==NULL){
        printf("Nenhum usuario cadastrado");
        return;
    }
    
    while(aux!=NULL){
        printf("\n%s", aux->nome);
        aux = aux->prox;
    }
}


// ----Lista de Filmes---- //

Filme* criaNoFilme (char *tit, char *cat){
    Filme* novo = (Filme*) malloc (sizeof(Filme));
    if (novo != NULL) {
        strcpy(novo->titulo, tit);
        strcpy(novo->categoria, cat);
        novo->prox = novo->ant = NULL;
    }
    
    return novo;
}

void insereFilme(Usuario *user, char *tit, char *cat){
    Filme *novo = criaNoFilme(tit, cat);
    
    novo->prox = user->inicioFilmes;
    
    if(user->inicioFilmes != NULL) {
        user->inicioFilmes->ant = novo;
    }
    
    user->inicioFilmes = novo;
    printf("Filme %s cadastrado para %s\n", novo->titulo, user->nome);
}

void exibeFilmes(Usuario *user){
    Filme *aux = user->inicioFilmes;
    
    if(aux==NULL){
        printf("Nenhum filme assistido");
        return;
    }
    
    while(aux!=NULL){
        printf("\nTitulo: %s", aux->titulo);
        printf("\nCategoria: %s\n", aux->categoria);
        aux = aux->prox;
    }
}


// ----Funções Extras---- //

void contarFilmesAssistidos(Usuario *inicio, char *nomeUsuario) {
    Usuario *u = buscaUsuario(inicio, nomeUsuario);
    
    if(u == NULL){
        printf("Usuario nao encontrado para contagem.\n");
        return;
    }

    int qtd = 0;
    Filme *f = u->inicioFilmes;
    while (f != NULL) {
        qtd++;
        f = f->prox;
    }
    printf("\nTotal de filmes assistidos por %s: %d\n", nomeUsuario, qtd);
}

void listarFilmesPorCategoria(Usuario *inicio, char *categoria) {
    Usuario *u = inicio;
    printf("\n--- Filmes da Categoria: %s ---\n", categoria);
    while (u != NULL) {
        Filme *f = u->inicioFilmes;
        while (f != NULL) {
            if (strcmp(f->categoria, categoria) == 0) {
                printf("Usuario: %s | Filme: %s\n", u->nome, f->titulo);
            }
            f = f->prox;
        }
        u = u->prox;
    }
}


// ----Cruzamento de Dados----//

void identificarFilmesComum(Usuario *inicio) {
    printf("\n--- Filmes em Comum (Mais de 1 usuario) ---\n");
    Usuario *u = inicio;
    
    while (u != NULL) {
        Filme *f = u->inicioFilmes;
        
        while (f != NULL) {
            
            // Verifica se já contabilizamos e imprimimos este filme antes
            int jaVerificado = 0;
            Usuario *verif = inicio;
            
            while (verif != u) {
                Filme *fVerif = verif->inicioFilmes;
                
                while (fVerif != NULL) {
                    
                    if (strcmp(fVerif->titulo, f->titulo) == 0) {
                        jaVerificado = 1;
                        break;
                    }
                    fVerif = fVerif->prox;
                }
                if (jaVerificado) break;
                verif = verif->prox;
            }
            
            if (!jaVerificado) {
                int contador = 0;
                Usuario *contaUser = inicio;
                
                while (contaUser != NULL) {
                    Filme *contaFilme = contaUser->inicioFilmes;
                    
                    while (contaFilme != NULL) {
                        if (strcmp(contaFilme->titulo, f->titulo) == 0) {
                            contador++;
                            break;
                        }
                        contaFilme = contaFilme->prox;
                    }
                    contaUser = contaUser->prox;
                }
                
                if (contador > 1) {
                    printf("Filme: '%s' (Visto por %d pessoas)\n", f->titulo, contador);
                }
            }
            f = f->prox;
        }
        u = u->prox;
    }
}

void filmeMaisAssistido(Usuario *inicio) {
    Usuario *u = inicio;
    char campeaoNome[100] = "";
    int campeaoQtd = 0;

    while (u != NULL) {
        Filme *f = u->inicioFilmes;
        
        while (f != NULL) {
            
            int contador = 0;
            Usuario *contaUser = inicio;
            
            while (contaUser != NULL) {
                
                Filme *contaFilme = contaUser->inicioFilmes;
                
                while (contaFilme != NULL) {
                    
                    if (strcmp(contaFilme->titulo, f->titulo) == 0) {
                        contador++;
                        break;
                    }
                    contaFilme = contaFilme->prox;
                }
                contaUser = contaUser->prox;
            }
            
            if (contador > campeaoQtd) {
                campeaoQtd = contador;
                strcpy(campeaoNome, f->titulo);
            }
            
            f = f->prox;
        }
        u = u->prox;
    }
    if(campeaoQtd > 0) printf("\nFilme Mais Assistido: %s (%d vezes)\n", campeaoNome, campeaoQtd);
}

void listarUsuariosPorFilme(Usuario *inicio, char *tituloFilme) {
    printf("\n--- Usuarios que viram: %s ---\n", tituloFilme);
    Usuario *u = inicio;
    
    while (u != NULL) {
        
        Filme *f = u->inicioFilmes;
        
        while (f != NULL) {
            
            if (strcmp(f->titulo, tituloFilme) == 0) {
                printf("- %s\n", u->nome);
                break;
            }
            f = f->prox;
        }
        u = u->prox;
    }
}

// ----Entrada com Arquivos---- //

void carregarDadosDeArquivo(Usuario **lista) {
    FILE *arquivo = fopen("entrada.txt", "r");
    
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo. O programa iniciara vazio.\n");
        return; 
    }

    char linha[200];
    printf("\n--- LENDO DADOS DO ARQUIVO ---\n");
     
    while (fgets(linha, sizeof(linha), arquivo)) {
        
        linha[strcspn(linha, "\n")] = '\0';
        if (strlen(linha) == 0) continue;
        
        char *nome = strtok(linha, ";");
        char *titulo = strtok(NULL, ";");
        char *categoria = strtok(NULL, ";");
        
        if (titulo != NULL && titulo[0] == ' ') titulo++;
        if (categoria != NULL && categoria[0] == ' ') categoria++;
        
        if (nome != NULL && titulo != NULL && categoria != NULL) {
            
            Usuario *u = buscaUsuario(*lista, nome);
            if (u == NULL) {
                cadastraUsuario(lista, nome);
                u = buscaUsuario(*lista, nome);
            }
            
            insereFilme(u, titulo, categoria);
        }
    }
    
    fclose(arquivo);
    printf("--- DADOS CARREGADOS COM SUCESSO! ---\n");
}