#ifndef ARVOREINT_H        // Evita inclusao duplicada deste arquivo
#define ARVOREINT_H

#include <iostream>        // Para entrada e saida de dados (cout, cin)
using namespace std;

// Estrutura basica de um no da arvore binaria de inteiros
struct NoInt {
    int valor;        // valor armazenado no no
    int contador;     // contador para lidar com valores repetidos
    NoInt *esq;       // ponteiro para o filho da esquerda
    NoInt *dir;       // ponteiro para o filho da direita

    // Construtor: inicializa o no com um valor e contador = 1
    NoInt(int v) {
        valor = v;
        contador = 1;
        esq = dir = NULL;  // no comeca sem filhos
    }
};

// Classe que representa uma Arvore Binaria de Busca (BST)
class ArvoreInt {
private:
    NoInt *raiz;  // ponteiro para o no raiz da arvore

    // Funcoes auxiliares privadas (usadas internamente pela classe)
    NoInt* inserir(NoInt* no, int valor);   // insere um valor recursivamente
    NoInt* remover(NoInt* no, int valor);   // remove um valor recursivamente
    NoInt* encontrarMinimo(NoInt* no);      // retorna o no com o menor valor da subarvore
    void listarEmOrdem(NoInt* no);          // percorre e lista em ordem crescente
    int maiorValor(NoInt* no);              // encontra o maior valor da arvore
    int ehCheia(NoInt* no);                 // verifica se a arvore e cheia (todos os nos com 0 ou 2 filhos)

public:
    // Construtor: inicializa a arvore vazia
    ArvoreInt();

    // Metodos publicos acessiveis fora da classe
    void inserir(int valor);          // insere um valor na arvore
    void remover(int valor);          // remove um valor da arvore
    void listar();                    // lista os elementos em ordem
    int buscarMaiorValor();           // retorna o maior valor da arvore
    int verificarCheia();             // retorna 1 se for cheia, 0 caso contrario
    NoInt* getRaizInterno();          // retorna o ponteiro da raiz (para uso interno)
};

#endif

