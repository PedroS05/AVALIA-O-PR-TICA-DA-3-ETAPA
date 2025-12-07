#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Conta{
    int numero;
    char titular[50];
    float saldo;
};

// Encontrar o último dígito para então começar a criação da conta 

void UltimoNumConta(){
    FILE *arq;  
    struct Conta x;
    int ultimo = 0;

    arq = fopen("contas.dat", "rb");
    
    // - Para verificar se o arquivo não existe
    if (arq == NULL){
        return 0; 
    }

    while (fread(&x, sizeof(struct Conta), 1, arq)) {
        ultimo = x.numero;
    }

    fclose(arq);
    return ultimo;
}

// Criação da conta do abençoado

void CriarConta() {
    struct Conta criada;
    FILE *arq;

    printf("\n-----Criar Nova Conta-----\n");

    criada.numero = UltimoNumConta() + 1;

    printf("Digite o nome do titular: ");
    fgets(criada.titular, 50, stdin);

    criada.titular[strcspn(criada.titular, "\n")] = '\0';

    criada.saldo = 0.0;

    arq = fopen("contas.dat", "rb");
    if (arq == NULL) {
        printf("Erro ao abrir contas.dat!\n");
        return;
    }

    fwrite(&criada, sizeof(struct Conta), 1, arq);
    fclose(arq);

    printf("\nConta criada com sucesso!\n");
    printf("Número da conta: %d\n", criada.numero);
    printf("Titular: %s\n", criada.titular);
    printf("Saldo inicial: R$ %.2f\n", criada.saldo);
}

// Extrato

void ExibicaoDeExtrato(){
    int NumBuscado;
    int encontrado = 0;
    struct Conta dado;
    FILE *arq;

    printf("\n=== Extrato ===\n");
    printf("Digite o número da conta: ");
    scanf("%d", &NumBuscado);
    getchar(); 

    arq = fopen("contas.dat", "rb");
    if (arq == NULL){
        printf("Nenhuma conta cadastrada ainda.\n");
        return;
    }

    while (fread(&dado, sizeof(struct Conta), 1, arq)){
        if (dado.numero == NumBuscado){
            encontrado = 1;

            printf("\n--- Dados da Conta ---\n");
            printf("Número: %d\n", dado.numero);
            printf("Titular: %s\n", dado.titular);
            printf("Saldo: R$ %.2f\n", dado.saldo);

            break;
        }
    }

    fclose(arq);

    if (!encontrado) {
        printf("Conta não encontrada!\n");
    }
}

// Depósito

void Deposito() {
    int NumBuscado;
    float valor;
    int encontrado = 0;

    struct Conta dado;
    FILE *arq;
    FILE *arqdado;

    printf("\n=== Depósito ===\n");
    printf("Número da conta: ");
    scanf("%d", &NumBuscado);

    printf("Valor do depósito: ");
    scanf("%f", &valor);
    getchar(); // consumir enter

    arq = fopen("contas.dat", "rb");
    if (arq == NULL) {
        printf("Nenhuma conta cadastrada.\n");
        return;
    }

    arqdado = fopen("temp.dat", "wb");
    if (arqdado == NULL) {
        printf("Erro ao criar arquivo temporário.\n");
        fclose(arq);
        return;
    }

    while (fread(&dado, sizeof(struct Conta), 1, arq)) {
        if (dado.numero == NumBuscado) {
            dado.saldo += valor;
            encontrado = 1;
        }
        fwrite(&dado, sizeof(struct Conta), 1, arqdado);
    }

    fclose(arq);
    fclose(arqdado);

    remove("contas.dat");
    rename("temp.dat", "contas.dat");

    if (encontrado) {
        printf("\nDepósito realizado com sucesso!\n");
    } else {
        printf("\nConta não encontrada!\n");
    }
}

// SAQUE

void Saque(){
    int NumBuscado;
    float valor;
    int encontrado = 0;

    struct Conta dado;
    FILE *arq;
    FILE *arqdado;

    printf("\n=== Saque ===\n");
    printf("Número da conta: ");
    scanf("%d", &NumBuscado);

    printf("Valor do saque: ");
    scanf("%f", &valor);
    getchar(); 

    arq = fopen("contas.dat", "rb");
    if (arq == NULL) {
        printf("Nenhuma conta cadastrada.\n");
        return;
    }

    arqdado = fopen("temp.dat", "wb");
    if (arqdado == NULL){
        printf("Erro ao criar arquivo temporário.\n");
        fclose(arq);
        return;
    }

    while (fread(&dado, sizeof(struct Conta), 1, arq)){
        if (dado.numero == NumBuscado){
            encontrado = 1;

            if (dado.saldo >= valor){
                dado.saldo -= valor;
                printf("\nSaque realizado com sucesso!\n");
            } else {
                printf("\nSaldo insuficiente! Saque cancelado.\n");
            }
        }

        fwrite(&dado, sizeof(struct Conta), 1, arqdado);
    }

    fclose(arq);
    fclose(arqdado);

    remove("contas.dat");
    rename("temp.dat", "contas.dat");

    if (!encontrado) {
        printf("\nConta não encontrada!\n");
    }
}

