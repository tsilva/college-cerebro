#include <vector>
#include <map>
#include <math.h>
#include <time.h>
#include <iostream>
#include <stdlib.h>
#include "RedeNeuronal.h"
#include "constantes.h"

using namespace std;

void main() 
{
	FILE *f_treino;
	vector <unsigned int> nr_neuronios;
	unsigned int tamanho_input,tamanho_output;

	f_treino = fopen("soma.teste","r");
	fscanf(f_treino,"%d %d",&tamanho_input,&tamanho_output);
	fseek(f_treino,0,SEEK_SET);
	RedeNeuronal cerebro(tamanho_input,tamanho_output,BACKPROPAGATION);
	cerebro.camadas[1].alterarCoeficienteAprendizagem((float)0.2);
	cerebro.camadas[2].alterarCoeficienteAprendizagem((float)0.4);
	cerebro.camadas[3].alterarCoeficienteAprendizagem((float)0.6);
	cerebro.camadas[4].alterarCoeficienteAprendizagem((float)0.8);
	cerebro.aprenderFicheiro(f_treino);
	fclose(f_treino);

	f_treino = fopen("soma.teste","r");
	cerebro.testarFicheiro(f_treino);
	fclose(f_treino);
}