#ifndef ARVOREPESSOA_H      // Evita inclusao duplicada deste arquivo
#define ARVOREPESSOA_H

#include <iostream>         // Entrada e saida (cout, cin)
#include <string>           // Para usar o tipo string
using namespace std;

// Estrutura que representa um no da arvore de pessoas
struct Pessoa {
    string nome;    // nome da pessoa
    char sexo;      // sexo: 'M' ou 'F'
    int idade;      // idade da pessoa
    float peso;     // peso da pessoa

    Pessoa *esq;    // ponteiro para o filho da esquerda
    Pessoa *dir;    // ponteiro para o filho da direita

    // Construtor: inicializa os campos da pessoa
    Pessoa(string n, char s, int i, float p) {
        nome = n;
        sexo = s;
        idade = i;
        peso = p;
        esq = dir = NULL;   // inicia sem filhos
    }
};

// Classe principal que representa a arvore de pessoas
class ArvorePessoa {
private:
    Pessoa *raiz;   // ponteiro para o no raiz da arvore

    // Metodo auxiliar (privado) para inserir recursivamente
    Pessoa* inserir(Pessoa* no, string nome, char sexo, int idade, float peso);

    // Metodo auxiliar (privado) para listar os elementos da arvore
    void listar(Pessoa* no);

    // Metodo auxiliar (privado) que gera listas separadas de homens e mulheres
    void gerarListas(Pessoa* no, string &homens, string &mulheres);

public:
    // Construtor: inicializa a arvore vazia
    ArvorePessoa();

    // Metodo publico para inserir uma pessoa (chama o inserir recursivo)
    void inserir(string nome, char sexo, int idade, float peso);

    // Metodo publico para listar todas as pessoas
    void listar();

    // Metodo publico para gerar e exibir as listas separadas de homens e mulheres
    void gerarListas();
};

#endif

