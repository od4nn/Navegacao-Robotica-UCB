#include "caminho.h"
#include <stdlib.h>
#include <stdio.h>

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

    return novo_caminho;
}

void DestruirCaminho(Caminho * C) {
}

Posicao * DeterminarFim(Caminho * C) {
    return NULL;
}

Posicao * HistoricoPosicoes(Caminho * C) {
    return NULL;
}

int CalcularDistanciaTotal(Caminho * C) {
    return -1;
}

double CalcularDistanciaGeometrica(Caminho * C) {
    return -1.0;
}

int CalcularDistanciaManhattan(Caminho * C) {
    return -1;
}

int ContarInstrucoes(Caminho * C) {
    return -1;
}