#include "imagem.h"

Imagem imagem;

int main()
{

	int ponto=100 ;
	imagem.abrirBmp("aviao.bmp");
	printf("%d %d %d %d\n",imagem.largura,imagem.altura,imagem.numeroCores, imagem.numeroBits);
	printf("Inciio equalizador de Histograma...\n");
	imagem.equalizadorHistograma();
	printf("Fim equalizador\n");
	printf("Calculo do ponto de treshold");
	ponto=imagem.pontoTreshold();
	printf("Inicio treshold a %d\n",ponto);
	imagem.treshold(ponto);
	printf("Fim treshhold\n");
	imagem.gravarBmp("aviaogravado.bmp");

	return 0;
}