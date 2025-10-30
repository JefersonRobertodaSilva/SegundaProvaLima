#ifndef GRAPH_H      // Evita inclusao multipla deste mesmo arquivo
#define GRAPH_H

#include <iostream>  // Biblioteca para entrada e saida de dados (cout, cin)
#include <fstream>   // Biblioteca para leitura e escrita em arquivos
#include <string>    // Biblioteca para usar o tipo string
using namespace std;

#define vertex int   // Define "vertex" como sinônimo de int (usado na descricao da classe)

/*
    ===========================================================
    ITEM C – GRAFOS
    ===========================================================
    Questao 1 -> Funcoes de criacao, insercao, remocao, listagem,
                 exibicao da matriz, graus e leitura de arquivo.
    Questao 2 -> Algoritmo de Floyd–Warshall.
*/
class Graph {
private:
    int V;  // Quantidade de vertices do grafo
    int A;  // Quantidade de arestas (ligações entre vertices)

public:
    int **adj;   // Ponteiro duplo para matriz de adjacencia (representa o grafo)
    int **dist;  // Ponteiro duplo para matriz de distancias (usada no algoritmo de Floyd)
    int *grau;   // Vetor que armazena o grau de cada vertice

    // Construtor: inicializa os atributos
    Graph();

    // Destrutor: libera memoria alocada dinamicamente
    ~Graph();

    // ===== Questao 1 =====
    void criar(int n);                            // Cria um grafo com n vertices
    void inserirAresta(int origem, int destino, int peso); // Adiciona uma aresta entre dois vertices
    void removerAresta(int origem, int destino);            // Remove uma aresta existente
    void listar();                               // Lista todas as arestas do grafo
    void mostrarMatriz();                        // Exibe a matriz de adjacencia
    void mostrarGraus();                         // Mostra o grau (numero de ligacoes) de cada vertice
    void carregarDeArquivo(const string &nomeArquivo); // Le o grafo de um arquivo .txt

    // ===== Questao 2 =====
    void floydWarshall();                        // Executa o algoritmo de Floyd–Warshall
};

#endif

