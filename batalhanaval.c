#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define TAM_HABILIDADE 5

// Função para verificar sobreposição para navios
int verificaSobreposicao(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna) {
    if (linha < 0 || linha >= TAMANHO_TABULEIRO || coluna < 0 || coluna >= TAMANHO_TABULEIRO) {
        return 1;  // Fora do tabuleiro
    }
    if (tabuleiro[linha][coluna] == 3) {
        return 1;  // Posição já ocupada por navio
    }
    return 0;
}

// Função para posicionar navios no tabuleiro
int posicionarNavio(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna, int tamanho, char orientacao) {
    // orientacao: 'H' horizontal, 'V' vertical, 'D' diagonal principal, 'E' diagonal secundária (esquerda)
    for (int i = 0; i < tamanho; i++) {
        int l = linha;
        int c = coluna;
        if (orientacao == 'H') c += i;
        else if (orientacao == 'V') l += i;
        else if (orientacao == 'D') { l += i; c += i; }
        else if (orientacao == 'E') { l += i; c -= i; }
        if (verificaSobreposicao(tabuleiro, l, c)) {
            return 0; // falha por sobreposição ou fora dos limites
        }
    }
    for (int i = 0; i < tamanho; i++) {
        int l = linha;
        int c = coluna;
        if (orientacao == 'H') c += i;
        else if (orientacao == 'V') l += i;
        else if (orientacao == 'D') { l += i; c += i; }
        else if (orientacao == 'E') { l += i; c -= i; }
        tabuleiro[l][c] = 3;
    }
    return 1; // sucesso
}

// Função para construir a matriz cone (5x5)
void construirCone(int cone[TAM_HABILIDADE][TAM_HABILIDADE]) {
    // Imagina um cone apontando pra baixo, centrado no topo da matriz
    // Vamos fazer uma "pirâmide" invertida na matriz:
    // linha 0: posição central só (coluna 2)
    // linha 1: colunas 1,2,3
    // linha 2: colunas 0,1,2,3,4
    // linhas 3 e 4: zeros
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            cone[i][j] = 0;
        }
    }
    cone[0][2] = 1;
    for (int j = 1; j <= 3; j++) cone[1][j] = 1;
    for (int j = 0; j < TAM_HABILIDADE; j++) cone[2][j] = 1;
}

// Função para construir matriz cruz (5x5)
void construirCruz(int cruz[TAM_HABILIDADE][TAM_HABILIDADE]) {
    // Cruz com ponto de origem no centro (2,2)
    // linhas 0,2,4 colunas 2
    // linha 2 colunas 0 a 4
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            cruz[i][j] = 0;
        }
    }
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        cruz[i][2] = 1;  // coluna central toda
    }
    for (int j = 0; j < TAM_HABILIDADE; j++) {
        cruz[2][j] = 1;  // linha central toda
    }
}

// Função para construir matriz octaedro (losango) 5x5
void construirOctaedro(int octaedro[TAM_HABILIDADE][TAM_HABILIDADE]) {
    // losango com ponto central (2,2)
    // linhas:
    // 0: coluna 2
    // 1: colunas 1,2,3
    // 2: colunas 0,1,2,3,4
    // 3: colunas 1,2,3
    // 4: coluna 2
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            octaedro[i][j] = 0;
        }
    }
    octaedro[0][2] = 1;
    octaedro[4][2] = 1;
    for (int j = 1; j <= 3; j++) {
        octaedro[1][j] = 1;
        octaedro[3][j] = 1;
    }
    for (int j = 0; j < TAM_HABILIDADE; j++) {
        octaedro[2][j] = 1;
    }
}

// Função para sobrepor a matriz de habilidade no tabuleiro no ponto origem
void aplicarHabilidade(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int habilidade[TAM_HABILIDADE][TAM_HABILIDADE], int origemLinha, int origemColuna) {
    int meio = TAM_HABILIDADE / 2; // índice central da matriz de habilidade
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (habilidade[i][j] == 1) {
                int tabLinha = origemLinha + (i - meio);
                int tabColuna = origemColuna + (j - meio);
                // Verificar limites
                if (tabLinha >= 0 && tabLinha < TAMANHO_TABULEIRO &&
                    tabColuna >= 0 && tabColuna < TAMANHO_TABULEIRO) {
                    // Marcar área afetada, exceto onde já tem navio (3)
                    if (tabuleiro[tabLinha][tabColuna] != 3) {
                        tabuleiro[tabLinha][tabColuna] = 5;
                    }
                }
            }
        }
    }
}

int main() {
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO] = {0};

    // Posicionar navios do nível anterior
    // Apenas 2 horizontais e verticais para simplicidade
    posicionarNavio(tabuleiro, 1, 2, TAMANHO_NAVIO, 'H');
    posicionarNavio(tabuleiro, 5, 7, TAMANHO_NAVIO, 'V');
    posicionarNavio(tabuleiro, 3, 3, TAMANHO_NAVIO, 'D');
    posicionarNavio(tabuleiro, 6, 8, TAMANHO_NAVIO, 'E');

    // Matrizes de habilidades
    int cone[TAM_HABILIDADE][TAM_HABILIDADE];
    int cruz[TAM_HABILIDADE][TAM_HABILIDADE];
    int octaedro[TAM_HABILIDADE][TAM_HABILIDADE];

    construirCone(cone);
    construirCruz(cruz);
    construirOctaedro(octaedro);

    // Pontos de origem das habilidades no tabuleiro
    int origemConeLinha = 2, origemConeColuna = 3;
    int origemCruzLinha = 7, origemCruzColuna = 2;
    int origemOctaedroLinha = 5, origemOctaedroColuna = 5;

    // Aplicar habilidades
    aplicarHabilidade(tabuleiro, cone, origemConeLinha, origemConeColuna);
    aplicarHabilidade(tabuleiro, cruz, origemCruzLinha, origemCruzColuna);
    aplicarHabilidade(tabuleiro, octaedro, origemOctaedroLinha, origemOctaedroColuna);

    // Imprimir tabuleiro
    printf("Tabuleiro com navios (3) e areas de efeito das habilidades (5):\n");
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}
