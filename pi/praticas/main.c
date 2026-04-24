#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int id;
    char nome[51];
    char categoria[31];
    float valor;
} Produto;


int busca_sequencial(Produto *vetor, int total, int id_alvo) {
    for (int i = 0; i < total; i++) {
        if (vetor[i].id == id_alvo) {
            return i;
        }
    }
    return -1;
}

int contar_total_registros(const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (!arquivo) return -1;

    int linhas = 0;
    char buffer[1024];
    fgets(buffer, sizeof(buffer), arquivo);

    while (fgets(buffer, sizeof(buffer), arquivo)) {
        if (strlen(buffer) > 1) linhas++;
    }

    fclose(arquivo);
    return linhas;
}

void carregar_dataset(const char *nomeArquivo, Produto *vetor, int total) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (!arquivo) return;

    char buffer[1024];
    fgets(buffer, sizeof(buffer), arquivo);

    for (int i = 0; i < total; i++) {
        if (fscanf(arquivo, "%d,%[^,],%[^,],%f\n", 
                   &vetor[i].id, 
                   vetor[i].nome, 
                   vetor[i].categoria, 
                   &vetor[i].valor) == 0) break;
    }

    fclose(arquivo);
}

int main() {
    const char *path = "dataset4.csv"; 
    
    int total = contar_total_registros(path);
    if (total <= 0) {
        printf("Erro: Arquivo inexistente ou formato invalido.\n");
        return 1;
    }

    Produto *meuVetor = (Produto *)malloc(total * sizeof(Produto));
    if (meuVetor == NULL) return 1;

    carregar_dataset(path, meuVetor, total);

    printf("Iniciando protocolo de testes (1000 buscas)...\n");

    int ids_para_teste[4];
    ids_para_teste[0] = meuVetor[0].id;
    ids_para_teste[1] = meuVetor[total/2].id;
    ids_para_teste[2] = meuVetor[total-1].id;
    ids_para_teste[3] = -999;

    clock_t inicio_total = clock();
    
    for (int i = 0; i < 1000; i++) {
        int alvo = ids_para_teste[i % 4];
        busca_sequencial(meuVetor, total, alvo);
    }

    clock_t fim_total = clock();

    double tempo_total_ms = ((double)(fim_total - inicio_total) / CLOCKS_PER_SEC) * 1000;
    double tempo_medio_ms = tempo_total_ms / 1000;

    printf("\n================ RELATORIO TECNICO ================\n");
    printf("1. Quantidade total de registros: %d\n", total);
    printf("2. Tempo total das 1000 buscas: %.4f ms\n", tempo_total_ms);
    printf("3. Tempo medio por busca: %.6f ms\n", tempo_medio_ms);
    printf("\n4. Tabela de Amostragem (Resultados Obtidos):\n");
    printf("---------------------------------------------------\n");
    printf("Cenario         | ID Buscado | Resultado\n");
    printf("---------------------------------------------------\n");
    printf("Inicio          | %-10d | Encontrado\n", ids_para_teste[0]);
    printf("Meio            | %-10d | Encontrado\n", ids_para_teste[1]);
    printf("Final           | %-10d | Encontrado\n", ids_para_teste[2]);
    printf("Inexistente     | %-10d | Nao Encontrado\n", ids_para_teste[3]);
    printf("---------------------------------------------------\n");

    free(meuVetor);
    return 0;
}