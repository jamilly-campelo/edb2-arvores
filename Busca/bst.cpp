#include <iostream>

using namespace std;

class No {
public:
    int chave;
    No* pai;
    No* esquerda;
    No* direita;

    No(int c) : chave(c), pai(nullptr), esquerda(nullptr), direita(nullptr) {}
};

// Percurso em ordem (para exibição)
void emOrdem(const No* raiz) {
    if (!raiz) return;
	emOrdem(raiz->esquerda);
    cout << raiz->chave << " ";
    emOrdem(raiz->direita);
}

// Encontra o nó com a menor chave em uma subárvore
No* encontrarMinimo(No* raiz) {
    No* atual = raiz;
    while (atual && atual->esquerda)
        atual = atual->esquerda;
    return atual;
}

// Encontra o nó com a maior chave em uma subárvore
No* encontrarMaximo(No* raiz) {
	No* atual = raiz;
    while (atual && atual->direita)
        atual = atual->direita;
    return atual;

    // if (raiz->direita == nullptr) return raiz;
    // return encontrarMaximo(raiz->direita);
}

No* sucessor(No* raiz) {
	if (!raiz->direita) return nullptr;
    return encontrarMinimo(raiz->direita);

    if (raiz->direita != nullptr) {
        return encontrarMinimo(raiz->direita);
    } else {
        No* atual = raiz;
        while (atual != nullptr && atual->chave < raiz->chave) {
            atual = atual->pai;
        }
        return atual;
    }
}

No* predecessor(No *raiz) {
	if (!raiz->esquerda) return nullptr;
    return encontrarMaximo(raiz->esquerda);
}

// Insere uma chave na árvore binária de busca
void inserir(No*& raiz, int chave) {
    if (!raiz) {
        raiz = new No(chave);
        return;
    }

    if (chave < raiz->chave) {
        inserir(raiz->esquerda, chave);
    } else if (chave > raiz->chave) {
        inserir(raiz->direita, chave);
    } else {
        // Ignora duplicatas
    }
}

// Remove uma chave da árvore binária de busca
void remover(No*& raiz, int chave) {
    if (!raiz) return;

    if (chave < raiz->chave) {
        remover(raiz->esquerda, chave);
    } else if (chave > raiz->chave) {
        remover(raiz->direita, chave);
    } else {
        // Encontrou o nó a ser removido
        if (!raiz->esquerda && !raiz->direita) {
            // Caso 1: folha
            delete raiz;
            raiz = nullptr;
        } else if (!raiz->esquerda) {
            // Caso 2a: somente filho direito
            No* tmp = raiz->direita;
            delete raiz;
            raiz = tmp;
        } else if (!raiz->direita) {
            // Caso 2b: somente filho esquerdo
            No* tmp = raiz->esquerda;
            delete raiz;
            raiz = tmp;
        } else {
            // Caso 3: dois filhos
            No* sucessor = encontrarMinimo(raiz->direita);
            raiz->chave = sucessor->chave;
            remover(raiz->direita, sucessor->chave);
        }
    }
}

// Libera toda a memória da árvore
void destruir(No*& raiz) {
    if (!raiz) return;
    destruir(raiz->esquerda);
    destruir(raiz->direita);
    delete raiz;
    raiz = nullptr;
}

// Constrói uma árvore a partir de uma lista de valores
No* construirArvore(std::initializer_list<int> chaves) {
    No* raiz = nullptr;
    for (int c : chaves)
        inserir(raiz, c);
    return raiz;
}

int main() {
    No* raiz = construirArvore({8, 3, 10, 1, 6, 14, 4, 7, 13});

    emOrdem(raiz);
    cout << "\n";

    destruir(raiz);
    return 0;
}

