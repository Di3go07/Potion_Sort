#include "matriz.h"
#include "custom.h"
#include <stdlib.h>
#include <time.h>

#define TAM 3

int** criarMatriz(int n){
	int** matriz = malloc(4 * sizeof(int*));
	for(int i = 0; i < 4; i++)
		matriz[i] = calloc(n, sizeof(int));
	return matriz;
}

int** preencherMatriz(int** mtz, int n){
	int qnt_cores = n - 2;
	int qnt_posicoes = 4 * qnt_cores;
	int *cores = malloc(qnt_posicoes * sizeof(int));

	if (mtz == NULL || cores == NULL)
		return mtz;

	srand(time(NULL));

	for (int i = 0; i < 4; i++)
		for (int j = 0; j < n; j++)
			mtz[i][j] = 0;

	int pos = 0;
	for (int cor = 1; cor <= qnt_cores; cor++) {
		for (int i = 0; i < 4; i++)
			cores[pos++] = cor;
	}

	for (int i = qnt_posicoes - 1; i > 0; i--) {
		int j = rand() % (i + 1);
		int troca = cores[i];
		cores[i] = cores[j];
		cores[j] = troca;
	}

	pos = 0;
	for (int j = 0; j < qnt_cores; j++) {
		for (int i = 0; i < 4; i++)
			mtz[i][j] = cores[pos++];
	}

	free(cores);
	return mtz;
}

void imprimeMatriz(int **mtz, int n){
	printf("\n");
	for(int i = 0; i < 4; i++){ //imprime cada tubo
		for(int j = 0; j < n; j++){ //imprime cada nível de cor
			printf("\t"BOX_V"");

			int num = mtz[i][j];
			switch (num) { //imprime uma cor para da número
	    			case 1:
        				printf(FUNDO_VERMELHO " %*s " COR_RESET, TAM, "");
        				break;
    		 		case 2:
        				printf(FUNDO_VERDE " %*s " COR_RESET, TAM, "");
        				break;
    				case 3:
        				printf(FUNDO_AMARELO " %*s " COR_RESET, TAM, "");
        				break;
    				case 4:
        				printf(FUNDO_AZUL " %*s " COR_RESET, TAM, "");
		        		break;
    				case 5:
        				printf(FUNDO_MAGENTA " %*s " COR_RESET, TAM, "");
        				break;
    				case 6:
        				printf(FUNDO_CIANO " %*s " COR_RESET, TAM, "");
        				break;
    				case 7:
        				printf(FUNDO_BRANCO " %*s " COR_RESET, TAM, "");
        				break;
    				default:
        				printf(" %*s ", TAM, "");
        				break;
			}
			printf(""BOX_V"\t");
	}
		printf("\n");
	}
	for(int i = 0; i < n; i++){ //imprime a base de cada tubo
		printf("\t"BOX_IE"");
		for(int j = 0; j < TAM + 2; j++)
			printf(""BOX_H"");
		printf(""BOX_ID"\t");
	}
	printf("\n");
	for(int i = 0; i < n; i++){
	    printf("\t  F%d  \t",i+1);
	}
	printf("\n");
}

int** editaMatriz(int** mtz, int n){
	int valido, o, d, p1 = -1, p2 = -1;
	do{
		valido = 1;
		p1 = -1;
		p2 = -1;
		printf("Digite a movimentação dos frascos");
		printf(ESTILO_ITALICO" (Digite 0 para voltar ao menu)\n"COR_RESET);
		printf(ESTILO_NEGRITO "Digite os fracos de origem e destino: " COR_RESET);
		
		if(scanf("%d%d", &o, &d) != 2){
			if(feof(stdin))
				return NULL;
			limparBuffer();
			valido = 0;
			error("Movimento inválido!");
			limparTela();
			imprimeMatriz(mtz, n);
			continue;
		}

		if(o == 0 || d == 0){
            return NULL; //sai do jogo
        }

		if((o >= 1 && o <= n) && (d >= 1 && d <= n)){
			o--; //diminui um para o fraco remeter ao seu respectivo índice. Exemplo: F1 -> mtz[i][0]
			d--;
		} else {
			valido = 0;
            limparBuffer();
            error("Movimento inválido!");
			limparTela();
			imprimeMatriz(mtz, n);
		}

		if(valido){
			for(int i = 0; i < 4; i++)
				if(mtz[i][o] != 0){
					p1 = i;
					break;
				}
			for(int i = 3; i >= 0; i--)
				if(mtz[i][d] == 0){
			 		p2 = i;
					break;
				}
			if(p1 == -1 || p2 == -1){
				valido = 0;
				limparBuffer();
				error("Movimento inválido!");
				limparTela();
				imprimeMatriz(mtz, n);
			}else if(p2 != 3 && mtz[p2 + 1][d] != mtz[p1][o]){
					valido = 0;
                    limparBuffer();
                    error("Movimento inválido!");
					limparTela();
					imprimeMatriz(mtz, n);
			}else{
				mtz[p2][d] = mtz[p1][o];
				mtz[p1][o] = 0;
			}
		}
	}while(!valido);

	return mtz;
}

void limpaMatriz(int** mtz){
	for(int i = 0; i < 4; i++)
		free(mtz[i]);
	free(mtz);
}
