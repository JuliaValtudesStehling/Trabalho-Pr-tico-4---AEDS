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

typedef struct NoAN {
    Veiculo elemento;
    int cor;
    struct NoAN *esq;
    struct NoAN *dir;
} NoAN;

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

Veiculo *buscarPorId(Veiculo *todos, int total, int id) {
    int i;
    for (i = 0; i < total; i++) {
        if (todos[i].id == id) {
            return &todos[i];
        }
    }
    return NULL;
}

/* Cria no bicolor com cor definida */
NoAN *novoNoAN(Veiculo v, int cor) {
    NoAN *n = (NoAN *)malloc(sizeof(NoAN));
    n->elemento = v;
    n->cor = cor;
    n->esq = NULL;
    n->dir = NULL;
    return n;
}

/* Verifica se os dois filhos sao vermelhos (no tipo 4 da 2-3-4) */
int ehTipo4(NoAN *i) {
    return (i->esq != NULL && i->dir != NULL && i->esq->cor == 1 && i->dir->cor == 1);
}

/* Sobe cor vermelha e pinta filhos de preto */
void fragTipo4(NoAN *i) {
    i->cor = 1;
    i->esq->cor = 0;
    i->dir->cor = 0;
}

/* Rotacao direita */
NoAN *rotDirAN(NoAN *no) {
    NoAN *noEsq = no->esq;
    NoAN *noEsqDir = noEsq->dir;
    noEsq->dir = no;
    no->esq = noEsqDir;
    return noEsq;
}

/* Rotacao esquerda */
NoAN *rotEsqAN(NoAN *no) {
    NoAN *noDir = no->dir;
    NoAN *noDirEsq = noDir->esq;
    noDir->esq = no;
    no->dir = noDirEsq;
    return noDir;
}

/* Rotacao dupla direita-esquerda */
NoAN *rotDirEsqAN(NoAN *no) {
    no->dir = rotDirAN(no->dir);
    return rotEsqAN(no);
}

/* rotacao dupla esquerda-direita */
NoAN *rotEsqDirAN(NoAN *no) {
    no->esq = rotEsqAN(no->esq);
    return rotDirAN(no);
}

/* corrige quando pai e filho são vermelhos */
void balancearAN(NoAN **raiz, NoAN *bisavo, NoAN *avo, NoAN *pai, NoAN *i) {
    if (pai->cor == 1) {
        if (strcmp(pai->elemento.modelo, avo->elemento.modelo) > 0) {
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) > 0) {
                avo = rotEsqAN(avo);
            } else {
                avo = rotDirEsqAN(avo);
            }
        } else {
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) < 0) {
                avo = rotDirAN(avo);
            } else {
                avo = rotEsqDirAN(avo);
            }
        }
        if (bisavo == NULL) {
            *raiz = avo;
        } else if (strcmp(avo->elemento.modelo, bisavo->elemento.modelo) < 0) {
            bisavo->esq = avo;
        } else {
            bisavo->dir = avo;
        }
        avo->cor = 0;
        avo->esq->cor = 1;
        avo->dir->cor = 1;
    }
}

/* insercao na arvore bicolor */
void inserirANRec(NoAN **raiz, Veiculo v, NoAN *bisavo, NoAN *avo, NoAN *pai, NoAN *i) {
    if (i == NULL) {
        if (strcmp(v.modelo, pai->elemento.modelo) < 0) {
            i = pai->esq = novoNoAN(v, 1);
        } else {
            i = pai->dir = novoNoAN(v, 1);
        }
        if (pai->cor == 1) {
            balancearAN(raiz, bisavo, avo, pai, i);
        }
    } else {
        if (ehTipo4(i)) {
            fragTipo4(i);
            if (i == *raiz) {
                i->cor = 0;
            } else if (pai->cor == 1) {
                balancearAN(raiz, bisavo, avo, pai, i);
            }
        }
        int cmp = strcmp(v.modelo, i->elemento.modelo);
        if (cmp < 0) {
            inserirANRec(raiz, v, avo, pai, i, i->esq);
        } else if (cmp > 0) {
            inserirANRec(raiz, v, avo, pai, i, i->dir);
        }
    }
}

