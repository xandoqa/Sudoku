/* Sudoku com Backtracking em C
 * As fontes fui variando, mas grande parte deles
 * procurei e estudei pelo youtube ou procurando em sites e sempre pedia auxilios e para solucionar dúvidas com IA.
 * https://medium.com/@qwerty2323/sudoku-solver-c-recursive-implementation-backtracking-technique-415b42f9a24c
 * https://www.youtube.com/watch?v=VPVtlODPdPY
 * https://www.youtube.com/watch?v=0IAPZzGSbME&list=PLDN4rrl48XKpZkf03iYFl-O29szjTrs_O (me baseei bastante nesses vídeos, me ajudou bastante).
 * https://web.stanford.edu/class/cs106b-8/lectures/backtracking-optimization/Lecture13.pdf */

#include <stdio.h>

/*
 * Declarei board como uma variável GLOBAL, ou seja, ela existe e pode ser
 * acessada por qualquer função do programa sem precisar ser passada como
 * parâmetro. Isso simplifica o código pois valido() e resolver() enxergam
 * a mesma grade sem precisar recebê-la como argumento.
 *
 * É uma matriz 9x9 de inteiros — essencialmente uma tabela com 9 linhas
 * e 9 colunas. O valor 0 representa uma célula vazia que o algoritmo
 * precisará preencher. Os demais valores (1-9) são as pistas iniciais
 * do puzzle, que nunca são alteradas pelo algoritmo.
 *
 * Escolhi esse puzzle específico pois é um exemplo clássico muito usado
 * em materiais didáticos, o que facilita a conferência da solução.
 */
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
 * FUNÇÃO: valido()
 *
 * Objetivo: verificar se um número (num) pode ser inserido na posição
 * board[linha][coluna] sem violar nenhuma das três regras do Sudoku:
 *   1. O número não pode repetir na mesma linha
 *   2. O número não pode repetir na mesma coluna
 *   3. O número não pode repetir no bloco 3x3 ao qual a célula pertence
 *
 * Retorna 1 (verdadeiro em C) se a inserção é válida.
 * Retorna 0 (falso em C) se violar alguma regra.
 *
 * Em C não existe tipo booleano nativo — usamos int com convenção
 * 0 = falso e qualquer valor diferente de 0 = verdadeiro.
 *
 * Recebe três parâmetros:
 *   linha  → linha da célula que queremos testar (0 a 8)
 *   coluna → coluna da célula que queremos testar (0 a 8)
 *   num    → número candidato que queremos inserir (1 a 9)
 */
int valido(int linha, int coluna, int num) {

    /*
     * VERIFICAÇÃO 1 — Linha inteira
     *
     * Percorre todas as 9 colunas (j de 0 a 8) da linha recebida.
     * Se qualquer célula dessa linha já tiver o valor num,
     * retorna 0 imediatamente (regra violada).
     *
     * O j++ é um pós-incremento: usa o valor atual de j na expressão
     * e só depois incrementa. Equivale a j = j + 1 ao final de cada
     * iteração. Usei pós-incremento por ser o padrão em loops for em C,
     * sem diferença prática aqui já que o valor de j após o incremento
     * não é usado na mesma expressão.
     */
    for (int j = 0; j < 9; j++) {
        if (board[linha][j] == num)
            return 0;
    }

    /*
     * VERIFICAÇÃO 2 — Coluna inteira
     *
     * Percorre todas as 9 linhas (i de 0 a 8) da coluna recebida.
     * Agora é o índice de linha (i) que varia, enquanto coluna é fixo.
     * Se qualquer célula dessa coluna já tiver num, retorna 0.
     */
    for (int i = 0; i < 9; i++) {
        if (board[i][coluna] == num)
            return 0;
    }

    /*
     * VERIFICAÇÃO 3 — Bloco 3x3
     *
     * A grade é dividida em 9 blocos de 3x3. Precisamos descobrir
     * qual bloco a célula [linha][coluna] pertence e verificar
     * todos os 9 elementos desse bloco.
     *
     * Para encontrar o canto superior esquerdo do bloco usamos
     * divisão inteira. Em C, a divisão entre inteiros descarta
     * a parte decimal automaticamente:
     *
     *   linha = 4 → 4 / 3 = 1 (inteiro) → 1 * 3 = 3
     *   Ou seja, o bloco começa na linha 3.
     *
     * Os blocos ficam nas linhas/colunas: 0, 3 e 6.
     * Essa fórmula (x / 3) * 3 sempre retorna um desses três valores,
     * independente de qual célula dentro do bloco foi passada.
     *
     * Exemplo completo:
     *   linha=0 → 0/3=0 → 0*3=0 (bloco começa na linha 0)
     *   linha=4 → 4/3=1 → 1*3=3 (bloco começa na linha 3)
     *   linha=7 → 7/3=2 → 2*3=6 (bloco começa na linha 6)
     */
    int inicio_linha  = (linha / 3) * 3;
    int inicio_coluna = (coluna / 3) * 3;

    /*
     * Com o canto superior esquerdo conhecido, percorremos as
     * 3 linhas (i = 0,1,2) e 3 colunas (j = 0,1,2) do bloco.
     * inicio_linha + i e inicio_coluna + j formam os índices
     * absolutos de cada célula dentro do bloco na grade global.
     */
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[inicio_linha + i][inicio_coluna + j] == num)
                return 0;
        }
    }

    return 1; /* Passou pelas três verificações sem violação */
}