// Transferência

void Transferencia(){
    int origem, destino;
    float valor;
    int achouOrigem = 0, achouDestino = 0;

    struct Conta dado;
    FILE *arq, *arqDado;

    printf("\n=== Transferência ===\n");

    printf("Número da conta de origem: ");
    scanf("%d", &origem);

    printf("Número da conta de destino: ");
    scanf("%d", &destino);

    printf("Valor da transferência: ");
    scanf("%f", &valor);
    getchar(); // consumir o enter
    
    if (origem == destino){
        printf("\nA conta de origem não pode ser igual à conta de destino!\n");
        return;
    }

    arq = fopen("contas.dat", "rb");
    if (arq == NULL) {
        printf("Nenhuma conta cadastrada.\n");
        return;
    }

    arqDado = fopen("temp.dat", "wb");
    if (arqDado == NULL) {
        printf("Erro ao criar arquivo temporário.\n");
        fclose(arq);
        return;
    }

    float saldoOrigem = -1;
    float saldoDestino = -1;

    while (fread(&dado, sizeof(struct Conta), 1, arq)){
        if (dado.numero == origem){
            achouOrigem = 1;
            saldoOrigem = dado.saldo;
        }
        if (dado.numero == destino){
            achouDestino = 1;
            saldoDestino = dado.saldo;
        }
    }

    fclose(arq);

    if (!achouOrigem){
        printf("\n_____Conta de origem nao encontrada!_____\n");
        return;
    }
    if (!achouDestino){
        printf("\n_____Conta de destino nao encontrada!_____\n");
        return;
    }

    if (saldoOrigem < valor){
        printf("\n_____Saldo insuficiente para a transferencia._____\n");
        return;
    }

    arq = fopen("contas.dat", "rb");

    while (fread(&dado, sizeof(struct Conta), 1, arq)){

        if (dado.numero == origem) {
            dado.saldo -= valor;   
        }

        if (dado.numero == destino){
            dado.saldo += valor;   
        }

        fwrite(&dado, sizeof(struct Conta), 1, arqDado);
    }

    fclose(arq);
    fclose(arqDado);

    remove("contas.dat");
    rename("temp.dat", "contas.dat");

    printf("\n=====Transferencia foi realizada com sucesso!=====\n");
}

// Listagem das contas!!! 

void listarContas() {
    const char senhaADM[] = "T1mberP1tbull#2014";  // senha pré-definida
    char senhaDigitada[50];

    struct Conta dado;
    FILE *arq;

    printf("\n=== Lista de todas as contas ===\n");

    printf("Informe a senha de administrador: ");
    fgets(senhaDigitada, 50, stdin);

    if (strcmp(senhaDigitada, senhaADM) != 0) {
        printf("\n_____Senha incorreta!_____\n");
        return;
    }

    arq = fopen("contas.dat", "rb");
    if (arq == NULL) {
        printf("\n_____Nenhuma conta cadastrada._____\n");
        return;
    }

    printf("\n=====Contas Registradas=====\n");

    while (fread(&dado, sizeof(struct Conta), 1, arq)){
        printf("\nConta nº: %d\n", dado.numero);
        printf("Titula da conta: %s\n", dado.titular);
        printf("Saldo: R$ %.2f\n", dado.saldo);
    }

    fclose(arq);
}

// A parte que não mostra 343 linhas de código para o usuário
int main(){
    
    int op;

    do {
        printf("\n====[MENU]====\n");
        printf("1 - Criar Conta\n");
        printf("2 - Extrato\n");
        printf("3 - Depósito\n");
        printf("4 - Saque\n");
        printf("5 - Transferência\n");
        printf("6 - Listar Contas\n");
        printf("7 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &op);

        switch (op) {
            case 1: 
                CriarConta(); 
                break;
            case 2: 
                ExibicaoDeExtrato();
                break;
            case 3: 
                Deposito(); 
                break;
            case 4: 
                Saque(); 
                break;
            case 5:
                Transferencia(); 
                break;
            case 6: 
                listarContas(); 
                break;
            case 7: 
                printf("Saindo...\n");
                break;
            default: 
                printf("Opção inválida!\n");
        }

    } 
    
    while (op != 7);

    return 0;
}
