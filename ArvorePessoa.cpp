#include "ArvorePessoa.h"   // Inclui o cabecalho com a definicao da classe e da estrutura Pessoa

// Construtor: inicia a arvore vazia
ArvorePessoa::ArvorePessoa() {
    raiz = NULL;   // nenhuma pessoa inserida ainda
}

// Funcao recursiva para inserir uma nova pessoa na arvore
Pessoa* ArvorePessoa::inserir(Pessoa* no, string nome, char sexo, int idade, float peso) {
    // Caso base: se o no atual for nulo, cria um novo no com os dados informados
    if (no == NULL)
        return new Pessoa(nome, sexo, idade, peso);

    // Caso contrario, decide se vai para a esquerda ou direita (ordem alfabetica pelo nome)
    if (nome < no->nome)
        no->esq = inserir(no->esq, nome, sexo, idade, peso);  // insere na subarvore esquerda
    else
        no->dir = inserir(no->dir, nome, sexo, idade, peso);  // insere na subarvore direita

    return no;  // retorna o ponteiro atualizado
}

// Metodo publico para inserir uma pessoa (chama a versao recursiva)
void ArvorePessoa::inserir(string nome, char sexo, int idade, float peso) {
    raiz = inserir(raiz, nome, sexo, idade, peso);
}

// Funcao recursiva para listar todas as pessoas em ordem alfabetica
void ArvorePessoa::listar(Pessoa* no) {
    if (no != NULL) {
        listar(no->esq);  // percorre primeiro a subarvore esquerda
        cout << no->nome << " (" << no->sexo << ", " << no->idade << " anos, " << no->peso << "kg)\n";
        listar(no->dir);  // depois percorre a subarvore direita
    }
}

// Metodo publico que inicia a listagem a partir da raiz
void ArvorePessoa::listar() {
    listar(raiz);
}

// Funcao recursiva para gerar listas separadas de homens e mulheres
void ArvorePessoa::gerarListas(Pessoa* no, string &homens, string &mulheres) {
    if (no != NULL) {
        gerarListas(no->esq, homens, mulheres);   // percorre subarvore esquerda

        // Verifica o sexo e adiciona o nome na lista correspondente
        if (no->sexo == 'M' || no->sexo == 'm')
            homens += no->nome + "\n";
        else
            mulheres += no->nome + "\n";

        gerarListas(no->dir, homens, mulheres);   // percorre subarvore direita
    }
}

// Metodo publico que chama a funcao recursiva e exibe o resultado
void ArvorePessoa::gerarListas() {
    string homens = "", mulheres = "";   // strings para armazenar os nomes
    gerarListas(raiz, homens, mulheres);

    // Exibe as duas listas separadas
    cout << "\n--- Lista de Homens ---\n" << homens;
    cout << "\n--- Lista de Mulheres ---\n" << mulheres;
}

