#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// --- Definição das Estruturas de Dados ---

// Estrutura para representar uma peça
typedef struct {
    char nome; // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;    // Identificador único de criação
} Peca;

// Constantes para os tamanhos das estruturas
#define MAX_FILA 5
#define MAX_PILHA 3

// Variável global para gerar IDs únicos para as peças
int id_contador = 0;

// Estrutura da Fila Circular de Peças
typedef struct {
    Peca itens[MAX_FILA];
    int frente; // Índice do primeiro elemento
    int tras;   // Índice onde o próximo elemento será inserido
    int tamanho; // Número atual de elementos na fila
} FilaCircular;

// Estrutura da Pilha de Peças Reservadas
typedef struct {
    Peca itens[MAX_PILHA];
    int topo; // Índice do topo (último elemento inserido)
} Pilha;

// --- Funções de Manipulação da Peça ---

/**
 * @brief Gera uma nova peça com ID único e tipo aleatório.
 * @return Uma nova estrutura Peca.
 */
Peca gerarPeca() {
    Peca nova_peca;
    char tipos[] = {'I', 'O', 'T', 'L'}; // Tipos possíveis de peças
    int indice_aleatorio = rand() % 4;   // Gera um índice de 0 a 3

    nova_peca.nome = tipos[indice_aleatorio];
    nova_peca.id = id_contador++; // Atribui e incrementa o contador
    return nova_peca;
}

// --- Funções da Fila Circular ---

/**
 * @brief Inicializa a fila circular.
 * @param f Ponteiro para a FilaCircular a ser inicializada.
 */
void inicializarFila(FilaCircular *f) {
    f->frente = 0;
    f->tras = 0;
    f->tamanho = 0;
    // Inicializa as 5 peças da fila conforme requisito
    for (int i = 0; i < MAX_FILA; i++) {
        f->itens[i] = gerarPeca();
        f->tamanho++;
        f->tras = (f->tras + 1) % MAX_FILA;
    }
}

/**
 * @brief Verifica se a fila está vazia.
 * @param f Ponteiro para a FilaCircular.
 * @return true se vazia, false caso contrário.
 */
bool filaVazia(FilaCircular *f) {
    return f->tamanho == 0;
}

/**
 * @brief Verifica se a fila está cheia.
 * @param f Ponteiro para a FilaCircular.
 * @return true se cheia, false caso contrário.
 */
bool filaCheia(FilaCircular *f) {
    return f->tamanho == MAX_FILA;
}

/**
 * @brief Insere uma peça na fila (enqueue).
 * @param f Ponteiro para a FilaCircular.
 * @param peca A Peca a ser inserida.
 * @return true se a inserção for bem-sucedida, false se a fila estiver cheia.
 */
bool enfileirar(FilaCircular *f, Peca peca) {
    if (filaCheia(f)) {
        return false;
    }
    f->itens[f->tras] = peca;
    f->tras = (f->tras + 1) % MAX_FILA; // Move o índice 'tras' de forma circular
    f->tamanho++;
    return true;
}

/**
 * @brief Remove uma peça da frente da fila (dequeue).
 * @param f Ponteiro para a FilaCircular.
 * @param peca Ponteiro onde a peça removida será armazenada.
 * @return true se a remoção for bem-sucedida, false se a fila estiver vazia.
 */
bool desenfileirar(FilaCircular *f, Peca *peca) {
    if (filaVazia(f)) {
        return false;
    }
    *peca = f->itens[f->frente];
    f->frente = (f->frente + 1) % MAX_FILA; // Move o índice 'frente' de forma circular
    f->tamanho--;

    // Requisito: Gerar nova peça para manter a fila cheia (se possível)
    enfileirar(f, gerarPeca());
    
    return true;
}

/**
 * @brief Retorna a peça da frente da fila sem removê-la.
 * @param f Ponteiro para a FilaCircular.
 * @param peca Ponteiro onde a peça será armazenada.
 * @return true se a operação for bem-sucedida, false se a fila estiver vazia.
 */
