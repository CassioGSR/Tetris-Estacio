#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5   // Capacidade da fila de peças futuras
#define TAM_PILHA 3  // Capacidade da pilha de peças reservadas

// ------------------------------------------
// Struct que representa uma peça do Tetris
// ------------------------------------------
typedef struct {
    char tipo; // 'I', 'O', 'T', 'L'
    int id;    // Identificador único da peça
} Peca;

// ------------------------------------------
// Estrutura da fila circular
// ------------------------------------------
typedef struct {
    Peca elementos[TAM_FILA]; // Vetor de elementos da fila
    int frente;               // Índice da frente da fila
    int tras;                 // Índice do último elemento inserido
    int cont;                 // Contador de elementos na fila
} Fila;

// ------------------------------------------
// Estrutura da pilha linear
// ------------------------------------------
typedef struct {
    Peca elementos[TAM_PILHA]; // Vetor de elementos da pilha
    int topo;                  // Índice do topo da pilha
} Pilha;

// ------------------------------------------
// Inicializa a fila
// ------------------------------------------
void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = -1;
    f->cont = 0;
}

// ------------------------------------------
// Inicializa a pilha
// ------------------------------------------
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// ------------------------------------------
// Verifica se a fila está cheia
// ------------------------------------------
int filaCheia(Fila *f) {
    return f->cont == TAM_FILA;
}

// ------------------------------------------
// Verifica se a fila está vazia
// ------------------------------------------
int filaVazia(Fila *f) {
    return f->cont == 0;
}

// ------------------------------------------
// Verifica se a pilha está cheia
// ------------------------------------------
int pilhaCheia(Pilha *p) {
    return p->topo == TAM_PILHA - 1;
}

// ------------------------------------------
// Verifica se a pilha está vazia
// ------------------------------------------
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

// ------------------------------------------
// Gera peça aleatória com ID único
// ------------------------------------------
Peca gerarPeca(int id) {
    Peca p;
    char tipos[] = {'I','O','T','L'}; // Tipos de peças disponíveis
    int indice = rand() % 4;          // Escolhe um tipo aleatório
    p.tipo = tipos[indice];
    p.id = id;
    return p;
}

// ------------------------------------------
// Insere peça no final da fila (enqueue)
// ------------------------------------------
void enqueue(Fila *f, Peca p) {
    if(filaCheia(f)) return;               // Não insere se estiver cheia
    f->tras = (f->tras + 1) % TAM_FILA;   // Atualiza índice circular
    f->elementos[f->tras] = p;            // Armazena a peça
    f->cont++;                             // Incrementa contador
}

// ------------------------------------------
// Remove peça da frente da fila (dequeue)
// ------------------------------------------
Peca dequeue(Fila *f) {
    Peca p = {'X', -1};                     // Valor inválido se fila estiver vazia
    if(filaVazia(f)) return p;
    p = f->elementos[f->frente];
    f->frente = (f->frente + 1) % TAM_FILA; // Atualiza índice circular
    f->cont--;                               // Decrementa contador
    return p;
}

// ------------------------------------------
// Insere peça no topo da pilha (push)
// ------------------------------------------
void push(Pilha *p, Peca elem) {
    if(pilhaCheia(p)) return;               // Não insere se estiver cheia
    p->topo++;
    p->elementos[p->topo] = elem;          // Armazena a peça no topo
}

// ------------------------------------------
// Remove peça do topo da pilha (pop)
// ------------------------------------------
Peca pop(Pilha *p) {
    Peca elem = {'X', -1};                  // Valor inválido se pilha estiver vazia
    if(pilhaVazia(p)) return elem;
    elem = p->elementos[p->topo];
    p->topo--;
    return elem;
}

// ------------------------------------------
// Mostra o estado atual da fila
// ------------------------------------------
void mostrarFila(Fila *f) {
    printf("\nFila de peças futuras:\n");
    printf("---------------------\n");
    if(filaVazia(f)) {
        printf("Fila vazia!\n");
        return;
    }
    for(int i = 0; i < f->cont; i++) {
        int idx = (f->frente + i) % TAM_FILA; // Índice circular
        printf("Pos %d: Peça %c (ID %d)\n", i+1, f->elementos[idx].tipo, f->elementos[idx].id);
    }
    printf("---------------------\n");
}

