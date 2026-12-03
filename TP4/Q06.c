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

typedef struct No {
    Veiculo elemento;
    struct No *esq;
    struct No *dir;
} No;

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

void formatData(Data d, char *buf) {
    sprintf(buf, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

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
    while (*p != '\0' && idx < 15) {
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
/* Monta a string de saida do veiculo */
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

Veiculo *lerCsv(char *caminho, int *total) {
    FILE *f = fopen(caminho, "r");
    *total = 0;
    if (f == NULL) {
        return NULL;
    }
    char linha[1024];
    fgets(linha, 1024, f);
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

/* Busca veiculo pelo id */
Veiculo *buscarPorId(Veiculo *todos, int total, int id) {
    int i;
    for (i = 0; i < total; i++) {
        if (todos[i].id == id) {
            return &todos[i];
        }
    }
    return NULL;
}

/* Aloca um novo no na arvore */
No *novoNo(Veiculo v) {
    No *n = (No *)malloc(sizeof(No));
    n->elemento = v;
    n->esq = NULL;
    n->dir = NULL;
    return n;
}

/* Insere na arvore pelo modelo */
No *inserirRec(Veiculo v, No *atual) {
    if (atual == NULL) {
        atual = novoNo(v);
    } else if (strcmp(v.modelo, atual->elemento.modelo) < 0) {
        atual->esq = inserirRec(v, atual->esq);
    } else if (strcmp(v.modelo, atual->elemento.modelo) > 0) {
        atual->dir = inserirRec(v, atual->dir);
    }
    return atual;
}

/* Pesquisa o modelo imprimindo esq ou dir */
int pesquisarRec(char *modelo, No *atual) {
    int resp;
    if (atual == NULL) {
        resp = 0;
    } else if (strcmp(modelo, atual->elemento.modelo) == 0) {
        resp = 1;
    } else if (strcmp(modelo, atual->elemento.modelo) < 0) {
        printf("esq ");
        resp = pesquisarRec(modelo, atual->esq);
    } else {
        printf("dir ");
        resp = pesquisarRec(modelo, atual->dir);
    }
    return resp;
}

/* Caminhament em ordem */
void caminharCentral(No *atual) {
    if (atual != NULL) {
        caminharCentral(atual->esq);
        char out[1024];
        formatVeiculo(atual->elemento, out);
        printf("%s\n", out);
        caminharCentral(atual->dir);
    }
}

/* Remove quebras de linha e \r */
void tiraQuebra(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* Funcao principal */
int main() {
    int total = 0;
    Veiculo *todos = lerCsv("/tmp/veiculos.csv", &total);
    No *raiz = NULL;

    int id;
    scanf("%d", &id);
    while (id != -1) {
        Veiculo *achou = buscarPorId(todos, total, id);
        if (achou != NULL) {
            raiz = inserirRec(*achou, raiz);
        }
        scanf("%d", &id);
    }

    // primeiro fgets pega o resto da linha do -1, por isso leio de novo antes do loop
    char linha[300];
    fgets(linha, 300, stdin);
    if (fgets(linha, 300, stdin) != NULL) {
        tiraQuebra(linha);
        while (strcmp(linha, "FIM") != 0) {
            printf("raiz ");
            int ok = pesquisarRec(linha, raiz);
            printf("%s\n", ok ? "SIM" : "NAO");
            if (fgets(linha, 300, stdin) == NULL) {
                break;
            }
            tiraQuebra(linha);
        }
    }

    caminharCentral(raiz);
    free(todos);
    return 0;
}