bool frenteFila(FilaCircular *f, Peca *peca) {
    if (filaVazia(f)) {
        return false;
    }
    *peca = f->itens[f->frente];
    return true;
}

// --- Funções da Pilha ---

/**
 * @brief Inicializa a pilha.
 * @param p Ponteiro para a Pilha a ser inicializada.
 */
void inicializarPilha(Pilha *p) {
    p->topo = -1; // -1 indica que a pilha está vazia
}

/**
 * @brief Verifica se a pilha está vazia.
 * @param p Ponteiro para a Pilha.
 * @return true se vazia, false caso contrário.
 */
bool pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

/**
 * @brief Verifica se a pilha está cheia.
 * @param p Ponteiro para a Pilha.
 * @return true se cheia, false caso contrário.
 */
bool pilhaCheia(Pilha *p) {
    return p->topo == MAX_PILHA - 1;
}

/**
 * @brief Insere uma peça no topo da pilha (push).
 * @param p Ponteiro para a Pilha.
 * @param peca A Peca a ser inserida.
 * @return true se a inserção for bem-sucedida, false se a pilha estiver cheia.
 */
bool empilhar(Pilha *p, Peca peca) {
    if (pilhaCheia(p)) {
        return false;
    }
    p->itens[++p->topo] = peca;
    return true;
}

/**
 * @brief Remove e retorna a peça do topo da pilha (pop).
 * @param p Ponteiro para a Pilha.
 * @param peca Ponteiro onde a peça removida será armazenada.
 * @return true se a remoção for bem-sucedida, false se a pilha estiver vazia.
 */
bool desempilhar(Pilha *p, Peca *peca) {
    if (pilhaVazia(p)) {
        return false;
    }
    *peca = p->itens[p->topo--];
    return true;
}

/**
 * @brief Retorna a peça do topo da pilha sem removê-la.
 * @param p Ponteiro para a Pilha.
 * @param peca Ponteiro onde a peça será armazenada.
 * @return true se a operação for bem-sucedida, false se a pilha estiver vazia.
 */
bool topoPilha(Pilha *p, Peca *peca) {
    if (pilhaVazia(p)) {
        return false;
    }
    *peca = p->itens[p->topo];
    return true;
}

// --- Funções de Ação Estratégica ---

/**
 * @brief 1. Joga uma peça: remove a peça da frente da fila.
 */
void acaoJogarPeca(FilaCircular *f) {
    Peca peca_jogada;
    if (desenfileirar(f, &peca_jogada)) {
        printf("\nAção: Peça jogada/removida da fila: **[%c %d]**\n", peca_jogada.nome, peca_jogada.id);
        printf(" -> Uma nova peça **[%c %d]** foi gerada e inserida no final da fila.\n", f->itens[(f->tras - 1 + MAX_FILA) % MAX_FILA].nome, f->itens[(f->tras - 1 + MAX_FILA) % MAX_FILA].id);
    } else {
        printf("\nErro: A fila de peças está vazia!\n");
    }
}

/**
 * @brief 2. Reserva uma peça: move a peça da frente da fila para o topo da pilha.
 */
void acaoReservarPeca(FilaCircular *f, Pilha *p) {
    Peca peca_reservar;
    if (filaVazia(f)) {
        printf("\nErro: A fila de peças está vazia! Nenhuma peça para reservar.\n");
        return;
    }
    if (pilhaCheia(p)) {
        printf("\nErro: A pilha de reserva está cheia! Remova uma peça reservada antes.\n");
        return;
    }

    // Pega a peça da frente da fila (sem remover por enquanto)
    frenteFila(f, &peca_reservar);

    // Tenta empilhar
    if (empilhar(p, peca_reservar)) {
        // Se empilhou, remove da fila (desenfileirar sem gerar nova peça)
        Peca peca_removida_fila;
        // Desenfileirar sem gerar nova peça (para não inflacionar o id_contador)
        peca_removida_fila = f->itens[f->frente];
        f->frente = (f->frente + 1) % MAX_FILA;
        f->tamanho--;

        // Requisito: Gerar nova peça para manter a fila cheia (se possível)
        enfileirar(f, gerarPeca());

        printf("\nAção: Peça da fila **[%c %d]** movida para a pilha de reserva.\n", peca_reservar.nome, peca_reservar.id);
        printf(" -> Uma nova peça **[%c %d]** foi gerada e inserida no final da fila.\n", f->itens[(f->tras - 1 + MAX_FILA) % MAX_FILA].nome, f->itens[(f->tras - 1 + MAX_FILA) % MAX_FILA].id);
    } else {
        // Este caso não deve ocorrer se a checagem inicial estiver correta
        printf("\nErro desconhecido ao reservar peça.\n");
    }
}

