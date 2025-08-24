#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{

    char nome[128];
    int id;
    char telefone[17];

}Agenda;

void novo_contato(Agenda contatos[100], int *id, int *qtd){

    if(*qtd >= 100){
        puts("Agenda Lotada!");
        return;
    }

    puts("Digite o seu nome:");
    scanf(" %128[^\n]", contatos[*qtd].nome);

    (*id)++;
    contatos[*qtd].id = *id;

    puts("Digite seu numero de telefone:");
    scanf(" %16s", contatos[*qtd].telefone);

    printf("Seu id é: %d\n", contatos[*qtd].id);

    (*qtd)++;
    
}

void listar_contatos(Agenda contatos[100], int qtd){

    if(qtd == 0){
        puts("Nenhum contato foi registrado!");
        return;
    }

    puts("----Contatos----");

    for(int i = 0; i < qtd; i++){

        printf("ID: %d | Nome: %s | Telefone: %s\n", contatos[i].id, contatos[i].nome, contatos[i].telefone);
    }
}

void apagar_contato(Agenda contatos[100], int *qtd){
    int n, pos = -1, i;

    if(*qtd == 0){
        puts("Não há contatos para apagar");
        return;
    }

    puts("Qual o numero de id do contato que voce deseja apagar?");
    scanf("%d", &n);

    for(i = 0; i < 100; i++){
        if(n == contatos[i].id){
            pos = i;
            break;
        }
    }

    if(pos == -1){
        puts("Contato não encontrado.");
        return;
    }

    for(i = pos; i < *qtd - 1; i++){
        contatos[i] = contatos[i + 1];
    }

    (*qtd)--;

    puts("Contato apagado com sucesso");
}

void buscar_contato(Agenda contatos[100], int qtd){

    int n, i, e = -1;

    puts("escolha a forma com que deseja buscar pelo contato:");
    printf("1 - NOME\n2 - TELEFONE\n");
    scanf("%d", &n);

    switch (n){

        case 1:{
            char name[128];

            printf("Digite o nome do contato:\n");
            scanf(" %127[^\n]", name);

            for(i = 0; i < qtd; i++){
                if(strcmp(name, contatos[i].nome) == 0){
                    puts("----CONTATO ENCONTRADO!----");
                    printf("Nome: %s\nTelefone: %s\nID: %d\n", contatos[i].nome, contatos[i].telefone, contatos[i].id);
                    e = i;
                    break;
                }
            }

            if(e == -1){
                puts("Este contato não existe ou não foi encontrado");
            }

            break;
        }

        case 2:{

            char telefone[17];

            printf("Digite o telefone do contato:\n");
            scanf(" %16[^\n]", telefone);

            for(i = 0; i < qtd; i++){
                if(strcmp(telefone, contatos[i].telefone) == 0){
                    puts("----CONTATO ENCONTRADO!----");
                    printf("Nome: %s\nTelefone: %s\nID: %d\n", contatos[i].nome, contatos[i].telefone, contatos[i].id);
                    e = i;
                    break;
                }
            }

            if(e == -1){
                puts("Este contato não existe ou não foi encontrado");
            }

            break;
        }
    }
}

void salvar_agenda(Agenda contatos[100], int qtd){
    FILE *f = fopen("Agenda.csv", "w");
    if(f == NULL){
        puts("Erro ao abrir o arquivo");
        return;
    }

    for(int i = 0; i < qtd; i++) {
        fprintf(f, "%d,%s,%s\n", contatos[i].id, contatos[i].nome, contatos[i].telefone);
    }

    fclose(f);
    puts("Sua agenda foi salva em 'agenda.csv' com sucesso!");
}

void carregar_agenda(Agenda contatos[100], int *qtd, int *id){
    FILE *f = fopen("Agenda.csv", "r");
    if(f == NULL){
        puts("Nenhum arquivo foi encontrado, a agenda esta vazia.");
        return;
    }

    *qtd = 0;
    *id  = 0;

    while(fscanf(f, "%d,%127[^,],%16[^\n]\n", &contatos[*qtd].id, contatos[*qtd].nome, contatos[*qtd].telefone) == 3){
        if(contatos[*qtd].id > *id){
            *id = contatos[*qtd].id;
        }

        (*qtd)++;

    }

    fclose(f);
    puts("Agenda carregada de 'agenda.csv'.");
}

int main(){

    Agenda contatos[100];
    int op, id = 0, qtd = 0;

    carregar_agenda(contatos, &qtd, &id);

    do{
        puts("Menu:");
        puts("1 - Inserir um novo contato.");
        puts("2 - Apagar um contato.");
        puts("3 - Buscar por um contato por telefone ou nome.");
        puts("4 - Listar contatos.");
        puts("5 - Salvar agenda em csv");
        puts("0 - Encerrar programa.");
        scanf("%d", &op);

        switch (op){

            case 1:
                novo_contato(contatos, &id, &qtd);
                break;

            case 2:
                apagar_contato(contatos, &qtd);
                break;

            case 3:
                buscar_contato(contatos, qtd);
                break;

            case 4:
                listar_contatos(contatos, qtd);
                break;

            case 5:
                salvar_agenda(contatos, qtd);
                break;

            case 0:

                puts("Encerrando o programa...");
                break;

            default:

                puts("Opção inválida.");
                break;
        }

    }while(op!= 0);
}