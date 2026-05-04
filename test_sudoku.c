/* Sudoku com Backtracking em C
 * As fontes fui variando, mas grande parte deles
 * procurei e estudei pelo youtube ou procurando em sites e sempre pedia auxilios e para solucionar dúvidas com IA.
 * https://medium.com/@qwerty2323/sudoku-solver-c-recursive-implementation-backtracking-technique-415b42f9a24c
 * https://www.youtube.com/watch?v=VPVtlODPdPY
 * https://www.youtube.com/watch?v=0IAPZzGSbME&list=PLDN4rrl48XKpZkf03iYFl-O29szjTrs_O (me baseei bastante nesses vídeos, me ajudou bastante).
 * https://web.stanford.edu/class/cs106b-8/lectures/backtracking-optimization/Lecture13.pdf */

#include <stdio.h>

/* Grade 9x9 — 0 representa células vazias */
int board[9][9] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

/*
 * Verifica se 'num' pode ser inserido em board[linha][coluna].
 * Retorna 1 se válido, 0 se viola alguma regra.
 */
int eh_valido(int linha, int coluna, int num) {

    /* Verifica a linha inteira */
    for (int j = 0; j < 9; j++) {
        if (board[linha][j] == num)
            return 0;
    }

    /* Verifica a coluna inteira */
    for (int i = 0; i < 9; i++) {
        if (board[i][coluna] == num)
            return 0;
    }

    /* Encontra o canto superior esquerdo do bloco 3x3
     * Exemplo: linha=4 → (4/3)*3 = 3 (bloco começa na linha 3) */
    int inicio_linha  = (linha / 3) * 3;
    int inicio_coluna = (coluna / 3) * 3;

    /* Verifica os 9 elementos do bloco */
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[inicio_linha + i][inicio_coluna + j] == num)
                return 0;
        }
    }

    return 1; /* Nenhuma violação encontrada */
}

/*
 * Função principal de backtracking — recursiva.
 * Percorre a grade procurando células vazias (valor 0).
 * Para cada vazia, tenta números de 1 a 9.
 * Se nenhum funcionar, retorna 0 (sinal para retroceder).
 */
int resolver() {

    for (int linha = 0; linha < 9; linha++) {
        for (int coluna = 0; coluna < 9; coluna++) {

            if (board[linha][coluna] == 0) { /* Célula vazia encontrada */

                for (int num = 1; num <= 9; num++) {

                    if (eh_valido(linha, coluna, num)) {
                        board[linha][coluna] = num;  /* Tentativa */

                        if (resolver())              /* Recursão */
                            return 1;

                        board[linha][coluna] = 0;    /* BACKTRACK: desfaz */
                    }
                }

                return 0; /* Nenhum número funcionou → retrocede */
            }
        }
    }

    return 1; /* Nenhuma célula vazia → solução encontrada */
}

/* Imprime a grade com separadores visuais para os blocos 3x3 */
void imprimir() {
    for (int i = 0; i < 9; i++) {
        if (i % 3 == 0 && i != 0)
            printf("------+-------+------\n");
        for (int j = 0; j < 9; j++) {
            if (j % 3 == 0 && j != 0)
                printf("| ");
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    printf("=== PUZZLE ===\n");
    imprimir();

    if (resolver()) {
        printf("\n=== SOLUCAO ===\n");
        imprimir();
    } else {
        printf("Sem solucao.\n");
    }

    return 0;
}