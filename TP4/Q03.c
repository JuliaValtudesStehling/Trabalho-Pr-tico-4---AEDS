#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

typedef struct {
    int id;
    char marca[100];
    char modelo[150];
    int ano;
    char categoria[100];
    char combustivel[10][50];
    int qtdComb;
    int cilindros;
    double cilindrada;
    char transmissao[100];
    char tracao[100];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    int turbo;
    Data dataRegistro;
} Veiculo;

/* Converte data AAAA-MM-DD em struct Data */
Data parseData(char *s) {
    Data d;
    d.ano = 0;
    d.mes = 0;
    d.dia = 0;
    if (s != NULL && strlen(s) >= 10) {
        sscanf(s, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    }
    return d;
}

/* Formata data para DD/MM/AAAA */
void formatData(Data d, char *buf) {
    sprintf(buf, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

/* Quebra a linha do csv em campos usando ponteiro */
Veiculo parseVeiculo(char *linha) {
    Veiculo v;
    char copia[1024];
    strcpy(copia, linha);

    int len = strlen(copia);
    while (len > 0 && (copia[len - 1] == '\n' || copia[len - 1] == '\r')) {
        copia[--len] = '\0';
    }

    char *campos[15];
    int idx = 0;
    char *p = copia;
    campos[idx++] = p;
    while (*p != '\0' && idx < 15) { /* essa parte e na de formatação precisei consultar IA, nao sabia como separar essas linhas em campos */
        if (*p == ',') {
            *p = '\0';
            campos[idx++] = p + 1;
        }
        p++;
    }

    v.id = atoi(campos[0]);
    strcpy(v.marca, campos[1]);
    strcpy(v.modelo, campos[2]);
    v.ano = atoi(campos[3]);
    strcpy(v.categoria, campos[4]);

    // combustiveis separados por ponto e virgula dentro do campo 5
    v.qtdComb = 0;
    char *tok = strtok(campos[5], ";");
    while (tok != NULL && v.qtdComb < 10) {
        strcpy(v.combustivel[v.qtdComb++], tok);
        tok = strtok(NULL, ";");
    }

    v.cilindros = atoi(campos[6]);
    v.cilindrada = atof(campos[7]);
    strcpy(v.transmissao, campos[8]);
    strcpy(v.tracao, campos[9]);
    v.consumoCidade = atof(campos[10]);
    v.consumoEstrada = atof(campos[11]);
    v.co2 = atof(campos[12]);
    v.turbo = (strcmp(campos[13], "true") == 0 || strcmp(campos[13], "True") == 0) ? 1 : 0;
    v.dataRegistro = parseData(campos[14]);
    return v;
}

/* Formata o veiculo no padrao pedido na saida */
void formatVeiculo(Veiculo v, char *buf) {
    char comb[256] = "[";
    int i;
    for (i = 0; i < v.qtdComb; i++) {
        strcat(comb, v.combustivel[i]);
        if (i < v.qtdComb - 1) {
            strcat(comb, ",");
        }
    }
    strcat(comb, "]");

    char dt[20];
    formatData(v.dataRegistro, dt);

    sprintf(buf, "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]",
            v.id, v.marca, v.modelo, v.ano, v.categoria, comb,
            v.cilindros, v.cilindrada, v.transmissao, v.tracao,
            v.consumoCidade, v.consumoEstrada, v.co2,
            v.turbo ? "true" : "false", dt);
}

/* Le todos os veiculos do csv para um vetor dinamico */
Veiculo *lerCsv(char *caminho, int *total) {
    FILE *f = fopen(caminho, "r");
    *total = 0;
    if (f == NULL) {
        return NULL;
    }
    char linha[1024];
    fgets(linha, 1024, f); // descarta cabecalho
    while (fgets(linha, 1024, f) != NULL) {
        if (strlen(linha) > 2) {
            (*total)++;
        }
    }
    rewind(f);
    fgets(linha, 1024, f);

    Veiculo *vet = (Veiculo *)malloc((*total) * sizeof(Veiculo));
    int i = 0;
    while (fgets(linha, 1024, f) != NULL && i < *total) {
        if (strlen(linha) > 2) {
            vet[i++] = parseVeiculo(linha);
        }
    }
    fclose(f);
    return vet;
}

/* Busca linear pelo id na base completa */
Veiculo *buscarPorId(Veiculo *todos, int total, int id) {
    int i;
    for (i = 0; i < total; i++) {
        if (todos[i].id == id) {
            return &todos[i];
        }
    }
    return NULL;
}

/* Ordena por consumoEstrada e desempata por marca em ordem alfabetica */
int comparar(Veiculo a, Veiculo b) {
    if (a.consumoEstrada < b.consumoEstrada) {
        return -1;
    }
    if (a.consumoEstrada > b.consumoEstrada) {
        return 1;
    }
    return strcmp(a.marca, b.marca);
}

/* quicksort parcial, corta a chamada a direita quando i >= k */
void quicksortParcial(Veiculo vet[], int esq, int dir, int k) {
    int i = esq;
    int j = dir;
    Veiculo pivo = vet[(esq + dir) / 2];

    while (i <= j) {
        while (comparar(vet[i], pivo) < 0) {
            i++;
        }
        while (comparar(vet[j], pivo) > 0) {
            j--;
        }
        if (i <= j) {
            Veiculo tmp = vet[i];
            vet[i] = vet[j];
            vet[j] = tmp;
            i++;
            j--;
        }
    }

    if (esq < j) {
        quicksortParcial(vet, esq, j, k);
    }
    if (i < dir && i < k) {
        quicksortParcial(vet, i, dir, k);
    }
}

/* Le os ids ate -1, ordena os 10 primeiros e imprime */
int main() {
    int total = 0;
    Veiculo *todos = lerCsv("/tmp/veiculos.csv", &total);

    Veiculo vet[5000];
    int n = 0;
    int id;
    scanf("%d", &id);
    while (id != -1) {
        Veiculo *achou = buscarPorId(todos, total, id);
        if (achou != NULL) {
            vet[n++] = *achou;
        }
        scanf("%d", &id);
    }

    if (n > 1) {
        quicksortParcial(vet, 0, n - 1, 10);
    }

    int lim = (10 < n) ? 10 : n; // evita acessar alem de n se tiver menos de 10 itens
    char out[1024];
    int i;
    for (i = 0; i < lim; i++) {
        formatVeiculo(vet[i], out);
        printf("%s\n", out);
    }

    free(todos);
    return 0;
}