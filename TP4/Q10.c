#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_TAB 83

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

void umaCasa(double x, char *buf) {
    long v = (long)(x * 10.0 + 0.5);
    sprintf(buf, "%ld.%ld", v / 10, v % 10);
}

/* Arredonda com 2 casas para o consumo */
void duasCasas(double x, char *buf) {
    long v = (long)(x * 100.0 + 0.5);
    long cent = v % 100;
    if (cent < 10) {
        sprintf(buf, "%ld.0%ld", v / 100, cent);
    } else {
        sprintf(buf, "%ld.%ld", v / 100, cent);
    }
}

/* remove \n e \r do final da string */
void tiraQuebra(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* quebra cada linha do csv nas 15 colunas do registro */
Veiculo parseVeiculo(char *linha) {
    Veiculo v;
    char copia[1024];
    strcpy(copia, linha);
    tiraQuebra(copia);

    // fui andando com o ponteiro e trocando virgula por \0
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

    // combustivel vem separado por ponto e virgula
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

    char dt[20], sCil[20], sCid[20], sEst[20], sCo2[20];
    formatData(v.dataRegistro, dt);
    umaCasa(v.cilindrada, sCil);
    duasCasas(v.consumoCidade, sCid);
    duasCasas(v.consumoEstrada, sEst);
    umaCasa(v.co2, sCo2);

    sprintf(buf, "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %s ## %s ## %s ## %s ## %s ## %s ## %s ## %s]",
            v.id, v.marca, v.modelo, v.ano, v.categoria, comb,
            v.cilindros, sCil, v.transmissao, v.tracao,
            sCid, sEst, sCo2,
            v.turbo ? "true" : "false", dt);
}

/* abre o csv, conta quantas linhas tem e carrega no vetor */
Veiculo *lerCsv(char *caminho, int *total) {
    FILE *f = fopen(caminho, "r");
    *total = 0;
    if (f == NULL) {
        return NULL;
    }
    char linha[1024];
    fgets(linha, 1024, f); // pula cabecalho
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

/* procura o veiculo pelo id n */
Veiculo *buscarPorId(Veiculo *todos, int total, int id) {
    int i;
    for (i = 0; i < total; i++) {
        if (todos[i].id == id) {
            return &todos[i];
        }
    }
    return NULL;
}

/* soma o valor de cada letra do modelo */
int somaAscii(char *modelo) {
    int soma = 0;
    int i;
    for (i = 0; modelo[i] != '\0'; i++) {
        soma += (unsigned char)modelo[i]; // unsigned pra nao dar negativo se tiver acento
    }
    return soma;
}

/* funcao hash */
int hash1(char *modelo) {
    return somaAscii(modelo) % TAM_TAB;
}

/* rehash */
int hash2(char *modelo) {
    return (somaAscii(modelo) + 1) % TAM_TAB;
}

/* tenta inserir em hash1, se ja tiver gente tenta hash2 e se lotar as duas imprime o modelo */
void inserirRehash(Veiculo tab[], int ocup[], Veiculo v) {
    int p1 = hash1(v.modelo);
    if (!ocup[p1]) {
        tab[p1] = v;
        ocup[p1] = 1;
    } else {
        int p2 = hash2(v.modelo);
        if (!ocup[p2]) {
            tab[p2] = v;
            ocup[p2] = 1;
        } else {
            printf("%s\n", v.modelo);
        }
    }
}

/* busca primeiro na posicao de hash1 e depois na de hash2 */
void pesquisarRehash(Veiculo tab[], int ocup[], char *modelo) {
    int p1 = hash1(modelo);
    int achou = -1;
    if (ocup[p1] && strcmp(tab[p1].modelo, modelo) == 0) {
        achou = p1;
    } else {
        int p2 = hash2(modelo);
        if (ocup[p2] && strcmp(tab[p2].modelo, modelo) == 0) {
            achou = p2;
        }
    }
    if (achou != -1) {
        char out[1024];
        formatVeiculo(tab[achou], out);
        printf("%d %s\n", achou, out);
    } else {
        printf("-1\n");
    }
}

/* le os ids ate -1 para montar a hash e depois pesquisa os modelos ate fim*/
int main() {
    int total = 0;
    Veiculo *todos = lerCsv("/tmp/veiculos.csv", &total);

    Veiculo tab[TAM_TAB];
    int ocup[TAM_TAB];
    int i;
    for (i = 0; i < TAM_TAB; i++) {
        ocup[i] = 0;
    }

    // usei fgets em tudo porque misturar scanf com fgets estava dando problema
    char linha[300];
    while (fgets(linha, 300, stdin) != NULL) {
        tiraQuebra(linha);
        if (strcmp(linha, "-1") == 0) {
            break;
        }
        if (strlen(linha) > 0) {
            int id = atoi(linha);
            Veiculo *achou = buscarPorId(todos, total, id);
            if (achou != NULL) {
                inserirRehash(tab, ocup, *achou);
            }
        }
    }

    while (fgets(linha, 300, stdin) != NULL) {
        tiraQuebra(linha);
        if (strcmp(linha, "FIM") == 0) {
            break;
        }
        if (strlen(linha) > 0) {
            pesquisarRehash(tab, ocup, linha);
        }
    }

    free(todos);
    return 0;
}