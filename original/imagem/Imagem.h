// Imagem.h: interface da class Imagem
//
//////////////////////////////////////////////////////////////////////
#if !defined(DEFINICAO_IMAGEM_H)
#define DEFINICAO_IMAGEM_H

#include <vector>
#include <algorithm>
#include <stdio.h>
#include <stdlib.h>

#define MAX_ALTURA 768
#define MAX_LARGURA 1024
#define MAX_CORES 256

using namespace std;

class Cor
{
public:
	int indice;
	unsigned char R;
	unsigned char G;
	unsigned char B;
};

class Linha
{
public:
	Cor pixel[MAX_LARGURA];	
};

class Imagem  
{
public:
	Imagem();
	virtual ~Imagem();

	int largura;
	int altura;

	long numeroCores;
	int numeroBits;

	Cor cores[MAX_CORES];

	int devolvePixel(int x, int y);
	Cor devolveCorPixel(int x, int y);
	void alteraPixel(int x, int y, long cor);
	void alteraCorPixel(int x, int y, char R, char G, char B);
	void alteraCor(int cor, char R, char G, char B);
	Cor devolveCor(int cor);

	// Filtros e Alteradores
	void equalizadorHistograma();
	void treshold(int ponto);
	int pontoTreshold();

	// Manipular BMP's
	int abrirBmp(char *nomeFicheiro);
	void gravarBmp(char *nomeFicheiro);
private:
	long numeroCoresPorBits(int bits);
	void inserir_info (FILE * ficheiro,long tamanho,int num_bytes);
	long retirar_info (FILE * ficheiro,int num_bytes);
	unsigned char componenteCinzento(char R, char G, char B);
	
	Linha linhas[MAX_ALTURA];
	void carregarPaleta(FILE * ficheiro, int numCores);

	void novoPixel(int x, int y, int cor);
};
#endif
