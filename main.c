#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char data_consulta[11]; // XX/XX/XXXX
    char nome[61];          // Ate 60 caracteres
    char data_nascimento[11]; // XX/XX/XXXX
    char peso[10];          // XXkg
    char altura[10];        // XXXcm
    int bpm;                // 0 - 200
    int spo2;               // 0 - 100
    char fila_atual[20];
} Paciente;

// Fila (FIFO)
typedef struct NoFila {
    Paciente dados;
    struct NoFila* proximo;
} NoFila;

typedef struct {
    NoFila* frente;
    NoFila* tras;
    int qtd;
} Fila;

// Pilha (LIFO)
typedef struct NoPilha {
    Paciente dados;
    struct NoPilha* proximo;
} NoPilha;

typedef struct {
    NoPilha* topo;
    int qtd;
} Pilha;

Fila fila_comum = {NULL, NULL, 0};
Fila fila_emergencial = {NULL, NULL, 0};
Pilha pilha_historico = {NULL, 0};

Paciente buffer_cadastro[2];
int buffer_qtd_cadastro = 0;
char buffer_busca_nome[61];
Paciente buffer_reatribuicao;
int buffer_fila_origem = 0;

void enqueue(Fila* fila, Paciente p) {
    NoFila* novo = (NoFila*)malloc(sizeof(NoFila));
    novo->dados = p;
    novo->proximo = NULL;
    if (fila->frente == NULL) fila->frente = novo;
    else fila->tras->proximo = novo;
    fila->tras = novo;
    fila->qtd++;
}

Paciente dequeue(Fila* fila) {
    Paciente p_vazio = {"", "", "", "", "", 0, 0, ""};
    if (fila->frente == NULL) return p_vazio;
    
    NoFila* temp = fila->frente;
    Paciente p = temp->dados;
    fila->frente = fila->frente->proximo;
    if (fila->frente == NULL) fila->tras = NULL;
    free(temp);
    fila->qtd--;
    return p;
}

