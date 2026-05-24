#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

void Loging(){
    printf("*-> Devs do Softwere: Marcos, Thierry. <-*\n");
    printf("*==========================*\n");
    printf("*-> Matrículas no CEFET  <-*\n");
    printf("*-> Marcos = 20252021767  <-*\n");
    printf("*-> Thierry = 20252021838 <-*\n");
    printf("*----> CAIXA ELETRÔNICO <---*\n");
    printf("*---->  BANCO CEFET MG  <---*\n");
    printf("*===========================*\n\n");
}
void Menu(){
    printf("=============================\n");
    printf("============ MENU ===========\n");
    printf("=============================\n\n");
    printf(" 1 - SALDO \n");
    printf(" 2 - SAQUE \n");
    printf(" 3 - DEPOSITO \n");
    printf(" 4 - TRANSFERÊNCIA \n");
    printf(" 5 - RELATÓRIO \n");
    printf(" 6 - SAIR \n");
} 

int main(){ 
    setlocale(LC_ALL, "pt_BR.UTF-8");
    system("chcp 65001 > nul");
    Loging();
    char conta[20], senha[20];
    char contaCorreta1[] = "20252021767";
    char senhaCorreta1[] = "marcos";
    char contaCorreta2[] = "20252021838";
    char senhaCorreta2[] = "thierry";

    int loginValido = 0; 

    do {
        printf("Digite sua conta: ");
        scanf("%s", conta);

        printf("Digite sua senha: ");
        scanf("%s", senha);

        
        if(strcmp(conta, contaCorreta1) == 0 && strcmp(senha, senhaCorreta1) == 0){
            loginValido = 1;
        }
    
        else if(strcmp(conta, contaCorreta2) == 0 && strcmp(senha, senhaCorreta2) == 0){
            loginValido = 1;
        }
        else {
            printf("\nConta ou senha incorreta! Tente novamente.\n\n");
        }

    } while(loginValido == 0);

    printf("\nLogin realizado com sucesso!\n\n");

    system("cls"); 
    Menu();
    float retirada, deposito;
    int escolha;
    printf("Escolha a opção do nosso banco: \n");
    scanf("%d", &escolha);
    float saldo = 100.0; 
    switch (escolha)
    {
    case(1):
        saldo == 100.0;
        printf("O seu saldo atual $ %.2f\n", saldo);
        break;
    
    case(2):
    printf("Digite o valor que sera sacado: \n");
    scanf("%f",&retirada);
    if(retirada <= 0){
                printf("Não pode retirar valor negativo.");
            } 
        else if(retirada > saldo) {
        printf("Saldo insuficiente!\n");
    } 
        else {
        saldo -= retirada;
        printf("Saque realizado com sucesso! Saldo atual: R$ %.2f\n", saldo);
    }
    
        break;
    
    case(3):
        printf("Qual será o valor do deposito? \n");
          scanf("%f", &deposito);
        if(deposito <= 0){
        printf("Não pode depositar valor negativo");
    } 
    else{ 
        saldo = deposito + saldo;
        printf("Seu saldo atual: R$ %.2f\n ", saldo);
        }
    }

    return 0;
}
