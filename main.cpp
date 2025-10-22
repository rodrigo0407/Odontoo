
//ALUNO: RODRIGO ANTONIO DOS SANTOS SILVA
//POLO BSI-SURUBIM

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>


#define MAX 100

typedef struct {
    int cod;
    char nome[20];
    int sexo; // 1-fem / 2-mas
    int tratamento; // 1-extração / 2-restauração / 3-canal / 4-limpeza
    int convenio; // 1-sim / 0-não
    float valor;
} TPaciente;

TPaciente pacientes[MAX];
int qtd = 0;

float calcular_valor(int sexo, int tratamento, int convenio) {
    float tabela[5][2] = {
        {0, 0},
        {110.0, 65.0},
        {135.0, 107.0},
        {460.0, 280.0},
        {290.0, 210.0}
    };

    float valor = tabela[tratamento][convenio];
    if (sexo == 1) valor *= 0.85; // desconto de 15%
    return valor;
}

void cabecalho() {
    system("cls");
    printf("Clinica Odontologica Sorriso\n");
    for (int i = 0; i < 60; i++) printf("-");
    printf("\n\n");
}

void cadastrar() {
    char op;
    do {
        cabecalho();
        printf("Cadastro de Paciente\n\n");
        printf("Codigo: ");
        scanf("%d", &pacientes[qtd].cod);
        printf("Nome: ");
        scanf("%s", pacientes[qtd].nome);
        printf("Sexo (1-Fem / 2-Masc): ");
        scanf("%d", &pacientes[qtd].sexo);
        printf("Tratamento (1-Extracao, 2-Restauracao, 3-Canal, 4-Limpeza): ");
        scanf("%d", &pacientes[qtd].tratamento);
        printf("Trabalha em empresa conveniada (1-sim / 0-nao): ");
        scanf("%d", &pacientes[qtd].convenio);

        pacientes[qtd].valor = calcular_valor(pacientes[qtd].sexo, pacientes[qtd].tratamento, pacientes[qtd].convenio);

        qtd++;

        printf("\nDeseja cadastrar outro paciente? (s/n): ");
        scanf(" %c", &op);
    } while (op == 's' || op == 'S');
}

void listar() {
    cabecalho();
    printf("Listagem Geral de Pacientes\n\n");
    printf("COD  NOME              SEXO   TRATAMENTO CONVENIO  VALOR\n");
    for (int i = 0; i < qtd; i++) {
        printf("%3d  %-17s %4d      %4d     %4d      R$ %.2f\n",
            pacientes[i].cod, pacientes[i].nome, pacientes[i].sexo,
            pacientes[i].tratamento, pacientes[i].convenio, pacientes[i].valor);
    }
    printf("\nTecle enter para voltar ao menu principal...");
    getchar(); getchar();
}

void relatorio_estatistico() {
    cabecalho();
    printf("Relatorio Estatistico\n\n");

    int total_mulheres_canal = 0, total_mulheres = 0;
    int homens_convenio = 0;
    float soma_valor_homens = 0;
    int qtd_homens = 0;
    float arrecadado_extracao = 0;

    for (int i = 0; i < qtd; i++) {
        if (pacientes[i].sexo == 1) {
            total_mulheres++;
            if (pacientes[i].tratamento == 3) total_mulheres_canal++;
        }
        if (pacientes[i].sexo == 2) {
            qtd_homens++;
            soma_valor_homens += pacientes[i].valor;
            if (pacientes[i].convenio == 1) homens_convenio++;
        }
        if (pacientes[i].tratamento == 1) {
            arrecadado_extracao += pacientes[i].valor;
        }
    }

    float percentual_canal = total_mulheres > 0 ? (float)total_mulheres_canal / total_mulheres * 100 : 0;
    float media_valor_homens = qtd_homens > 0 ? soma_valor_homens / qtd_homens : 0;

    printf("Percentual de mulheres que fizeram canal....................: %.2f%%\n", percentual_canal);
    printf("Quantidade de homens que trabalham em empresas conveniadas..: %d\n", homens_convenio);
    printf("Media do valor dos tratamentos dos homens...................: R$ %.2f\n", media_valor_homens);
    printf("Valor arrecadado com extracao...............................: R$ %.2f\n", arrecadado_extracao);

    printf("\nTecle enter para voltar ao menu principal...");
    getchar(); getchar();
}

int main() {
    setlocale(LC_ALL, "Portuguese");
    int op;

    do {
        cabecalho();
        printf("1 - Cadastrar paciente\n");
        printf("2 - Listagem geral\n");
        printf("3 - Relatorio estatistico\n");
        printf("0 - Sair\n");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &op);

        switch(op) {
            case 1: cadastrar(); break;
            case 2: listar(); break;
            case 3: relatorio_estatistico(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (op != 0);

    return 0;
}