int remover_da_fila_por_nome(Fila* fila, const char* nome, Paciente* out_p) {
    NoFila* atual = fila->frente;
    NoFila* anterior = NULL;
    while (atual != NULL) {
        if (strcmp(atual->dados.nome, nome) == 0) {
            if (out_p != NULL) *out_p = atual->dados;
            if (anterior == NULL) fila->frente = atual->proximo;
            else anterior->proximo = atual->proximo;
            if (atual == fila->tras) fila->tras = anterior;
            free(atual);
            fila->qtd--;
            return 1;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    return 0;
}

void limpar_fila(Fila* fila) {
    while (fila->frente != NULL) dequeue(fila);
}

void push_historico(Paciente p) {
    NoPilha* novo = (NoPilha*)malloc(sizeof(NoPilha));
    novo->dados = p;
    novo->proximo = pilha_historico.topo;
    pilha_historico.topo = novo;
    pilha_historico.qtd++;
}

void limpar_pilha() {
    while (pilha_historico.topo != NULL) {
        NoPilha* temp = pilha_historico.topo;
        pilha_historico.topo = pilha_historico.topo->proximo;
        free(temp);
    }
    pilha_historico.qtd = 0;
}

void limpar_buffer_teclado() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int is_critico(Paciente p) {
    if (p.bpm <= 50 || p.bpm >= 101) return 1;
    if (p.spo2 < 90) return 1; 
    return 0;
}

int tela_0() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("MENU CARE PLUS\n\n");
    printf("1. Cadastrar paciente\n");
    printf("2. Chamar proximo paciente\n");
    printf("3. Acoes administrativas\n");
    printf("4. Consultar historico\n");
    printf("5. Reiniciar sistema\n");
    printf("0. Encerrar Programa\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 0; }
    limpar_buffer_teclado();
    
    if (op == 1) return 1;
    if (op == 2) return 10;
    if (op == 3) return 13;
    if (op == 4) return 16;
    if (op == 5) return 18;
    if (op == 0) return -1;
    return 0;
}

int tela_1() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CADASTRAR PACIENTE\n\n");
    printf("1. Cadastro manual\n");
    printf("2. Cadastro simulado\n");
    printf("3. Retornar para MENU CARE PLUS\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 1; }
    limpar_buffer_teclado();
    
    if (op == 1) return 2;
    if (op == 2) return 6;
    if (op == 3) return 0;
    return 1;
}

int tela_2() {
    printf("\n====================================================================================================================\n");
    printf("CADASTRO MANUAL\n\n");
    buffer_qtd_cadastro = 1;
    
    printf("Data (XX/XX/XXXX): ");
    scanf(" %10[^\n]", buffer_cadastro[0].data_consulta); limpar_buffer_teclado();
    printf("Nome (ate 60 caracteres): ");
    scanf(" %60[^\n]", buffer_cadastro[0].nome); limpar_buffer_teclado();
    printf("Data de Nascimento (XX/XX/XXXX): ");
    scanf(" %10[^\n]", buffer_cadastro[0].data_nascimento); limpar_buffer_teclado();
    printf("Peso (em XXkg): ");
    scanf(" %9[^\n]", buffer_cadastro[0].peso); limpar_buffer_teclado();
    printf("Altura (em XXXcm): ");
    scanf(" %9[^\n]", buffer_cadastro[0].altura); limpar_buffer_teclado();
    printf("Frequencia cardiaca (0 - 200 bpm): ");
    scanf("%d", &buffer_cadastro[0].bpm); limpar_buffer_teclado();
    printf("Saturacao de oxigenio (0 - 100 %%): ");
    scanf("%d", &buffer_cadastro[0].spo2); limpar_buffer_teclado();

    printf("\n--- Informacoes Recebidas ---\n");
    printf("Data: %s\nNome: %s\nData de Nascimento: %s\n", buffer_cadastro[0].data_consulta, buffer_cadastro[0].nome, buffer_cadastro[0].data_nascimento);
    printf("Peso: %s\nAltura: %s\n", buffer_cadastro[0].peso, buffer_cadastro[0].altura);
    printf("Frequencia cardiaca: %d bpm\nSaturacao de oxigenio: %d%%\n", buffer_cadastro[0].bpm, buffer_cadastro[0].spo2);
    
    return 3;
}

int tela_3() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CONFIRMACAO DOS DADOS\n\n");
    printf("1. Confirmar cadastro\n");
    printf("2. Alterar dados\n");
    printf("3. Cancelar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 3; }
    limpar_buffer_teclado();
    
    if (op == 1) return 4;
    if (op == 2) return 2;
    if (op == 3) return 0;
    return 3;
}

int tela_4() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("DADOS CONFIRMADOS\n\n");
    printf("PACIENTE CADASTRADO COM SUCESSO!\n\n");
    printf("1. Prosseguir para analise de dados\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 4; }
    limpar_buffer_teclado();
    
    if (op == 1) return 5;
    return 4;
}

int tela_5() {
    printf("\n====================================================================================================================\n");
    printf("ANALISE DE DADOS\n\n");
    
    Paciente p = buffer_cadastro[0];
    
    printf("--- Informacoes Analisadas ---\n");
    printf("Nome: %s | BPM: %d | SpO2: %d%%\n\n", p.nome, p.bpm, p.spo2);
    
    if (is_critico(p)) {
        strcpy(p.fila_atual, "Emergencial");
        enqueue(&fila_emergencial, p);
        printf("PACIENTE MOVIDO PARA A FILA EMERGENCIAL\n");
    } else {
        strcpy(p.fila_atual, "Comum");
        enqueue(&fila_comum, p);
        printf("PACIENTE MOVIDO PARA A FILA COMUM\n");
    }
    
    push_historico(p); 
    
    printf("\nPressione Enter para retornar...");
    getchar();
    return 0; 
}

int tela_6() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CADASTRO SIMULADO\n\n");
    printf("1. Caso comum\n");
    printf("2. Caso misto\n");
    printf("3. Caso critico\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 6; }
    limpar_buffer_teclado();
    
    buffer_qtd_cadastro = 2; 
    
    if (op >= 1 && op <= 3) {
        strcpy(buffer_cadastro[0].data_consulta, "15/10/2026");
        strcpy(buffer_cadastro[1].data_consulta, "15/10/2026");
        
        if (op == 1) { 
            strcpy(buffer_cadastro[0].nome, "Alice Ferreira");
            strcpy(buffer_cadastro[0].data_nascimento, "10/01/1990");
            strcpy(buffer_cadastro[0].peso, "65kg"); strcpy(buffer_cadastro[0].altura, "165cm");
            buffer_cadastro[0].bpm = 70; buffer_cadastro[0].spo2 = 98;
            
            strcpy(buffer_cadastro[1].nome, "Bruno Silva");
            strcpy(buffer_cadastro[1].data_nascimento, "22/03/1985");
            strcpy(buffer_cadastro[1].peso, "75kg"); strcpy(buffer_cadastro[1].altura, "180cm");
            buffer_cadastro[1].bpm = 80; buffer_cadastro[1].spo2 = 97;
        } 
        else if (op == 2) { 
            strcpy(buffer_cadastro[0].nome, "Carlos Santana");
            strcpy(buffer_cadastro[0].data_nascimento, "15/07/1980");
            strcpy(buffer_cadastro[0].peso, "80kg"); strcpy(buffer_cadastro[0].altura, "175cm");
            buffer_cadastro[0].bpm = 75; buffer_cadastro[0].spo2 = 99; 
            
            strcpy(buffer_cadastro[1].nome, "Daniela Costa");
            strcpy(buffer_cadastro[1].data_nascimento, "05/11/1975");
            strcpy(buffer_cadastro[1].peso, "55kg"); strcpy(buffer_cadastro[1].altura, "160cm");
            buffer_cadastro[1].bpm = 120; buffer_cadastro[1].spo2 = 89; 
        } 
        else if (op == 3) { 
            strcpy(buffer_cadastro[0].nome, "Eduardo Lima");
            strcpy(buffer_cadastro[0].data_nascimento, "30/12/1960");
            strcpy(buffer_cadastro[0].peso, "90kg"); strcpy(buffer_cadastro[0].altura, "170cm");
            buffer_cadastro[0].bpm = 45; buffer_cadastro[0].spo2 = 88; 
            
            strcpy(buffer_cadastro[1].nome, "Fernanda Souza");
            strcpy(buffer_cadastro[1].data_nascimento, "14/02/1955");
            strcpy(buffer_cadastro[1].peso, "70kg"); strcpy(buffer_cadastro[1].altura, "155cm");
            buffer_cadastro[1].bpm = 130; buffer_cadastro[1].spo2 = 85; 
        }
        return 7;
    }
    return 6;
}

int tela_7() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CONFIRMACAO DOS DADOS\n\n");
    for (int i=0; i<2; i++) {
        printf("--- Paciente %d ---\n", i+1);
        printf("Nome: %s | Nasc: %s\n", buffer_cadastro[i].nome, buffer_cadastro[i].data_nascimento);
        printf("Peso: %s | Altura: %s | BPM: %d | SpO2: %d%%\n\n", buffer_cadastro[i].peso, buffer_cadastro[i].altura, buffer_cadastro[i].bpm, buffer_cadastro[i].spo2);
    }
    
    printf("1. Confirmar cadastro\n");
    printf("2. Alterar dados\n");
    printf("3. Cancelar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 7; }
    limpar_buffer_teclado();
    
    if (op == 1) return 8;
    if (op == 2) return 1; 
    if (op == 3) return 0;
    return 7;
}

int tela_8() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("DADOS CONFIRMADOS\n\n");
    printf("PACIENTE CADASTRADO COM SUCESSO!\n\n");
    printf("1. Prosseguir para analise de dados\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 8; }
    limpar_buffer_teclado();
    
    if (op == 1) return 9;
    return 8;
}

int tela_9() {
    printf("\n====================================================================================================================\n");
    printf("ANALISE DE DADOS\n\n");
    
    for (int i = 0; i < buffer_qtd_cadastro; i++) {
        Paciente p = buffer_cadastro[i];
        if (is_critico(p)) {
            strcpy(p.fila_atual, "Emergencial");
            enqueue(&fila_emergencial, p);
            printf("%s | PACIENTE MOVIDO PARA A FILA EMERGENCIAL\n", p.nome);
        } else {
            strcpy(p.fila_atual, "Comum");
            enqueue(&fila_comum, p);
            printf("%s | PACIENTE MOVIDO PARA A FILA COMUM\n", p.nome);
        }
        push_historico(p);
    }
    
    printf("\nPressione Enter para retornar ao MENU...");
    getchar();
    return 0;
}

int tela_10() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CHAMAR PROXIMO PACIENTE\n\n");
    printf("1. Fila comum (%d pacientes na fila comum)\n", fila_comum.qtd);
    printf("2. Fila emergencial (%d pacientes na fila emergencial)\n", fila_emergencial.qtd);
    printf("3. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 10; }
    limpar_buffer_teclado();
    
    if (op == 1) return 11;
    if (op == 2) return 12;
    if (op == 3) return 0;
    return 10;
}

int tela_11() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("FILA COMUM\n\n");
    
    NoFila* atual = fila_comum.frente;
    int pos = 1;
    if (atual == NULL) printf("(Fila Vazia)\n");
    while (atual != NULL) {
        printf("%d. %s\n", pos++, atual->dados.nome);
        atual = atual->proximo;
    }
    
    printf("\n1. Chamar proximo\n");
    printf("2. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 11; }
    limpar_buffer_teclado();
    
    if (op == 1) {
        if (fila_comum.qtd > 0) {
            Paciente p = dequeue(&fila_comum);
            printf("\n%s | CONSULTORIO 1\n", p.nome);
        } else {
            printf("\nA fila esta vazia.\n");
        }
        printf("Pressione Enter para continuar..."); getchar();
        return 11; 
    }
    if (op == 2) return 10;
    return 11;
}

int tela_12() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("FILA EMERGENCIAL\n\n");
    
    NoFila* atual = fila_emergencial.frente;
    int pos = 1;
    if (atual == NULL) printf("(Fila Vazia)\n");
    while (atual != NULL) {
        printf("%d. %s\n", pos++, atual->dados.nome);
        atual = atual->proximo;
    }
    
    printf("\n1. Chamar proximo\n");
    printf("2. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 12; }
    limpar_buffer_teclado();
    
    if (op == 1) {
        if (fila_emergencial.qtd > 0) {
            Paciente p = dequeue(&fila_emergencial);
            printf("\n%s | CONSULTORIO 1\n", p.nome);
        } else {
            printf("\nA fila esta vazia.\n");
        }
        printf("Pressione Enter para continuar..."); getchar();
        return 12;
    }
    if (op == 2) return 10;
    return 12;
}

int tela_13() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("ACOES ADMINISTRATIVAS\n\n");
    printf("1. Fazer reatribuicao\n");
    printf("2. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 13; }
    limpar_buffer_teclado();
    
    if (op == 1) return 14;
    if (op == 2) return 0;
    return 13;
}

int tela_14() {
    printf("\n====================================================================================================================\n");
    printf("FAZER REATRIBUICAO\n\n");
    printf("REATRIBUICAO\nNome do paciente a ser reatribuido: ");
    scanf(" %60[^\n]", buffer_busca_nome); limpar_buffer_teclado();
    
    int achou = remover_da_fila_por_nome(&fila_comum, buffer_busca_nome, &buffer_reatribuicao);
    if (achou) {
        buffer_fila_origem = 1; 
        return 15;
    }
    
    achou = remover_da_fila_por_nome(&fila_emergencial, buffer_busca_nome, &buffer_reatribuicao);
    if (achou) {
        buffer_fila_origem = 2; 
        return 15;
    }
    
    printf("\n%s nao foi encontrado. Tente novamente.\n", buffer_busca_nome);
    printf("Pressione Enter para continuar..."); getchar();
    return 0; 
}

int tela_15() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CONFIRMACAO DE REATRIBUICAO\n\n");
    printf("%s | fila %s\n\n", buffer_reatribuicao.nome, buffer_reatribuicao.fila_atual);
    
    printf("1. Mudar fila\n");
    printf("2. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 15; }
    limpar_buffer_teclado();
    
    if (op == 1) {
        if (buffer_fila_origem == 1) {
            strcpy(buffer_reatribuicao.fila_atual, "Emergencial");
            enqueue(&fila_emergencial, buffer_reatribuicao);
            printf("\n%s | fila Emergencial\n", buffer_reatribuicao.nome);
        } else {
            strcpy(buffer_reatribuicao.fila_atual, "Comum");
            enqueue(&fila_comum, buffer_reatribuicao);
            printf("\n%s | fila Comum\n", buffer_reatribuicao.nome);
        }
        printf("Pressione Enter para retornar..."); getchar();
        return 0;
    }
    if (op == 2) {
        if (buffer_fila_origem == 1) enqueue(&fila_comum, buffer_reatribuicao);
        else enqueue(&fila_emergencial, buffer_reatribuicao);
        return 0;
    }
    return 15;
}

int tela_16() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CONSULTAR HISTORICO\n\n");
    printf("1. Receber nome de paciente\n");
    printf("2. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 16; }
    limpar_buffer_teclado();
    
    if (op == 1) return 20;
    if (op == 2) return 0;
    return 16;
}

int tela_20() {
    printf("\n====================================================================================================================\n");
    printf("PESQUISAR HISTORICO\n\n");
    printf("Nome do paciente: ");
    scanf(" %60[^\n]", buffer_busca_nome); limpar_buffer_teclado();
    
    NoPilha* atual = pilha_historico.topo;
    int encontrou = 0;
    while(atual != NULL) {
        if (strcmp(atual->dados.nome, buffer_busca_nome) == 0) {
            encontrou = 1;
            break;
        }
        atual = atual->proximo;
    }
    
    if (encontrou) {
        return 17;
    } else {
        printf("\n%s nao encontrado. Tente novamente.\n", buffer_busca_nome);
        printf("Pressione Enter para continuar..."); getchar();
        return 0;
    }
}

int tela_17() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("HISTORICO\n\n");
    
    NoPilha* atual = pilha_historico.topo;
    
    while(atual != NULL) {
        if (strcmp(atual->dados.nome, buffer_busca_nome) == 0) {
            printf("Data da consulta: %s\n", atual->dados.data_consulta);
            printf("Nome: %s\n", atual->dados.nome);
            printf("Data de Nascimento: %s\n", atual->dados.data_nascimento);
            printf("Peso: %s\n", atual->dados.peso);
            printf("Altura: %s\n", atual->dados.altura);
            printf("Frequencia cardiaca: %d bpm\n", atual->dados.bpm);
            printf("Saturacao de oxigenio: %d%%\n", atual->dados.spo2);
            printf("--------------------------------------------------\n");
        }
        atual = atual->proximo;
    }
    
    printf("\n1. Retornar ao MENU CARE PLUS\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 17; }
    limpar_buffer_teclado();
    
    if (op == 1) return 0;
    return 17;
}

int tela_18() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("REINICIAR SISTEMA\n\n");
    printf("1. Reiniciar sistema\n");
    printf("2. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 18; }
    limpar_buffer_teclado();
    
    if (op == 1) return 19;
    if (op == 2) return 0;
    return 18;
}

int tela_19() {
    int op;
    printf("\n====================================================================================================================\n");
    printf("CONFIRMACAO DE REINICIALIZACAO\n\n");
    printf("Ao reiniciar o sistema voce apaga todos os dados de pacientes registrados e desfaz as filas. Deseja prosseguir?\n\n");
    printf("1. Reiniciar sistema\n");
    printf("2. Retornar\n");
    printf("Escolha: ");
    if (scanf("%d", &op) != 1) { limpar_buffer_teclado(); return 19; }
    limpar_buffer_teclado();
    
    if (op == 1) {
        limpar_fila(&fila_comum);
        limpar_fila(&fila_emergencial);
        limpar_pilha();
        printf("\nSistema reiniciado com sucesso! Todos os dados foram apagados.\n");
        printf("Pressione Enter para retornar ao menu..."); getchar();
        return 0;
    }
    if (op == 2) return 0;
    return 19;
}

int main() {
    int tela_atual = 0; 
    
    while (tela_atual != -1) {
        switch (tela_atual) {
            case 0:  tela_atual = tela_0(); break;
            case 1:  tela_atual = tela_1(); break;
            case 2:  tela_atual = tela_2(); break;
            case 3:  tela_atual = tela_3(); break;
            case 4:  tela_atual = tela_4(); break;
            case 5:  tela_atual = tela_5(); break;
            case 6:  tela_atual = tela_6(); break;
            case 7:  tela_atual = tela_7(); break;
            case 8:  tela_atual = tela_8(); break;
            case 9:  tela_atual = tela_9(); break;
            case 10: tela_atual = tela_10(); break;
            case 11: tela_atual = tela_11(); break;
            case 12: tela_atual = tela_12(); break;
            case 13: tela_atual = tela_13(); break;
            case 14: tela_atual = tela_14(); break;
            case 15: tela_atual = tela_15(); break;
            case 16: tela_atual = tela_16(); break;
            case 17: tela_atual = tela_17(); break;
            case 18: tela_atual = tela_18(); break;
            case 19: tela_atual = tela_19(); break;
            case 20: tela_atual = tela_20(); break;
            default: tela_atual = -1; break;
        }
    }
    
    limpar_fila(&fila_comum);
    limpar_fila(&fila_emergencial);
    limpar_pilha();
    
    return 0;
}
