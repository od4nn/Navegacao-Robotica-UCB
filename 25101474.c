#include "caminho.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

static int ComandoValido(char c) {
    return c == 'N' || c == 'S' || c == 'L' || c == 'O';
}

static Comando * CriarComando (char comando) {
    Comando * novo = malloc(sizeof(Comando));

    if (novo == NULL) {
        printf("\nErro ao alocar memoria!");
        return NULL;
    }

    novo->Direcao = comando;
    novo->Proximo = NULL;

    return novo;
}

static Posicao * CriarPosicao (int x, int y) {
    Posicao * nova = malloc(sizeof(Posicao));

    if (nova == NULL) {
        printf("\nErro ao alocar memoria!");
        return NULL;
    }

    nova->X = x;
    nova->Y = y;
    nova->Proximo = NULL;

    return nova;
}

Caminho * InicializarCaminho(const char *Sequencia, int xInicial, int yInicial) {
    if (Sequencia == NULL) {
        return NULL;
    }

    Caminho * novo_caminho = malloc(sizeof(Caminho));

    if (novo_caminho == NULL) {
        printf("\nErro ao alocar memoria!");
        return NULL;
    }

    Posicao * posicao_inicial = CriarPosicao(xInicial, yInicial);

    if (posicao_inicial == NULL) {
        free(novo_caminho);
        return NULL;
    }

    novo_caminho->Inicio = posicao_inicial;
    novo_caminho->Historico = posicao_inicial;
    novo_caminho->Fim = posicao_inicial;

    novo_caminho->Instrucoes = NULL;
    novo_caminho->N = 0;

    int xAtual = xInicial;
    int yAtual = yInicial;

    int i = 0;

    Comando * ultimo_comando = NULL;

    while (Sequencia[i] != '\0') {
        if (!ComandoValido(Sequencia[i])) {
            DestruirCaminho(novo_caminho);

            return NULL;
        }

        Comando * novo_comando = CriarComando(Sequencia[i]);

        if (novo_comando == NULL) {
            DestruirCaminho(novo_caminho);
            return NULL;
        }

        if (novo_caminho->Instrucoes == NULL) {
            novo_caminho->Instrucoes = novo_comando;
        } else {
            ultimo_comando->Proximo = novo_comando;
        }

        ultimo_comando = novo_comando;
        novo_caminho->N++;

        switch (Sequencia[i]) {
            case 'N': {
                yAtual++;
                break;
            }
            case 'S': {
                yAtual--;
                break;
            }
            case 'L': {
                xAtual++;
                break;
            }
            case 'O': {
                xAtual--;
                break;
            }
        }

        Posicao * nova_posicao = CriarPosicao(xAtual, yAtual);

        if (nova_posicao == NULL) {
            DestruirCaminho(novo_caminho);
            return NULL;
        }

        novo_caminho->Fim->Proximo = nova_posicao;
        novo_caminho->Fim = nova_posicao;

        i++;
    }
    return novo_caminho;
}

void DestruirCaminho(Caminho * C) {
    if (C == NULL) {
        return;
    }

    Posicao * Atual = C->Historico;

    while (Atual != NULL) {
        Posicao * temp = Atual->Proximo;
        free(Atual);
        Atual = temp;
    }

    Comando * aux = C->Instrucoes;

    while (aux != NULL) {
        Comando * temp = aux->Proximo;
        free(aux);
        aux = temp;
    }

    free(C);
}

Posicao * DeterminarFim(Caminho * C) {
    if (C == NULL) {
        return NULL;
    }

    return C->Fim;
}

Posicao * HistoricoPosicoes(Caminho * C) {
    if (C == NULL) {
        return NULL;
    }

    return C->Historico;
}

int CalcularDistanciaTotal(Caminho * C) {
    if (C == NULL) {
        return -1;
    }

    return C->N;
}

double CalcularDistanciaGeometrica(Caminho * C) {
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL) {
        return -1.0;
    }

    int dx = C->Fim->X - C->Inicio->X;
    int dy = C->Fim->Y - C->Inicio->Y;

    return sqrt(dx * dx + dy * dy);
}

int CalcularDistanciaManhattan(Caminho * C) {
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL) {
        return -1;
    }

    int dx = abs(C->Fim->X - C->Inicio->X);
    int dy = abs(C->Fim->Y - C->Inicio->Y);

    return dx + dy;
}

int ContarInstrucoes(Caminho * C) {
    if (C == NULL) {
        return -1;
    }

    return C->N;
}