/**
 * @brief 3. Usar uma peça reservada: remove a peça do topo da pilha.
 */
void acaoUsarPecaReservada(Pilha *p) {
    Peca peca_usada;
    if (desempilhar(p, &peca_usada)) {
        printf("\nAção: Peça reservada usada/removida da pilha: **[%c %d]**\n", peca_usada.nome, peca_usada.id);
    } else {
        printf("\nErro: A pilha de reserva está vazia! Nenhuma peça para usar.\n");
    }
}

/**
 * @brief 4. Trocar peça atual: substitui a peça da frente da fila com o topo da pilha.
 */
void acaoTrocarPecaAtual(FilaCircular *f, Pilha *p) {
    Peca peca_fila, peca_pilha;

    if (filaVazia(f)) {
        printf("\nErro: A fila de peças está vazia! Não há peça para trocar.\n");
        return;
    }
    if (pilhaVazia(p)) {
        printf("\nErro: A pilha de reserva está vazia! Não há peça para troca.\n");
        return;
    }

    // 1. Obtém as peças (topo da pilha, frente da fila)
    topoPilha(p, &peca_pilha);
    frenteFila(f, &peca_fila);

    // 2. Realiza a troca:
    // A. Peça da FILA vai para o TOPO da PILHA
    p->itens[p->topo] = peca_fila;
    
    // B. Peça da PILHA vai para a FRENTE da FILA
    f->itens[f->frente] = peca_pilha;

    printf("\nAção: Troca realizada! Peça da fila **[%c %d]** trocada com a peça da pilha **[%c %d]**.\n", peca_fila.nome, peca_fila.id, peca_pilha.nome, peca_pilha.id);
}

/**
 * @brief 5. Troca múltipla: alterna as três primeiras peças da fila com as três peças da pilha.
 */
void acaoTrocaMultipla(FilaCircular *f, Pilha *p) {
    if (f->tamanho < MAX_PILHA) { // Precisa de 3 peças na fila (MAX_PILHA é 3)
        printf("\nErro: A fila precisa de pelo menos %d peças para realizar a troca múltipla (tamanho atual: %d).\n", MAX_PILHA, f->tamanho);
        return;
    }
    if (p->topo < MAX_PILHA - 1) { // Precisa de 3 peças na pilha
        printf("\nErro: A pilha precisa de %d peças para realizar a troca múltipla (tamanho atual: %d).\n", MAX_PILHA, p->topo + 1);
        return;
    }

    // A. Troca os 3 elementos da FILA (a partir de 'frente') com os 3 elementos da PILHA (do topo para baixo)
    Peca temp_peca;
    int indice_fila;
    
    printf("\nAção: Troca múltipla realizada entre os %d primeiros da fila e os %d da pilha.\n", MAX_PILHA, MAX_PILHA);

    // O loop faz 3 iterações para trocar os 3 elementos
    for (int i = 0; i < MAX_PILHA; i++) {
        // Índice circular da fila para o i-ésimo elemento a partir da frente
        indice_fila = (f->frente + i) % MAX_FILA;

        // O índice da pilha para o i-ésimo elemento do topo para baixo é (p->topo - i)
        
        // 1. Salva a peça da fila em temp
        temp_peca = f->itens[indice_fila];

        // 2. Coloca a peça da pilha na fila
        f->itens[indice_fila] = p->itens[p->topo - i];

        // 3. Coloca a peça da fila (salva em temp) na pilha
        p->itens[p->topo - i] = temp_peca;
    }
}

