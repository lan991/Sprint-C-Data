/*
 * Sistema de Gerenciamento de Fila de Atendimento - Blua/Care Plus
 * Disciplina: Estrutura de Dados
 * Aluno: [Seu Nome]
 *
 * Implementa fila (FIFO) e pilha (LIFO) com listas encadeadas
 * sem uso de bibliotecas prontas.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========================
   DEFINIÇÃO DAS ESTRUTURAS
   ======================== */

typedef struct Paciente {
    char nome[100];
    int idade;
    char motivo[200];
    char nivel[20]; // "normal" ou "emergencia"
} Paciente;

// Nó usado tanto na fila quanto na pilha
typedef struct No {
    Paciente paciente;
    struct No *prox;
} No;

// Fila (FIFO) - tem frente e fundo
typedef struct {
    No *frente;
    No *fundo;
    int tamanho;
} Fila;

// Pilha (LIFO) - só tem topo
typedef struct {
    No *topo;
    int tamanho;
} Pilha;


/* ========================
   FUNÇÕES DA FILA
   ======================== */

void iniciarFila(Fila *f) {
    f->frente = NULL;
    f->fundo = NULL;
    f->tamanho = 0;
}

int filaVazia(Fila *f) {
    return f->frente == NULL;
}

// enqueue - O(1) porque a gente mantém ponteiro pro fundo
void enqueue(Fila *f, Paciente p) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro: sem memoria!\n");
        return;
    }
    novo->paciente = p;
    novo->prox = NULL;

    if (filaVazia(f)) {
        f->frente = novo;
        f->fundo = novo;
    } else {
        f->fundo->prox = novo;
        f->fundo = novo;
    }
    f->tamanho++;
}

// dequeue - O(1) porque a gente remove sempre do começo
Paciente dequeue(Fila *f) {
    Paciente vazio = {"", 0, "", ""};
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return vazio;
    }

    No *temp = f->frente;
    Paciente p = temp->paciente;
    f->frente = f->frente->prox;

    if (f->frente == NULL)
        f->fundo = NULL;

    free(temp);
    f->tamanho--;
    return p;
}

// peek na fila - só olha quem é o próximo sem tirar
Paciente peekFila(Fila *f) {
    Paciente vazio = {"", 0, "", ""};
    if (filaVazia(f)) return vazio;
    return f->frente->paciente;
}


/* ========================
   FUNÇÕES DA PILHA
   ======================== */

void iniciarPilha(Pilha *p) {
    p->topo = NULL;
    p->tamanho = 0;
}

int pilhaVazia(Pilha *p) {
    return p->topo == NULL;
}

// push - O(1), insere sempre no topo
void push(Pilha *p, Paciente pac) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro: sem memoria!\n");
        return;
    }
    novo->paciente = pac;
    novo->prox = p->topo;
    p->topo = novo;
    p->tamanho++;
}

// pop - O(1), remove do topo
Paciente pop(Pilha *p) {
    Paciente vazio = {"", 0, "", ""};
    if (pilhaVazia(p)) {
        printf("Pilha vazia!\n");
        return vazio;
    }

    No *temp = p->topo;
    Paciente pac = temp->paciente;
    p->topo = p->topo->prox;
    free(temp);
    p->tamanho--;
    return pac;
}

// peek na pilha - vê o topo sem remover
Paciente peekPilha(Pilha *p) {
    Paciente vazio = {"", 0, "", ""};
    if (pilhaVazia(p)) return vazio;
    return p->topo->paciente;
}


/* ========================
   FUNÇÕES AUXILIARES
   ======================== */

void imprimirPaciente(Paciente p) {
    printf("  Nome   : %s\n", p.nome);
    printf("  Idade  : %d anos\n", p.idade);
    printf("  Motivo : %s\n", p.motivo);
    printf("  Nivel  : %s\n", p.nivel);
}

