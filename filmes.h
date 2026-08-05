#ifndef _FILMES_H
#define _FILMES_H

typedef struct noFilme Filme;
typedef struct noUsuario Usuario;

Usuario* criaLista();

// Função auxiliar
Usuario* buscaUsuario(Usuario *inicio, char *nome);

// Funções Básicas
void cadastraUsuario(Usuario **inicio, char *nome);
void removeUsuario(Usuario **inicio, char *nome);
void exibeUsuarios(Usuario *inicio);
void insereFilme(Usuario *user, char *tit, char *cat);
void exibeFilmes(Usuario *user);

// Funções Extras
void contarFilmesAssistidos(Usuario *inicio, char *nomeUsuario);
void listarFilmesPorCategoria(Usuario *inicio, char *categoria);

// Cruzamento de Dados
void identificarFilmesComum(Usuario *inicio);
void filmeMaisAssistido(Usuario *inicio);
void listarUsuariosPorFilme(Usuario *inicio, char *tituloFilme);

// Entrada por arquivo
void carregarDadosDeArquivo(Usuario **lista);

#endif