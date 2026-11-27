
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int idade;
    char genero;
    int gestante;
    int lactante;
    int necessidadeEspecial;
    int obeso;
    char senha[10];
    int categoria;
    int status;
} Paciente;

Paciente pacientes[MAX];

int total = 0;
int contadorN = 0;
int contadorP = 0;
int contadorU = 0;
int emAtendimento = -1;

// Le e valida numeros
int lerInteiro(char mensagem[], int minimo, int maximo) {
    char entrada[100];
    char *fim;
    long valor;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            printf("Erro na leitura!\n");
            continue;
        }

        valor = strtol(entrada, &fim, 10);

        while (*fim == ' ' || *fim == '\t' ||
               *fim == '\n' || *fim == '\r') {
            fim++;
        }

        if (fim == entrada || *fim != '\0' ||
            valor < minimo || valor > maximo) {
            printf("Valor invalido! Tente novamente.\n");
        } else {
            return (int)valor;
        }
    }
}

// Classifica o paciente
int classificarPaciente(Paciente p) {

    if (p.idade > 80) {
        return 3;
    }

    if (p.gestante || p.lactante ||
        p.necessidadeEspecial || p.obeso) {
        return 2;
    }

    if ((p.genero == 'F' && p.idade >= 60) ||
        (p.genero == 'M' && p.idade >= 65)) {
        return 2;
    }

    return 1;
}

// Gera senha sequencial
void gerarSenha(Paciente *p) {

    p->categoria = classificarPaciente(*p);

    if (p->categoria == 3) {
        contadorU++;
        sprintf(p->senha, "U%03d", contadorU);
    }
    else if (p->categoria == 2) {
        contadorP++;
        sprintf(p->senha, "P%03d", contadorP);
    }
    else {
        contadorN++;
        sprintf(p->senha, "N%03d", contadorN);
    }
}

// Cadastra paciente
void cadastrarPaciente() {

    if (total >= MAX) {
        printf("\nLimite de pacientes atingido!\n");
        return;
    }

    Paciente p;

    printf("\n===== CADASTRO DE PACIENTE =====\n");

    char entrada[20];

    while (1) {
        printf("Genero (M/F): ");

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            continue;
        }

        if ((entrada[0] == 'M' || entrada[0] == 'm' ||
             entrada[0] == 'F' || entrada[0] == 'f') &&
            (entrada[1] == '\n' || entrada[1] == '\0')) {
            p.genero = entrada[0];

            if (p.genero == 'm') p.genero = 'M';
            if (p.genero == 'f') p.genero = 'F';

            break;
        }

        printf("Genero invalido! Digite M ou F.\n");
    }

    p.idade = lerInteiro("Idade: ", 0, 120);

    p.gestante = 0;

    if (p.genero == 'F') {
        p.gestante = lerInteiro(
            "Gestante? (1-Sim / 0-Nao): ", 0, 1);
    }

    p.lactante = lerInteiro(
        "Lactante? (1-Sim / 0-Nao): ", 0, 1);

    p.necessidadeEspecial = lerInteiro(
        "Possui necessidade especial? (1-Sim / 0-Nao): ", 0, 1);

    p.obeso = lerInteiro(
        "Possui obesidade? (1-Sim / 0-Nao): ", 0, 1);

    gerarSenha(&p);

    p.status = 0;

    pacientes[total] = p;
    total++;

    printf("\nPaciente cadastrado com sucesso!\n");
    printf("Senha: %s\n", p.senha);

    if (p.categoria == 3)
        printf("Categoria: URGENTE\n");
    else if (p.categoria == 2)
        printf("Categoria: PREFERENCIAL\n");
    else
        printf("Categoria: NORMAL\n");
}

// Encontra proximo paciente
int proximoPaciente() {

    for (int prioridade = 3; prioridade >= 1; prioridade--) {

        for (int i = 0; i < total; i++) {

            if (pacientes[i].status == 0 &&
                pacientes[i].categoria == prioridade) {
                return i;
            }
        }
    }

    return -1;
}