/*
 * FUNÇÃO: resolver()
 *
 * Objetivo: preencher todas as células vazias da grade usando
 * a estratégia de Backtracking (tentativa e retrocesso).
 *
 * Como funciona:
 *   1. Varre a grade célula por célula procurando um 0 (célula vazia)
 *   2. Ao encontrar, tenta inserir números de 1 a 9
 *   3. Para cada número, chama valido() para checar as regras
 *   4. Se válido, insere o número e chama resolver() recursivamente
 *      para tentar preencher o restante da grade
 *   5. Se a recursão falhar (retornar 0), desfaz a inserção
 *      (board = 0) e tenta o próximo número — isso é o BACKTRACK
 *   6. Se nenhum número de 1 a 9 funcionar, retorna 0 para
 *      sinalizar ao nível anterior que precisa retroceder também
 *   7. Se varreu toda a grade sem encontrar nenhum 0, a grade
 *      está completa e retorna 1 (solução encontrada)
 *
 * A recursão cria uma "pilha" de tentativas. Cada chamada de
 * resolver() cuida de uma célula. Quando trava, volta para a
 * chamada anterior que tenta o próximo número disponível.
 *
 * Retorna 1 se encontrou solução, 0 se não há solução possível.
 */
int resolver() {

    for (int linha = 0; linha < 9; linha++) {
        for (int coluna = 0; coluna < 9; coluna++) {

            if (board[linha][coluna] == 0) { /* Célula vazia encontrada */

                for (int num = 1; num <= 9; num++) {

                    if (valido(linha, coluna, num)) {
                        board[linha][coluna] = num;  /* Tentativa */

                        if (resolver())              /* Recursão */
                            return 1;

                        board[linha][coluna] = 0;    /* BACKTRACK: desfaz */
                    }
                }

                /*
                 * Se chegou aqui, nenhum número de 1 a 9 foi válido
                 * para essa célula. Isso significa que alguma escolha
                 * anterior está errada. Retorna 0 para forçar o
                 * retrocesso na chamada recursiva anterior.
                 */
                return 0;
            }
        }
    }

    /*
     * Se o duplo for percorreu toda a grade (9x9 = 81 células)
     * sem encontrar nenhum 0, significa que todas as células
     * estão preenchidas corretamente. Solução encontrada.
     */
    return 1;
}

/*
 * FUNÇÃO: imprimir()
 *
 * Objetivo: exibir a grade no terminal de forma legível,
 * com separadores visuais que destacam os 9 blocos 3x3.
 *
 * O operador % é o módulo — retorna o resto da divisão.
 * i % 3 == 0 é verdadeiro quando i é 0, 3 ou 6.
 * Excluímos i == 0 para não imprimir separador antes da primeira linha.
 * Isso produz separadores apenas entre os blocos (após linha 2 e 5).
 *
 * A mesma lógica se aplica às colunas com j % 3 == 0.
 *
 * printf com \n pula linha. printf sem \n continua na mesma linha.
 * O end=" " do Python equivale a não usar \n no printf em C.
 */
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

/*
 * FUNÇÃO: main()
 *
 * Ponto de entrada do programa em C. Todo programa C começa aqui.
 * Retorna 0 ao sistema operacional para indicar que terminou sem erro.
 *
 * Fluxo:
 *   1. Imprime o puzzle original
 *   2. Chama resolver() que modifica board diretamente (variável global)
 *   3. Se resolver() retornou 1, imprime a solução
 *   4. Se retornou 0, informa que não há solução
 */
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