// --- Funções de Visualização ---

/**
 * @brief Exibe o estado atual da fila e da pilha.
 * @param f Ponteiro para a FilaCircular.
 * @param p Ponteiro para a Pilha.
 */
void visualizarEstado(FilaCircular *f, Pilha *p) {
    // Requisito de usabilidade e separação visual
    printf("\n"
           "==========================================================\n"
           "## 📊 Estado Atual do Gerenciador de Peças\n"
           "----------------------------------------------------------\n");

    // 1. Exibir a Fila de Peças
    printf("➡️ Fila de peças (Frente -> Trás, Tamanho: %d/%d): ", f->tamanho, MAX_FILA);
    if (filaVazia(f)) {
        printf("[Vazia]\n");
    } else {
        int i = f->frente;
        for (int count = 0; count < f->tamanho; count++) {
            printf("[%c %d]", f->itens[i].nome, f->itens[i].id);
            i = (i + 1) % MAX_FILA; // Circularmente para o próximo
            if (count < f->tamanho - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }

    // 2. Exibir a Pilha de Reserva
    printf("⬆️ Pilha de reserva (Topo -> Base, Tamanho: %d/%d): ", p->topo + 1, MAX_PILHA);
    if (pilhaVazia(p)) {
        printf("[Vazia]\n");
    } else {
        // Exibe do topo (p->topo) até a base (0)
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d]", p->itens[i].nome, p->itens[i].id);
            if (i > 0) {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("==========================================================\n");
}

/**
 * @brief Exibe o menu de opções.
 */
void exibirMenu() {
    printf("\n");
    printf("## ⚙️ Opções Disponíveis\n");
    printf("| Código | Ação |\n");
    printf("|---|---|\n");
    printf("| **1** | Jogar peça da frente da fila (Dequeue + Enqueue)\n");
    printf("| **2** | Enviar peça da fila para a pilha de reserva (Fila -> Pilha)\n");
    printf("| **3** | Usar peça da pilha de reserva (Pop)\n");
    printf("| **4** | Trocar peça da frente da fila com o topo da pilha (Swap)\n");
    printf("| **5** | Trocar os %d primeiros da fila com as %d peças da pilha (Troca Múltipla)\n", MAX_PILHA, MAX_PILHA);
    printf("| **0** | **Sair**\n");
    printf("----------------------------------------------------------\n");
    printf("Opção escolhida: ");
}

// --- Função Principal ---

int main() {
    // Inicializa o gerador de números aleatórios para o tipo de peça
    srand(time(NULL));

    // Declaração das estruturas
    FilaCircular fila_pecas;
    Pilha pilha_reserva;
    int opcao;

    // Inicialização das estruturas
    inicializarFila(&fila_pecas);
    inicializarPilha(&pilha_reserva);

    printf("### 🧩 Gerenciador de Peças (Fila Circular: %d, Pilha: %d) ###\n", MAX_FILA, MAX_PILHA);

    do {
        visualizarEstado(&fila_pecas, &pilha_reserva);
        exibirMenu();

        if (scanf("%d", &opcao) != 1) {
            // Lidar com entrada não numérica
            while (getchar() != '\n'); // Limpar o buffer
            opcao = -1; // Opção inválida
        }

        switch (opcao) {
            case 1:
                acaoJogarPeca(&fila_pecas);
                break;
            case 2:
                acaoReservarPeca(&fila_pecas, &pilha_reserva);
                break;
            case 3:
                acaoUsarPecaReservada(&pilha_reserva);
                break;
            case 4:
                acaoTrocarPecaAtual(&fila_pecas, &pilha_reserva);
                break;
            case 5:
                acaoTrocaMultipla(&fila_pecas, &pilha_reserva);
                break;
            case 0:
                printf("\nEncerrando o Gerenciador de Peças. Até a próxima!\n");
                break;
            default:
                printf("\n⚠️ Opção inválida. Por favor, escolha uma opção de 0 a 5.\n");
                break;
        }
        
    } while (opcao != 0);

    return 0;
}