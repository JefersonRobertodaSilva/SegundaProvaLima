#include "Grafo.h"   // Inclui o arquivo de cabecalho com a definicao da classe Graph

// Construtor: inicializa os atributos com valores padrao
Graph::Graph() {
    V = 0;         // quantidade de vertices
    A = 0;         // quantidade de arestas
    adj = NULL;    // ponteiro da matriz de adjacencia
    dist = NULL;   // ponteiro da matriz de distancias (para Floyd)
    grau = NULL;   // ponteiro para vetor de graus
}

// Destrutor: libera toda memoria alocada dinamicamente
Graph::~Graph() {
    if (adj != NULL) {
        for (int i = 0; i < V; i++)
            delete[] adj[i];  // libera cada linha da matriz
        delete[] adj;          // libera o vetor principal
    }
    if (dist != NULL) {
        for (int i = 0; i < V; i++)
            delete[] dist[i]; // libera cada linha da matriz de distancias
        delete[] dist;         // libera o vetor principal
    }
    if (grau != NULL)
        delete[] grau;         // libera o vetor de graus
}

/* ===========================================================
   Questao 1 - Criacao e manipulacao do grafo
   =========================================================== */

void Graph::criar(int n) {
    V = n;   // define a quantidade de vertices
    A = 0;   // zera a quantidade de arestas

    // Aloca a matriz de adjacencia dinamicamente
    adj = new int*[V];
    for (int i = 0; i < V; i++) {
        adj[i] = new int[V];
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;   // inicializa com zero (sem ligacoes)
    }

    // Aloca o vetor de graus e inicializa com zero
    grau = new int[V];
    for (int i = 0; i < V; i++)
        grau[i] = 0;

    cout << "Grafo criado com " << V << " vertices.\n";
}

// Insere uma aresta entre dois vertices com peso
void Graph::inserirAresta(int origem, int destino, int peso) {
    // verifica se os vertices sao validos
    if (origem >= 0 && origem < V && destino >= 0 && destino < V) {
        if (adj[origem][destino] == 0) A++;     // incrementa arestas se ainda nao existia
        adj[origem][destino] = peso;            // define o peso
        adj[destino][origem] = peso;            // grafo nao direcionado
        cout << "Aresta (" << origem << "," << destino << ") inserida.\n";
    } else
        cout << "Vertices invalidos!\n";
}

// Remove uma aresta entre dois vertices
void Graph::removerAresta(int origem, int destino) {
    if (origem >= 0 && origem < V && destino >= 0 && destino < V) {
        if (adj[origem][destino] != 0) A--;     // decrementa arestas se existia
        adj[origem][destino] = 0;               // remove ligacao
        adj[destino][origem] = 0;               // remove simetricamente
        cout << "Aresta (" << origem << "," << destino << ") removida.\n";
    } else
        cout << "Vertices invalidos!\n";
}

// Lista todas as arestas existentes no grafo
void Graph::listar() {
    cout << "\nArestas existentes:\n";
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (adj[i][j] != 0)
                cout << i << " <--(" << adj[i][j] << ")--> " << j << endl;
        }
    }
}

// Mostra a matriz de adjacencia completa
void Graph::mostrarMatriz() {
    cout << "\nMatriz de Adjacencia (" << V << "x" << V << "):\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++)
            cout << adj[i][j] << "\t";   // usa tabulacao para separar colunas
        cout << endl;
    }
}

// Mostra o grau (quantidade de ligacoes) de cada vertice
void Graph::mostrarGraus() {
    cout << "\nGrau dos vertices:\n";
    for (int i = 0; i < V; i++) {
        int g = 0;
        for (int j = 0; j < V; j++)
            if (adj[i][j] != 0) g++;     // conta as ligacoes nao nulas
        grau[i] = g;                     // salva o valor no vetor de graus
        cout << "Vertice " << i << " -> grau " << grau[i] << endl;
    }
}

// Carrega um grafo a partir de um arquivo de texto (.txt)
void Graph::carregarDeArquivo(const string &nomeArquivo) {
    ifstream arq(nomeArquivo.c_str());  // abre o arquivo
    if (!arq) {                         // verifica se conseguiu abrir
        cout << "Erro ao abrir arquivo!\n";
        return;
    }

    int n;
    arq >> n;       // primeira linha contem o numero de vertices
    criar(n);       // cria a estrutura do grafo com n vertices

    int valor;
    int linha = 0, coluna = 0, ult = 0;

    // leitura dos valores da matriz de adjacencia
    while (arq >> valor) {
        if (valor == -1) {
            if (ult == -1) break;  // dois -1 seguidos indicam fim do arquivo
            linha++;               // passa para a proxima linha da matriz
            coluna = 0;            // reseta a coluna
        } else {
            if (linha < V && coluna < V)
                adj[linha][coluna++] = valor;  // insere valor na matriz
        }
        ult = valor;  // guarda o ultimo valor lido
    }

    arq.close();  // fecha o arquivo
    cout << "Grafo carregado com sucesso a partir de \"" << nomeArquivo << "\".\n";
}

/* ===========================================================
   Questao 2 - Algoritmo de Floyd–Warshall
   =========================================================== */
void Graph::floydWarshall() {
    if (V == 0) {  // se o grafo estiver vazio, encerra
        cout << "Grafo vazio!\n";
        return;
    }

    const int INF = 999999;   // valor grande representando infinito
    dist = new int*[V];       // aloca a matriz de distancias

    // Inicializa a matriz de distancias
    for (int i = 0; i < V; i++) {
        dist[i] = new int[V];
        for (int j = 0; j < V; j++) {
            if (i == j)
                dist[i][j] = 0;           // distancia para si mesmo e zero
            else if (adj[i][j] != 0)
                dist[i][j] = adj[i][j];   // usa o peso da aresta
            else
                dist[i][j] = INF;         // sem ligacao = infinito
        }
    }

    // Estrutura principal do algoritmo de Floyd–Warshall
    for (int k = 0; k < V; k++)           // percorre cada vertice intermediario
        for (int i = 0; i < V; i++)       // percorre linhas
            for (int j = 0; j < V; j++)   // percorre colunas
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j]; // atualiza se achar caminho menor

    // Exibe a matriz final de menores caminhos
    cout << "\nMatriz de Menores Caminhos (Floyd–Warshall):\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF)
                cout << "INF\t";    // se for infinito, mostra INF
            else
                cout << dist[i][j] << "\t"; // mostra o valor da distancia
        }
        cout << endl;
    }
}

