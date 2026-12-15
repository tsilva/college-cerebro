#include <math.h>
#include <time.h>
#include <iostream>
#include <stdlib.h>
#include <string>
#include <vector>
#include "RedeNeuronal.h"
#include "constantes.h"

using namespace std;

void criarFicheirosValidacao(FILE *ficheiro,FILE *f_treino,FILE *f_validacao);
unsigned int nrCasosTreino(FILE *ficheiro);

int main(int argc, char * argv[]) 
{
	FILE *f_validacao,*f_treino, *f_teste;
	vector <unsigned int> nr_neuronios;
	unsigned int tamanho_input,tamanho_output;

	if(argc == 1)
	{
		f_teste = fopen("estranho.treino","r");
		f_treino = fopen("temp.treino","w");
		f_validacao = fopen("temp.teste","w");
		criarFicheirosValidacao(f_teste,f_treino,f_validacao);
		fclose(f_treino);
		f_treino = fopen("temp.treino","r");
		f_validacao = fopen("temp.teste","r");
	}
	else
		if(argc == 3)
		{
			f_treino = fopen(argv[1],"r");
			f_teste = fopen(argv[2],"r");
		}
		else
		{
			cout << "errado poh!" << endl;
			return -1;
		}

	// Treinar a rede
	fscanf(f_treino,"%d %d",&tamanho_input,&tamanho_output);
	fseek(f_treino,0,SEEK_SET);
	RedeNeuronal cerebro(tamanho_input,tamanho_output,BACKPROPAGATION);
	cerebro.camadas[1].alterarCoeficienteAprendizagem((float)0.2);
	cerebro.camadas[2].alterarCoeficienteAprendizagem((float)0.4);
	cerebro.camadas[3].alterarCoeficienteAprendizagem((float)0.6);
	cerebro.camadas[4].alterarCoeficienteAprendizagem((float)0.8);
	cerebro.aprenderFicheiroGeneralizar(f_treino,f_validacao);
	//cerebro.aprenderFicheiroMemorizar(f_teste);

	// Testar a rede
	cerebro.testarFicheiro(f_teste,RESPOSTA);
	
	// Fechar os ficheiros
	fclose(f_teste);
	fclose(f_treino);
	fclose(f_validacao);

	return 0;
}

/**
* @brief Particiona um ficheiro de treino, num de treino e noutro de teste,
*		 ambos com casos escolhidos aleatóriamente a partir do primeiro
* @param ficheiro Ficheiro de treino completo
* @param f_treino Novo ficheiro de treino aleatório
* @param f_validacao Novo ficheiro de validação aleatório
*/
void criarFicheirosValidacao(FILE *ficheiro,FILE *f_treino,FILE *f_validacao)
{
	vector <string> casos;
	char buffer [300];
	bool treino = true;
	int tamanho_input,tamanho_output;
	unsigned int random;
	unsigned int W,N,n_validacao;
	float ropt;

	// Método para determinar o menor tamanho para o caso de treino (melhor generalização)
	fscanf(ficheiro,"%d %d",&tamanho_input,&tamanho_output);
	W = tamanho_input;
	N = nrCasosTreino(ficheiro);
	ropt = 1-((sqrt(2*W-1)-1)/(2*(W-1)));
	
	// A TIRAR!!!!
	ropt = (float) 0.60;
	
	n_validacao = (unsigned int)(N*ropt);

	fscanf(ficheiro,"%d %d",&tamanho_input,&tamanho_output);
	fprintf(f_treino,"%d %d\n",tamanho_input,tamanho_output);
	fprintf(f_validacao,"%d %d\n",tamanho_input,tamanho_output);

	// Ler os casos
	while(!feof(ficheiro))
	{
		fgets(buffer,300,ficheiro);
		casos.push_back(string(buffer));
	}

	// Separar os casos de validacao
	while(!casos.empty() && n_validacao > 0)
	{
		random = rand() % casos.size();
		if(casos[random].at(casos[random].size()-1) != '\n' && casos.size() > 1)
			fprintf(f_validacao,"%s\n",casos[random].c_str());
		else
			fprintf(f_validacao,"%s",casos[random].c_str());

		casos.erase(casos.begin()+random);
		n_validacao--;
	}

	// Separar os casos de treino
	while(!casos.empty())
	{
		random = rand() % casos.size();
		if(casos[random].at(casos[random].size()-1) != '\n' && casos.size() > 1)
			fprintf(f_treino,"%s\n",casos[random].c_str());
		else
			fprintf(f_treino,"%s",casos[random].c_str());
		casos.erase(casos.begin()+random);
	}

	// Voltar ao início dos ficheiros
	fseek(ficheiro,0,SEEK_SET);
	fseek(f_treino,0,SEEK_SET);
	fseek(f_validacao,0,SEEK_SET);
}

/**
* @brief Devolve o número de casos de treino presentes no ficheiro
* @param ficheiro Ficheiro de treino
* @return Número de casos de treino no ficheiro
*/
unsigned int nrCasosTreino(FILE *ficheiro)
{
	char buffer[300];
	unsigned int x = 0;

	// Ler os casos
	while(!feof(ficheiro))
	{
		fgets(buffer,300,ficheiro);
		x++;
	}
	
	fseek(ficheiro,0,SEEK_SET);
	return x;
}