/* trata casos antes da recursao e mantem raiz preta */
void inserirAN(NoAN **raiz, Veiculo v) {
    // essa parte inicial tratei separada porque com 1 ou 2 elementos ainda nao tem avo/bisavo
    if (*raiz == NULL) {
        *raiz = novoNoAN(v, 0);
    } else if ((*raiz)->esq == NULL && (*raiz)->dir == NULL) {
        int cmp = strcmp(v.modelo, (*raiz)->elemento.modelo);
        if (cmp < 0) {
            (*raiz)->esq = novoNoAN(v, 1);
        } else if (cmp > 0) {
            (*raiz)->dir = novoNoAN(v, 1);
        }
    } else if ((*raiz)->esq == NULL) {
        int cmp = strcmp(v.modelo, (*raiz)->elemento.modelo);
        if (cmp < 0) {
            (*raiz)->esq = novoNoAN(v, 1);
        } else if (cmp > 0) {
            if (strcmp(v.modelo, (*raiz)->dir->elemento.modelo) < 0) {
                (*raiz)->esq = novoNoAN((*raiz)->elemento, 1);
                (*raiz)->elemento = v;
            } else {
                (*raiz)->esq = novoNoAN((*raiz)->elemento, 1);
                (*raiz)->elemento = (*raiz)->dir->elemento;
                (*raiz)->dir->elemento = v;
            }
            (*raiz)->esq->cor = 0;
            (*raiz)->dir->cor = 0;
        }
    } else if ((*raiz)->dir == NULL) {
        int cmp = strcmp(v.modelo, (*raiz)->elemento.modelo);
        if (cmp > 0) {
            (*raiz)->dir = novoNoAN(v, 1);
        } else if (cmp < 0) {
            if (strcmp(v.modelo, (*raiz)->esq->elemento.modelo) > 0) {
                (*raiz)->dir = novoNoAN((*raiz)->elemento, 1);
                (*raiz)->elemento = v;
            } else {
                (*raiz)->dir = novoNoAN((*raiz)->elemento, 1);
                (*raiz)->elemento = (*raiz)->esq->elemento;
                (*raiz)->esq->elemento = v;
            }
            (*raiz)->esq->cor = 0;
            (*raiz)->dir->cor = 0;
        }
    } else {
        inserirANRec(raiz, v, NULL, NULL, NULL, *raiz);
    }
    (*raiz)->cor = 0;
}

/* pesquisa o modelo mostrando o caminho */
int pesquisarAN(char *modelo, NoAN *atual) {
    int resp;
    if (atual == NULL) {
        resp = 0;
    } else if (strcmp(modelo, atual->elemento.modelo) == 0) {
        resp = 1;
    } else if (strcmp(modelo, atual->elemento.modelo) < 0) {
        printf("esq ");
        resp = pesquisarAN(modelo, atual->esq);
    } else {
        printf("dir ");
        resp = pesquisarAN(modelo, atual->dir);
    }
    return resp;
}

void caminharCentralAN(NoAN *atual) {
    if (atual != NULL) {
        caminharCentralAN(atual->esq);
        char out[1024];
        formatVeiculo(atual->elemento, out);
        printf("%s\n", out);
        caminharCentralAN(atual->dir);
    }
}

/* Remove \n e \r */
void tiraQuebra(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

int main() {
    int total = 0;
    Veiculo *todos = lerCsv("/tmp/veiculos.csv", &total);
    NoAN *raiz = NULL;

    int id;
    scanf("%d", &id);
    while (id != -1) {
        Veiculo *achou = buscarPorId(todos, total, id);
        if (achou != NULL) {
            inserirAN(&raiz, *achou);
        }
        scanf("%d", &id);
    }

    char linha[300];
    fgets(linha, 300, stdin);
    if (fgets(linha, 300, stdin) != NULL) {
        tiraQuebra(linha);
        while (strcmp(linha, "FIM") != 0) {
            printf("raiz ");
            int ok = pesquisarAN(linha, raiz);
            printf("%s\n", ok ? "SIM" : "NAO");
            if (fgets(linha, 300, stdin) == NULL) {
                break;
            }
            tiraQuebra(linha);
        }
    }

    caminharCentralAN(raiz);
    free(todos);
    return 0;
}