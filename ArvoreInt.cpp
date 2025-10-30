#include "ArvoreInt.h"   // Inclui o cabecalho com a definicao da classe e da estrutura NoInt

// Construtor: inicia a arvore vazia
ArvoreInt::ArvoreInt() {
    raiz = NULL;
}

// Funcao recursiva auxiliar para inserir um valor na arvore
NoInt* ArvoreInt::inserir(NoInt* no, int valor) {
    // Se o no atual for nulo, cria um novo no com o valor
    if (no == NULL)
        return new NoInt(valor);

    // Se o valor ja existe, apenas incrementa o contador (valores repetidos)
    if (valor == no->valor)
        no->contador++;

    // Se o valor for menor, insere na subarvore esquerda
    else if (valor < no->valor)
        no->esq = inserir(no->esq, valor);

    // Se o valor for maior, insere na subarvore direita
    else
        no->dir = inserir(no->dir, valor);

    return no; // Retorna o ponteiro do no atualizado
}

// Metodo publico para inserir (chama o metodo recursivo)
void ArvoreInt::inserir(int valor) {
    raiz = inserir(raiz, valor);
}

// Funcao recursiva para listar os elementos em ordem crescente
void ArvoreInt::listarEmOrdem(NoInt* no) {
    if (no != NULL) {
        listarEmOrdem(no->esq);                     // Visita subarvore esquerda
        cout << no->valor << "(" << no->contador << ") "; // Exibe valor e contador
        listarEmOrdem(no->dir);                     // Visita subarvore direita
    }
}

// Metodo publico para listar toda a arvore
void ArvoreInt::listar() {
    listarEmOrdem(raiz);
    cout << endl;
}

// Funcao auxiliar para encontrar o no com o menor valor (usada na remocao)
NoInt* ArvoreInt::encontrarMinimo(NoInt* no) {
    while (no && no->esq != NULL)
        no = no->esq;  // percorre ate o no mais a esquerda
    return no;
}

// Funcao recursiva para remover um valor da arvore
NoInt* ArvoreInt::remover(NoInt* no, int valor) {
    if (no == NULL) return NULL;  // caso base: arvore vazia

    // Busca o valor na subarvore correta
    if (valor < no->valor)
        no->esq = remover(no->esq, valor);
    else if (valor > no->valor)
        no->dir = remover(no->dir, valor);
    else {
        // Se o valor tiver contador > 1, apenas decrementa (valores repetidos)
        if (no->contador > 1) {
            no->contador--;
            return no;
        }

        // Caso com um ou nenhum filho
        if (no->esq == NULL) {
            NoInt* temp = no->dir;
            delete no;      // libera o no atual
            return temp;    // retorna o filho direito
        } else if (no->dir == NULL) {
            NoInt* temp = no->esq;
            delete no;      // libera o no atual
            return temp;    // retorna o filho esquerdo
        }

        // Caso com dois filhos:
        // encontra o menor valor da subarvore direita (sucessor)
        NoInt* temp = encontrarMinimo(no->dir);

        // copia os dados do sucessor para o no atual
        no->valor = temp->valor;
        no->contador = temp->contador;
        temp->contador = 1;

        // remove o sucessor original da subarvore direita
        no->dir = remover(no->dir, temp->valor);
    }
    return no; // retorna o no atualizado apos a remocao
}

// Metodo publico para remover (chama a versao recursiva)
void ArvoreInt::remover(int valor) {
    raiz = remover(raiz, valor);
}

// Funcao recursiva para encontrar o maior valor da arvore
int ArvoreInt::maiorValor(NoInt* no) {
    if (no == NULL) return -1;          // arvore vazia
    if (no->dir == NULL) return no->valor; // o mais a direita e o maior
    return maiorValor(no->dir);         // continua descendo para a direita
}

// Metodo publico para buscar o maior valor
int ArvoreInt::buscarMaiorValor() {
    return maiorValor(raiz);
}

// Verifica se a arvore e cheia (cada no tem 0 ou 2 filhos)
int ArvoreInt::ehCheia(NoInt* no) {
    if (no == NULL)
        return 1; // arvore vazia e considerada cheia

    // Se o no tiver apenas um filho, nao e cheia
    if ((no->esq == NULL && no->dir != NULL) ||
        (no->esq != NULL && no->dir == NULL))
        return 0;

    // Verifica recursivamente as subarvores esquerda e direita
    return ehCheia(no->esq) && ehCheia(no->dir);
}

// Metodo publico para verificar se a arvore e cheia
int ArvoreInt::verificarCheia() {
    return ehCheia(raiz);
}

// Retorna o ponteiro da raiz (usado em operacoes internas)
NoInt* ArvoreInt::getRaizInterno() {
    return raiz;
}

