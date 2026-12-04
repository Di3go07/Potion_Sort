#ifndef MATRIZ_H
#define MATRIZ_H

//criaMatriz() retorna a matriz do jogo
int** criarMatriz(int n);

//preencherMatriz(int** mtz) recebe uma matriz e preenche com as cores para os tubos, deixando os dois últimos tubos(colunas) vazios
int** preencherMatriz(int** mtz, int n);

//embaralharMatriz(int** mtz, int o, ind d) recebe entradas aleatorias e troca a posição para embaralhar a matriz e montar o jogo
int moveFrasco(int** mtz, int o, int d);

//carregaMatriz(int** mtz, FILE* fptr) recebe uma matriz e um arquivo, preenchendo as células com base na matriz do arquivo. Carrega um jogo
int** carregaMatriz(int** mtz, FILE* fptr);

//editaMatriz(int** mtz, int e, int s) recebe uma matriz e a função  pede o tubo de saída e de entrada. Verifica se está em condição de deslocamento, caso sim, altera a matriz.
int** editaMatriz(int** mtz, int n);

//validaMatriz(int** mtz, int n) recebe uma matriz e faz jogadas para verificar se o jogo tem resolução
int validaMatriz(int** mtz, int n);

//imprimeMatriz(int** mtz) recebe uma matriz na tela e a imprime
void imprimeMatriz(int** mtz, int n);

//limpaMatriz(int** mtz, m) recebe uma matriz e libera ela da memória
void limpaMatriz(int** mtz);

#endif
