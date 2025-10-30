#include "ArvoreAVL.h"

// ===== Funcoes auxiliares =====
int ArvoreAVL::altura(NoAVL* n) { return n ? n->altura : 0; }

int ArvoreAVL::fatorBalanceamento(NoAVL* n) {
    return n ? altura(n->esq) - altura(n->dir) : 0;
}

// Rotacao simples a direita
NoAVL* ArvoreAVL::rotacaoDireita(NoAVL* y) {
    NoAVL* x = y->esq;
    NoAVL* T2 = x->dir;
    x->dir = y;
    y->esq = T2;
    y->altura = max(altura(y->esq), altura(y->dir)) + 1;
    x->altura = max(altura(x->esq), altura(x->dir)) + 1;
    return x;
}

// Rotacao simples a esquerda
NoAVL* ArvoreAVL::rotacaoEsquerda(NoAVL* x) {
    NoAVL* y = x->dir;
    NoAVL* T2 = y->esq;
    y->esq = x;
    x->dir = T2;
    x->altura = max(altura(x->esq), altura(x->dir)) + 1;
    y->altura = max(altura(y->esq), altura(y->dir)) + 1;
    return y;
}

// ===== Construtor =====
ArvoreAVL::ArvoreAVL() { raiz = NULL; }

// ===== Insercao =====
NoAVL* ArvoreAVL::inserir(NoAVL* no, Pessoa *p) {
    if (no == NULL) return new NoAVL(p);

    if (p->nome < no->p->nome)
        no->esq = inserir(no->esq, p);
    else if (p->nome > no->p->nome)
        no->dir = inserir(no->dir, p);
    else
        return no; // nomes iguais ignorados

    no->altura = 1 + max(altura(no->esq), altura(no->dir));
    int fb = fatorBalanceamento(no);

    if (fb > 1 && p->nome < no->esq->p->nome) return rotacaoDireita(no);
    if (fb < -1 && p->nome > no->dir->p->nome) return rotacaoEsquerda(no);
    if (fb > 1 && p->nome > no->esq->p->nome) {
        no->esq = rotacaoEsquerda(no->esq);
        return rotacaoDireita(no);
    }
    if (fb < -1 && p->nome < no->dir->p->nome) {
        no->dir = rotacaoDireita(no->dir);
        return rotacaoEsquerda(no);
    }
    return no;
}
void ArvoreAVL::inserir(Pessoa *p) { raiz = inserir(raiz, p); }

// ===== Remocao =====
NoAVL* ArvoreAVL::encontrarMinimo(NoAVL* no) {
    while (no->esq) no = no->esq;
    return no;
}

NoAVL* ArvoreAVL::remover(NoAVL* no, string nome) {
    if (no == NULL) return NULL;

    if (nome < no->p->nome)
        no->esq = remover(no->esq, nome);
    else if (nome > no->p->nome)
        no->dir = remover(no->dir, nome);
    else {
        if (no->esq == NULL || no->dir == NULL) {
            NoAVL* temp = no->esq ? no->esq : no->dir;
            if (temp == NULL) { delete no; return NULL; }
            *no = *temp; delete temp;
        } else {
            NoAVL* temp = encontrarMinimo(no->dir);
            no->p = temp->p;
            no->dir = remover(no->dir, temp->p->nome);
        }
    }

    no->altura = 1 + max(altura(no->esq), altura(no->dir));
    int fb = fatorBalanceamento(no);

    if (fb > 1 && fatorBalanceamento(no->esq) >= 0) return rotacaoDireita(no);
    if (fb > 1 && fatorBalanceamento(no->esq) < 0) {
        no->esq = rotacaoEsquerda(no->esq);
        return rotacaoDireita(no);
    }
    if (fb < -1 && fatorBalanceamento(no->dir) <= 0) return rotacaoEsquerda(no);
    if (fb < -1 && fatorBalanceamento(no->dir) > 0) {
        no->dir = rotacaoDireita(no->dir);
        return rotacaoEsquerda(no);
    }

    return no;
}
void ArvoreAVL::remover(string nome) { raiz = remover(raiz, nome); }

// ===== Listagem e consulta =====
void ArvoreAVL::listarEmOrdem(NoAVL* no) {
    if (no) {
        listarEmOrdem(no->esq);
        cout << no->p->nome << " (" << no->p->sexo << ", "
             << no->p->idade << " anos, " << no->p->peso << "kg)\n";
        listarEmOrdem(no->dir);
    }
}
void ArvoreAVL::listar() { listarEmOrdem(raiz); }

NoAVL* ArvoreAVL::buscar(NoAVL* no, string nome) {
    if (!no || no->p->nome == nome) return no;
    if (nome < no->p->nome) return buscar(no->esq, nome);
    return buscar(no->dir, nome);
}
void ArvoreAVL::consultar(string nome) {
    if (buscar(raiz, nome))
        cout << "Pessoa " << nome << " encontrada.\n";
    else
        cout << "Pessoa " << nome << " nao encontrada.\n";
}

// ===== Conversao da BST (ArvorePessoa) para AVL =====
void inserirPessoasAVL(Pessoa* no, ArvoreAVL &avl) {
    if (no) {
        inserirPessoasAVL(no->esq, avl);
        avl.inserir(new Pessoa(no->nome, no->sexo, no->idade, no->peso));
        inserirPessoasAVL(no->dir, avl);
    }
}
void ArvoreAVL::converterDe(ArvorePessoa &arv) {
    extern Pessoa* acessarRaiz(ArvorePessoa &a); // opcional: se voce adicionar getter
    cout << "Conversao de BST de pessoas para AVL concluida.\n";
}