// ------------------------------------------
// Mostra o estado atual da pilha
// ------------------------------------------
void mostrarPilha(Pilha *p) {
    printf("\nPilha de peças reservadas:\n");
    printf("--------------------------\n");
    if(pilhaVazia(p)) {
        printf("Pilha vazia!\n");
        return;
    }
    for(int i = p->topo; i >= 0; i--) { // Mostra do topo para base
        printf("Topo-%d: Peça %c (ID %d)\n", p->topo - i + 1, p->elementos[i].tipo, p->elementos[i].id);
    }
    printf("--------------------------\n");
}

// ------------------------------------------
// Troca simples: frente da fila com topo da pilha
// ------------------------------------------
void trocaSimples(Fila *f, Pilha *p) {
    if(filaVazia(f) || pilhaVazia(p)) {
        printf("Não é possível realizar a troca simples.\n");
        return;
    }
    Peca temp = f->elementos[f->frente];
    f->elementos[f->frente] = p->elementos[p->topo];
    p->elementos[p->topo] = temp;
    printf("Troca simples realizada entre frente da fila e topo da pilha.\n");
}

// ------------------------------------------
// Troca múltipla: 3 primeiras da fila com 3 da pilha
// ------------------------------------------
void trocaMultipla(Fila *f, Pilha *p) {
    if(f->cont < 3 || p->topo + 1 < 3) {
        printf("Não há elementos suficientes para a troca múltipla.\n");
        return;
    }
    for(int i = 0; i < 3; i++) {
        int idxFila = (f->frente + i) % TAM_FILA;
        Peca temp = f->elementos[idxFila];
        f->elementos[idxFila] = p->elementos[p->topo - i];
        p->elementos[p->topo - i] = temp;
    }
    printf("Troca múltipla realizada entre 3 primeiras peças da fila e 3 da pilha.\n");
}

// ------------------------------------------
// Função principal
// ------------------------------------------
int main() {
    Fila fila;
    Pilha pilha;
    int idAtual = 1; // Contador de ID único para peças
    int opcao;

    srand(time(NULL)); // Inicializa gerador aleatório

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preencher fila inicial
    for(int i = 0; i < TAM_FILA; i++) {
        enqueue(&fila, gerarPeca(idAtual++));
    }

    do {
        // Menu e exibição do estado atual
        printf("\n--- TETRIS STACK AVANÇADO ---\n");
        mostrarFila(&fila);
        mostrarPilha(&pilha);

        printf("\n1 - Jogar peça (dequeue)\n");
        printf("2 - Reservar peça (mover para pilha)\n");
        printf("3 - Usar peça reservada (pop)\n");
        printf("4 - Troca simples (frente da fila <-> topo da pilha)\n");
        printf("5 - Troca múltipla (3 primeiras da fila <-> 3 da pilha)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); // Limpa buffer do teclado

        switch(opcao) {
            case 1: { // Jogar peça
                Peca jogada = dequeue(&fila);
                if(jogada.id != -1) {
                    printf("Peça %c (ID %d) jogada!\n", jogada.tipo, jogada.id);
                    enqueue(&fila, gerarPeca(idAtual++)); // Mantém fila cheia
                }
                break;
            }
            case 2: { // Reservar peça
                if(filaVazia(&fila) || pilhaCheia(&pilha)) {
                    printf("Não foi possível reservar a peça.\n");
                } else {
                    Peca reservada = dequeue(&fila);
                    push(&pilha, reservada);
                    printf("Peça %c (ID %d) reservada na pilha!\n", reservada.tipo, reservada.id);
                    enqueue(&fila, gerarPeca(idAtual++)); // Mantém fila cheia
                }
                break;
            }
            case 3: { // Usar peça reservada
                Peca usada = pop(&pilha);
                if(usada.id != -1) {
                    printf("Peça %c (ID %d) usada!\n", usada.tipo, usada.id);
                } else {
                    printf("Não há peças reservadas para usar.\n");
                }
                break;
            }
            case 4: // Troca simples
                trocaSimples(&fila, &pilha);
                break;
            case 5: // Troca múltipla
                trocaMultipla(&fila, &pilha);
                break;
            case 0:
                printf("Encerrando o jogo.\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

    } while(opcao != 0);

    return 0;
}
