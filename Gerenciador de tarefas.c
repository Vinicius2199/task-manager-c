#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TAREFAS 100
#define TAMANHO_DESCRICAO 256
#define TAMANHO_DATA 20
#define NOME_ARQUIVO "tarefas.txt"

typedef struct {
    char descricao[TAMANHO_DESCRICAO];
    char data_criacao[TAMANHO_DATA];
    char data_conclusao[TAMANHO_DATA];
    int concluida;
} Tarefa;

Tarefa tarefas[MAX_TAREFAS];
int num_tarefas = 0;

void obter_data_atual(char *data_str) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(data_str, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

void salvar_todas_tarefas() {
    FILE *arquivo = fopen(NOME_ARQUIVO, "w");
    if (!arquivo) {
        perror("Erro ao salvar as tarefas");
        return;
    }
    int i;
    for (i = 0; i < num_tarefas; i++) {
        fprintf(arquivo, "%d|%s|%s|%s\n", tarefas[i].concluida, tarefas[i].data_criacao, tarefas[i].data_conclusao, tarefas[i].descricao);
    }
    fclose(arquivo);
}

void carregar_tarefas_do_arquivo() {
    FILE *arquivo = fopen(NOME_ARQUIVO, "r");
    if (!arquivo) return;
    while (fscanf(arquivo, "%d|%19[^|]|%19[^|]|%255[^\n]\n",
                  &tarefas[num_tarefas].concluida,
                  tarefas[num_tarefas].data_criacao,
                  tarefas[num_tarefas].data_conclusao,
                  tarefas[num_tarefas].descricao) == 4) {
        num_tarefas++;
        if (num_tarefas >= MAX_TAREFAS) break;
    }
    fclose(arquivo);
}

void adicionar_tarefa() {
    if (num_tarefas >= MAX_TAREFAS) {
        printf("Limite de tarefas atingido.\n");
        return;
    }
    char descricao[TAMANHO_DESCRICAO];
    printf("Digite a descricao da tarefa: ");
    getchar();
    fgets(descricao, TAMANHO_DESCRICAO, stdin);
    descricao[strcspn(descricao, "\n")] = 0;

    strcpy(tarefas[num_tarefas].descricao, descricao);
    obter_data_atual(tarefas[num_tarefas].data_criacao);
    tarefas[num_tarefas].concluida = 0;
    tarefas[num_tarefas].data_conclusao[0] = '\0';
    num_tarefas++;

    salvar_todas_tarefas();
    printf("Tarefa adicionada com sucesso.\n");
}

void listar_tarefas() {
    if (num_tarefas == 0) {
        printf("Nenhuma tarefa cadastrada.\n");
        return;
    }
    printf("\nLista de Tarefas:\n");
    int i;
    for (i = 0; i < num_tarefas; i++) {
        printf("%d. %s [%s] - Criada em %s", i + 1, tarefas[i].descricao,
               tarefas[i].concluida ? "Concluida" : "Pendente", tarefas[i].data_criacao);
        if (tarefas[i].concluida && strlen(tarefas[i].data_conclusao) > 0)
            printf(", Concluida em %s", tarefas[i].data_conclusao);
        printf("\n");
    }
}

void buscar_tarefa() {
    char busca[TAMANHO_DESCRICAO];
    printf("Digite o termo de busca: ");
    getchar();
    fgets(busca, TAMANHO_DESCRICAO, stdin);
    busca[strcspn(busca, "\n")] = 0;

    int encontrou = 0;
    int i;
    for (i = 0; i < num_tarefas; i++) {
        if (strstr(tarefas[i].descricao, busca)) {
            printf("%d. %s [%s]\n", i + 1, tarefas[i].descricao,
                   tarefas[i].concluida ? "Concluida" : "Pendente");
            encontrou = 1;
        }
    }
    if (!encontrou)
        printf("Nenhuma tarefa encontrada com o termo informado.\n");
}

int comparar_tarefas(const void *a, const void *b) {
    return strcmp(((Tarefa *)a)->descricao, ((Tarefa *)b)->descricao);
}

void ordenar_tarefas() {
    qsort(tarefas, num_tarefas, sizeof(Tarefa), comparar_tarefas);
    printf("Tarefas ordenadas alfabeticamente.\n");
}

void editar_tarefa() {
    int indice;
    listar_tarefas();
    printf("Digite o numero da tarefa a editar: ");
    scanf("%d", &indice);
    if (indice < 1 || indice > num_tarefas) {
        printf("Indice invalido.\n");
        return;
    }
    getchar();
    printf("Digite a nova descricao: ");
    fgets(tarefas[indice - 1].descricao, TAMANHO_DESCRICAO, stdin);
    tarefas[indice - 1].descricao[strcspn(tarefas[indice - 1].descricao, "\n")] = 0;

    salvar_todas_tarefas();
    printf("Tarefa editada com sucesso.\n");
}

void excluir_tarefa() {
    int indice;
    listar_tarefas();
    printf("Digite o numero da tarefa a excluir: ");
    scanf("%d", &indice);
    if (indice < 1 || indice > num_tarefas) {
        printf("Indice invalido.\n");
        return;
    }

    int i;
    for (i = indice - 1; i < num_tarefas - 1; i++) {
        tarefas[i] = tarefas[i + 1];
    }
    num_tarefas--;

    salvar_todas_tarefas();
    printf("Tarefa excluida com sucesso.\n");
}

void relatorio_tarefas_pendentes() {
    printf("\nRelatorio de Tarefas Pendentes:\n");
    int i;
    for (i = 0; i < num_tarefas; i++) {
        if (!tarefas[i].concluida) {
            printf("%d. %s - Criada em %s\n", i + 1, tarefas[i].descricao, tarefas[i].data_criacao);
        }
    }
}

void marcar_concluida() {
    int indice;
    listar_tarefas();
    printf("Digite o numero da tarefa a marcar como concluida: ");
    scanf("%d", &indice);
    if (indice < 1 || indice > num_tarefas) {
        printf("Indice invalido.\n");
        return;
    }

    tarefas[indice - 1].concluida = 1;
    obter_data_atual(tarefas[indice - 1].data_conclusao);

    salvar_todas_tarefas();
    printf("Tarefa marcada como concluida.\n");
}

int main() {
    int opcao;

    carregar_tarefas_do_arquivo();

    do {
        printf("\nMenu:\n");
        printf("1. Adicionar tarefa\n");
        printf("2. Listar tarefas\n");
        printf("3. Buscar tarefa\n");
        printf("4. Ordenar tarefas\n");
        printf("5. Editar tarefa\n");
        printf("6. Excluir tarefa\n");
        printf("7. Relatorio de tarefas pendentes\n");
        printf("8. Marcar tarefa como concluida\n");
        printf("9. Salvar e sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: adicionar_tarefa(); break;
            case 2: listar_tarefas(); break;
            case 3: buscar_tarefa(); break;
            case 4: ordenar_tarefas(); break;
            case 5: editar_tarefa(); break;
            case 6: excluir_tarefa(); break;
            case 7: relatorio_tarefas_pendentes(); break;
            case 8: marcar_concluida(); break;
            case 9:
                printf("Salvando e saindo...\n");
                salvar_todas_tarefas();
                break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 9);

    return 0;
}