void exibirFila(Fila *f, char *titulo) {
    printf("\n--- %s (%d paciente(s)) ---\n", titulo, f->tamanho);
    if (filaVazia(f)) {
        printf("  (nenhum paciente na fila)\n");
        return;
    }

    No *atual = f->frente;
    int pos = 1;
    while (atual != NULL) {
        printf("\n  [%d]\n", pos);
        imprimirPaciente(atual->paciente);
        atual = atual->prox;
        pos++;
    }
}

void exibirHistorico(Pilha *hist) {
    printf("\n--- HISTORICO DE ATENDIMENTOS (%d registro(s)) ---\n", hist->tamanho);
    if (pilhaVazia(hist)) {
        printf("  (nenhum atendimento registrado)\n");
        return;
    }

    No *atual = hist->topo;
    int pos = 1;
    while (atual != NULL) {
        printf("\n  [%d] (mais recente primeiro)\n", pos);
        imprimirPaciente(atual->paciente);
        atual = atual->prox;
        pos++;
    }
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

Paciente lerPaciente(char *nivel) {
    Paciente p;
    strcpy(p.nivel, nivel);

    printf("  Nome do paciente: ");
    fgets(p.nome, sizeof(p.nome), stdin);
    p.nome[strcspn(p.nome, "\n")] = '\0'; // tira o \n

    printf("  Idade: ");
    scanf("%d", &p.idade);
    limparBuffer();

    printf("  Motivo da consulta: ");
    fgets(p.motivo, sizeof(p.motivo), stdin);
    p.motivo[strcspn(p.motivo, "\n")] = '\0';

    return p;
}

void separador() {
    printf("\n========================================\n");
}

void cabecalho() {
    separador();
    printf("   SISTEMA DE FILA - BLUA / CARE PLUS\n");
    separador();
}


/* ========================
   LÓGICA PRINCIPAL
   ======================== */

/*
 * Atender próximo paciente:
 * Emergência sempre tem prioridade sobre a fila normal.
 * Quem foi atendido vai pro histórico (pilha).
 */
void atenderProximo(Fila *filaEmergencia, Fila *filaNormal, Pilha *historico) {
    Paciente pacienteAtual;

    if (!filaVazia(filaEmergencia)) {
        pacienteAtual = dequeue(filaEmergencia);
        printf("\n[EMERGENCIA] Atendendo paciente prioritario:\n");
    } else if (!filaVazia(filaNormal)) {
        pacienteAtual = dequeue(filaNormal);
        printf("\n[NORMAL] Atendendo proximo paciente:\n");
    } else {
        printf("\nNenhum paciente aguardando no momento.\n");
        return;
    }

    imprimirPaciente(pacienteAtual);
    push(historico, pacienteAtual);
    printf("\nAtendimento registrado no historico.\n");
}


/* ========================
   MENU PRINCIPAL
   ======================== */

void exibirMenu() {
    printf("\n--- MENU ---\n");
    printf("1 - Adicionar paciente normal\n");
    printf("2 - Adicionar emergencia\n");
    printf("3 - Atender proximo paciente\n");
    printf("4 - Mostrar filas\n");
    printf("5 - Mostrar historico\n");
    printf("6 - Cancelar ultimo paciente (normal)\n");
    printf("7 - Desfazer cancelamento\n");
    printf("0 - Sair\n");
    printf("Opcao: ");
}


/* ========================
   CENÁRIOS DE DEMONSTRAÇÃO
   ======================== */

/*
 * Esses cenários são só pra mostrar o funcionamento do sistema.
 * Simula situações reais que poderiam acontecer na plataforma.
 */
void cenario1_filaNormal(Fila *filaNormal, Pilha *historico) {
    printf("\n\n=== CENARIO 1: Chegada de pacientes normais e atendimento ===\n");

    Paciente p1 = {"Carlos Souza", 35, "Dor de cabeca frequente", "normal"};
    Paciente p2 = {"Mariana Lima", 28, "Consulta de rotina", "normal"};
    Paciente p3 = {"Roberto Alves", 52, "Pressao alta", "normal"};

    enqueue(filaNormal, p1);
    printf("-> Carlos entrou na fila normal\n");
    enqueue(filaNormal, p2);
    printf("-> Mariana entrou na fila normal\n");
    enqueue(filaNormal, p3);
    printf("-> Roberto entrou na fila normal\n");

    printf("\nProximo a ser atendido: %s\n", peekFila(filaNormal).nome);

    Fila filaEmergenciaTemp;
    iniciarFila(&filaEmergenciaTemp);

    printf("\nAtendendo...\n");
    atenderProximo(&filaEmergenciaTemp, filaNormal, historico);
    atenderProximo(&filaEmergenciaTemp, filaNormal, historico);
}

void cenario2_emergencia(Fila *filaNormal, Fila *filaEmergencia, Pilha *historico) {
    printf("\n\n=== CENARIO 2: Emergencia chega e fura a fila ===\n");

    // tem alguém na fila normal esperando
    Paciente pNormal = {"Ana Paula", 45, "Dor nas costas", "normal"};
    enqueue(filaNormal, pNormal);
    printf("-> Ana Paula entrou na fila normal\n");

    Paciente pEmerg = {"Joao Pedro", 67, "Dor no peito intensa", "emergencia"};
    enqueue(filaEmergencia, pEmerg);
    printf("-> EMERGENCIA: Joao Pedro entrou com prioridade!\n");

    printf("\nAtendendo o proximo (emergencia tem prioridade):\n");
    atenderProximo(filaEmergencia, filaNormal, historico);

    printf("\nAgora atende o normal:\n");
    atenderProximo(filaEmergencia, filaNormal, historico);
}

void cenario3_cancelamento(Fila *filaNormal, Pilha *cancelados) {
    printf("\n\n=== CENARIO 3: Cancelamento e desfazer ===\n");

    Paciente p1 = {"Fernanda Costa", 30, "Alergias", "normal"};
    Paciente p2 = {"Lucas Mendes", 22, "Febre persistente", "normal"};

    enqueue(filaNormal, p1);
    printf("-> Fernanda entrou na fila\n");
    enqueue(filaNormal, p2);
    printf("-> Lucas entrou na fila\n");

    // simula cancelamento do fundo... aqui vou simplificar cancelando o próximo
    printf("\nCancelando o proximo paciente da fila normal...\n");
    Paciente cancelado = dequeue(filaNormal);
    push(cancelados, cancelado);
    printf("Cancelado: %s\n", cancelado.nome);

    printf("\nDesfazendo cancelamento...\n");
    // pega da pilha de cancelados e volta pra fila
    // nota: volta pro inicio, que é o comportamento mais simples de implementar
    Paciente recuperado = pop(cancelados);
    // pra colocar na frente, a gente faz um enqueue numa fila temporária
    // depois transfere os outros pra tras
    No *temp = filaNormal->frente;
    Fila novaFila;
    iniciarFila(&novaFila);
    enqueue(&novaFila, recuperado);
    while (temp != NULL) {
        enqueue(&novaFila, temp->paciente);
        temp = temp->prox;
    }
    // libera a fila antiga
    while (!filaVazia(filaNormal)) {
        dequeue(filaNormal);
    }
    // copia a nova
    temp = novaFila.frente;
    while (temp != NULL) {
        enqueue(filaNormal, temp->paciente);
        temp = temp->prox;
    }
    // libera temp
    while (!filaVazia(&novaFila)) {
        dequeue(&novaFila);
    }

    printf("Paciente %s voltou para a fila!\n", recuperado.nome);
    printf("Fila normal agora tem %d paciente(s)\n", filaNormal->tamanho);
}


/* ========================
   MAIN
   ======================== */

int main() {
    Fila filaNormal, filaEmergencia;
    Pilha historico, cancelados;

    iniciarFila(&filaNormal);
    iniciarFila(&filaEmergencia);
    iniciarPilha(&historico);
    iniciarPilha(&cancelados);

    cabecalho();
    printf("\nBem-vindo ao sistema de filas da plataforma Blua/Care Plus!\n");

    // Roda os 3 cenários primeiro pra demonstrar funcionamento
    printf("\n>>> Executando cenarios de demonstracao...\n");
    cenario1_filaNormal(&filaNormal, &historico);
    cenario2_emergencia(&filaNormal, &filaEmergencia, &historico);
    cenario3_cancelamento(&filaNormal, &cancelados);

    printf("\n>>> Cenarios concluidos. Iniciando menu interativo...\n");
    printf("\nPressione ENTER para continuar...");
    limparBuffer();

    // Reseta as estruturas pro menu interativo
    while (!filaVazia(&filaNormal)) dequeue(&filaNormal);
    while (!filaVazia(&filaEmergencia)) dequeue(&filaEmergencia);
    while (!pilhaVazia(&historico)) pop(&historico);
    while (!pilhaVazia(&cancelados)) pop(&cancelados);

    int opcao;

    do {
        cabecalho();
        exibirMenu();
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {

            case 1: {
                separador();
                printf("ADICIONAR PACIENTE NORMAL\n");
                Paciente p = lerPaciente("normal");
                enqueue(&filaNormal, p);
                printf("\nPaciente adicionado! Fila normal: %d paciente(s)\n", filaNormal.tamanho);
                break;
            }

            case 2: {
                separador();
                printf("ADICIONAR EMERGENCIA\n");
                Paciente p = lerPaciente("emergencia");
                enqueue(&filaEmergencia, p);
                printf("\nEMERGENCIA adicionada! Fila de emergencia: %d paciente(s)\n", filaEmergencia.tamanho);
                break;
            }

            case 3: {
                separador();
                printf("ATENDER PROXIMO PACIENTE\n");
                atenderProximo(&filaEmergencia, &filaNormal, &historico);
                break;
            }

            case 4: {
                separador();
                printf("SITUACAO ATUAL DAS FILAS\n");
                exibirFila(&filaEmergencia, "FILA DE EMERGENCIA");
                exibirFila(&filaNormal, "FILA NORMAL");
                break;
            }

            case 5: {
                separador();
                printf("HISTORICO DE ATENDIMENTOS\n");
                exibirHistorico(&historico);
                break;
            }

            case 6: {
                separador();
                printf("CANCELAR PROXIMO PACIENTE DA FILA NORMAL\n");
                if (filaVazia(&filaNormal)) {
                    printf("Nao ha pacientes na fila normal.\n");
                } else {
                    Paciente cancelado = dequeue(&filaNormal);
                    push(&cancelados, cancelado);
                    printf("Paciente cancelado: %s\n", cancelado.nome);
                    printf("(Use opcao 7 para desfazer)\n");
                }
                break;
            }

            case 7: {
                separador();
                printf("DESFAZER ULTIMO CANCELAMENTO\n");
                if (pilhaVazia(&cancelados)) {
                    printf("Nao ha cancelamentos para desfazer.\n");
                } else {
                    Paciente recuperado = pop(&cancelados);
                    // coloca na frente da fila
                    Fila novaFila;
                    iniciarFila(&novaFila);
                    enqueue(&novaFila, recuperado);
                    No *temp = filaNormal.frente;
                    while (temp != NULL) {
                        enqueue(&novaFila, temp->paciente);
                        temp = temp->prox;
                    }
                    while (!filaVazia(&filaNormal)) dequeue(&filaNormal);
                    temp = novaFila.frente;
                    while (temp != NULL) {
                        enqueue(&filaNormal, temp->paciente);
                        temp = temp->prox;
                    }
                    while (!filaVazia(&novaFila)) dequeue(&novaFila);

                    printf("Paciente %s voltou para a fila!\n", recuperado.nome);
                }
                break;
            }

            case 0: {
                printf("\nSaindo... Ate logo!\n");
                break;
            }

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }

        if (opcao != 0) {
            printf("\nPressione ENTER para continuar...");
            limparBuffer();
        }

    } while (opcao != 0);

    // libera memória antes de fechar
    while (!filaVazia(&filaNormal)) dequeue(&filaNormal);
    while (!filaVazia(&filaEmergencia)) dequeue(&filaEmergencia);
    while (!pilhaVazia(&historico)) pop(&historico);
    while (!pilhaVazia(&cancelados)) pop(&cancelados);

    return 0;
}
