#include <stdio.h>
#include <stdlib.h>
#include "custom.h"
#include "game.h"
#include "matriz.h"

int main(int argc, char *argv[]){
	char op;
	Jogo jogo = {0};
	do{
		limparTela();
		op = menu();

		switch(op){
			case 'N':
			case 'n':
				jogo = novoJogo();
				break;
			case 'C':
			case 'c':
                jogo = carregaJogo();
                break;
			case 'R':
			case 'r':
				visualizarRanking();
                break;
			case 'S':
			case 's':
				int s = salvarJogo(jogo);
                break;
			case 'A':
			case 'a':
				ajuda();
                break;
			case 'X':
			case 'x':
                break;
			default:
				printf("Opção invalída \n");
		}

		if(op != 'X' && op != 'x'){
			limparBuffer();
			mensagem("Voltando ao menu.");
		}
	}while(op != 'X' && op != 'x');

	limparTela();
	if(jogo.matriz != NULL) //limpa caso exista uma matriz criada
		limpaMatriz(jogo.matriz);
	printf("Obrigado por jogar!\n");
	return 0;
}