// Consulta proxima senha
void consultarProximo() {

    int indice = proximoPaciente();

    printf("\n===== PROXIMA SENHA =====\n");

    if (indice == -1) {
        printf("Nao existem pacientes aguardando.\n");
    } else {
        printf("Senha: %s\n", pacientes[indice].senha);
    }
}

// Chama paciente
void chamarPaciente() {

    if (emAtendimento != -1) {
        printf("\nFinalize o atendimento atual antes de chamar outro.\n");
        return;
    }

    int indice = proximoPaciente();

    if (indice == -1) {
        printf("\nNao existem pacientes na fila.\n");
        return;
    }

    pacientes[indice].status = 1;
    emAtendimento = indice;

    printf("\n===== PACIENTE CHAMADO =====\n");
    printf("Senha: %s\n", pacientes[indice].senha);

    if (pacientes[indice].categoria == 3)
        printf("Categoria: URGENTE\n");
    else if (pacientes[indice].categoria == 2)
        printf("Categoria: PREFERENCIAL\n");
    else
        printf("Categoria: NORMAL\n");
}

// Finaliza atendimento
void finalizarAtendimento() {

    if (emAtendimento == -1) {
        printf("\nNao existe atendimento em andamento.\n");
        return;
    }

    pacientes[emAtendimento].status = 2;

    printf("\nAtendimento da senha %s finalizado!\n",
           pacientes[emAtendimento].senha);

    emAtendimento = -1;
}

// Mostra painel de atendimento
void mostrarPainel() {

    printf("\n========== PAINEL DA CLINICA ==========\n");

    if (emAtendimento == -1) {
        printf("Senha atualmente chamada: Nenhuma\n");
    } else {
        printf("Senha atualmente chamada: %s\n",
               pacientes[emAtendimento].senha);
    }

    printf("\n--- PROXIMAS SENHAS ---\n");

    int encontrou = 0;

    for (int prioridade = 3; prioridade >= 1; prioridade--) {

        for (int i = 0; i < total; i++) {

            if (pacientes[i].status == 0 &&
                pacientes[i].categoria == prioridade) {

                printf("%s\n", pacientes[i].senha);
                encontrou = 1;
            }
        }
    }

    if (!encontrou) {
        printf("Nenhuma senha aguardando.\n");
    }

    int normal = 0;
    int preferencial = 0;
    int urgente = 0;

    for (int i = 0; i < total; i++) {

        if (pacientes[i].status == 0) {

            if (pacientes[i].categoria == 1)
                normal++;

            else if (pacientes[i].categoria == 2)
                preferencial++;

            else
                urgente++;
        }
    }

    printf("\n--- PACIENTES EM ESPERA ---\n");
    printf("Normal: %d\n", normal);
    printf("Preferencial: %d\n", preferencial);
    printf("Urgente: %d\n", urgente);

    printf("=======================================\n");
}

// Menu principal
void menu() {

    int opcao;

    do {

        printf("\n===== SISTEMA DE SENHAS CLINICA =====\n");
        printf("1 - Cadastrar paciente\n");
        printf("2 - Consultar proxima senha\n");
        printf("3 - Chamar paciente\n");
        printf("4 - Finalizar atendimento\n");
        printf("5 - Mostrar painel\n");
        printf("0 - Sair\n");

        opcao = lerInteiro("Escolha uma opcao: ", 0, 5);

        switch (opcao) {

            case 1:
                cadastrarPaciente();
                break;

            case 2:
                consultarProximo();
                break;

            case 3:
                chamarPaciente();
                break;

            case 4:
                finalizarAtendimento();
                break;

            case 5:
                mostrarPainel();
                break;

            case 0:
                printf("\nSistema encerrado!\n");
                break;
        }

    } while (opcao != 0);
}

// Funcao principal
int main() {

    menu();

    return 0;
}
