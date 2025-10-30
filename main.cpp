#include <iostream>
#include "ArvoreInt.h"
#include "ArvorePessoa.h"
#include "ArvoreAVL.h"
#include "Grafo.h"
#include <locale.h>

using namespace std;

void menuItemB(ArvorePessoa &arvP) {
    cout << "\n>>> Convertendo a arvore de pessoas em AVL...\n";
    ArvoreAVL avl;
    avl.converterDe(arvP);

    int opcaoB;
    do {
        cout << "\n===== ITEM B - ARVORE AVL (a partir da arvore de pessoas) =====\n";
        cout << "1. Listar AVL\n";
        cout << "2. Inserir pessoa\n";
        cout << "3. Remover pessoa\n";
        cout << "4. Consultar pessoa\n";
        cout << "0. Voltar ao menu do Item A\n";
        cout << "Escolha: ";
        cin >> opcaoB;

        switch (opcaoB) {
            case 1:
                avl.listar();
                break;
            case 2: {
                string nome;
                char sexo;
                int idade;
                float peso;
                cout << "Nome: ";
                cin >> nome;
                cout << "Sexo (M/F): ";
                cin >> sexo;
                cout << "Idade: ";
                cin >> idade;
                cout << "Peso: ";
                cin >> peso;
                avl.inserir(new Pessoa(nome, sexo, idade, peso));
                break;
            }
            case 3: {
                string nome;
                cout << "Nome da pessoa a remover: ";
                cin >> nome;
                avl.remover(nome);
                break;
            }
            case 4: {
                string nome;
                cout << "Nome da pessoa para consultar: ";
                cin >> nome;
                avl.consultar(nome);
                break;
            }
            case 0:
                cout << "Retornando ao menu do Item A...\n";
                break;
            default:
                cout << "Opcao invalida. Tente novamente.\n";
        }

        system("pause");
        system("cls");

    } while (opcaoB != 0);
}

void menuItemA() {
    ArvoreInt arvInt;
    ArvorePessoa arvP;
    int opcaoA;

    do {
        cout << "\n===== ITEM A - ARVORE BINARIA DE BUSCA =====\n";
        cout << "1. Inserir valor inteiro\n";
        cout << "2. Remover valor\n";
        cout << "3. Listar arvore de inteiros\n";
        cout << "4. Mostrar maior valor\n";
        cout << "5. Verificar se arvore e cheia\n";
        cout << "6. Inserir pessoa\n";
        cout << "7. Listar pessoas\n";
        cout << "8. Gerar listas por sexo\n";
        cout << "9. Converter arvore de pessoas em AVL (Item B)\n";
        cout << "0. Voltar ao menu principal\n";
        cout << "Escolha: ";
        cin >> opcaoA;

        switch (opcaoA) {
            case 1: {
                int val;
                cout << "Digite o valor: ";
                cin >> val;
                arvInt.inserir(val);
                break;
            }
            case 2: {
                int val;
                cout << "Digite o valor a remover: ";
                cin >> val;
                arvInt.remover(val);
                break;
            }
            case 3:
                cout << "Arvore em ordem: ";
                arvInt.listar();
                break;
            case 4:
                cout << "Maior valor: " << arvInt.buscarMaiorValor() << endl;
                break;
            case 5:
                cout << (arvInt.verificarCheia()
                    ? "A arvore e cheia.\n"
                    : "A arvore NAO e cheia.\n");
                break;
            case 6: {
                string nome;
                char sexo;
                int idade;
                float peso;
                cout << "Nome: ";
                cin >> nome;
                cout << "Sexo (M/F): ";
                cin >> sexo;
                cout << "Idade: ";
                cin >> idade;
                cout << "Peso: ";
                cin >> peso;
                arvP.inserir(nome, sexo, idade, peso);
                break;
            }
            case 7:
                arvP.listar();
                break;
            case 8:
                arvP.gerarListas();
                break;
            case 9:
                menuItemB(arvP);  // chama o menu do Item B separado
                break;
            case 0:
                cout << "Retornando ao menu principal...\n";
                break;
            default:
                cout << "Opcao invalida. Tente novamente.\n";
        }

        system("pause");
        system("cls");

    } while (opcaoA != 0);
}

/*
    ===========================================================
    MENU – ITEM C
    ===========================================================
    Opcoes que permitem testar cada funcao pedida no PDF:
    - Questao 1 opcoes 1 a 7
    - Questao 2 opcao 8 (Floyd–Warshall)
*/

void menuItemC() {
    Graph g;
    int opc;

    do {
        cout << "\n===== ITEM C - GRAFOS =====\n";
        cout << "1. Criar grafo vazio\n";
        cout << "2. Inserir aresta\n";
        cout << "3. Remover aresta\n";
        cout << "4. Listar arestas\n";
        cout << "5. Mostrar matriz de adjacencia\n";
        cout << "6. Mostrar graus dos vertices\n";
        cout << "7. Carregar grafo de arquivo (.txt)\n";
        cout << "8. Executar algoritmo de Floyd–Warshall\n";
        cout << "0. Voltar ao menu principal\n";
        cout << "Escolha: ";
        cin >> opc;

        switch (opc) {
            case 1: {
                int n;
                cout << "Número de vértices: ";
                cin >> n;
                g.criar(n);
                break;
            }
            case 2: {
                int o, d, p;
                cout << "Origem: "; cin >> o;
                cout << "Destino: "; cin >> d;
                cout << "Peso: "; cin >> p;
                g.inserirAresta(o, d, p);
                break;
            }
            case 3: {
                int o, d;
                cout << "Origem: "; cin >> o;
                cout << "Destino: "; cin >> d;
                g.removerAresta(o, d);
                break;
            }
            case 4: g.listar(); break;
            case 5: g.mostrarMatriz(); break;
            case 6: g.mostrarGraus(); break;
            case 7: {
                string nome;
                cout << "Nome do arquivo (.txt): ";
                cin >> nome;
                g.carregarDeArquivo(nome);
                g.mostrarMatriz();
                break;
            }
            case 8: g.floydWarshall(); break;
            case 0: cout << "Voltando...\n"; break;
            default: cout << "Opção inválida!\n";
        }
        system("pause");
        system("cls");
    } while (opc != 0);
}



int main() {
		setlocale(LC_ALL, "Portuguese");
    int opcaoPrincipal;

    do {
        cout << "\n========== MENU PRINCIPAL ==========\n";
        cout << "1. Item A - Arvore Binaria de Busca\n";
        cout << "2. Item C - Grafos\n";
        cout << "0. Sair\n";
        cout << "Escolha: ";
        cin >> opcaoPrincipal;

        switch (opcaoPrincipal) {
            case 1:
                menuItemA();
                break;
            case 2:
			    menuItemC();
			    break;
            case 0:
                cout << "Encerrando o programa...\n";
                break;
            default:
                cout << "Opcao invalida. Tente novamente.\n";
        }
	system("cls");
    } while (opcaoPrincipal != 0);

    return 0;
}

