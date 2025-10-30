#ifndef ARVOREAVL_H
#define ARVOREAVL_H
#include <iostream>
#include <string>
#include "ArvorePessoa.h"   // usa a struct Pessoa ja existente
using namespace std;

// Estrutura de no para a arvore AVL que armazena pessoas
struct NoAVL {
    Pessoa *p;          // ponteiro para os dados da pessoa
    NoAVL *esq;         // ponteiro para filho da esquerda
    NoAVL *dir;         // ponteiro para filho da direita
    int altura;         // altura do no (usada no balanceamento)

    NoAVL(Pessoa *dados) {
        p = dados;
        esq = dir = NULL;
        altura = 1;
    }
};

// Classe que representa a arvore AVL de pessoas
class ArvoreAVL {
private:
    NoAVL *raiz;   // ponteiro para o no raiz

    // Funcoes auxiliares privadas
    int altura(NoAVL* n);
    int fatorBalanceamento(NoAVL* n);
    NoAVL* rotacaoDireita(NoAVL* y);
    NoAVL* rotacaoEsquerda(NoAVL* x);
    NoAVL* inserir(NoAVL* no, Pessoa *p);
    NoAVL* remover(NoAVL* no, string nome);
    NoAVL* encontrarMinimo(NoAVL* no);
    void listarEmOrdem(NoAVL* no);
    NoAVL* buscar(NoAVL* no, string nome);

public:
    ArvoreAVL();                     // construtor
    void inserir(Pessoa *p);         // insere pessoa
    void remover(string nome);       // remove pessoa
    void listar();                   // lista em ordem alfabetica
    void consultar(string nome);     // busca por nome

    // Converte a ArvorePessoa (BST) em AVL balanceada
    void converterDe(ArvorePessoa &arv);
};

#endif

