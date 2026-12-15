#include "Neuronio.h"
#include <iostream>
#include <math.h>

#define VERBOSE 0

/*
* @brief Construtor do objecto Neurónio
*/
Neuronio::Neuronio()
{
	entrada = 0;
	delta = 0;
	coeficiente_aprendizagem = 0.5;
	saida = 0;
	bias = (float) (rand()/(32767/2) - 1);
	neuronio_estatico = false;
}

float Neuronio::sigmoid(float num) 
{ 
	float sigma;

	sigma = (float) ( 1 / ( 1 + exp( - (num + bias) ) ) );
	
	return sigma;
}

void Neuronio::apagarLigacoesEstaticas()
{
	for(unsigned int x = 0; x < ligacoes.size(); x++)
		if(ligacoes[x].first->neuronio_estatico)
			ligacoes.erase(ligacoes.begin()+x);
}

void Neuronio::imprimirEstado()
{
	cout << "Entrada = " << entrada << ", Saida = " << saida << ", Delta = " << delta <<  ", Bias = " << bias << endl;
}

/*
* @brief Reinicia o neurónio
*/
void Neuronio::reiniciarNeuronio()
{
	if(!neuronio_estatico)
	{
		entrada = 0;
		saida = 0;
	}
	else
	{
		entrada = 1;
		saida = 1;
	}

	delta = 0;
}

/*
* @brief Calcular o delta de um neurónio de output
* @param d Valor de saída desejado
*/
void Neuronio::calcularDeltasSaida(float d)
{
	delta = saida * (1 - saida) * (d - saida);
	
	if(VERBOSE)
		cout << "Calculando delta saída: " << delta << endl;
}

/*
* @brief Calcular o delta de um neurónio com base nos associados
*/
void Neuronio::calcularDeltasDerivados()
{
	float soma = 0;
	int z;

	for(z = 0; z < ligacoes.size(); z++)
		soma += ligacoes[z].second * ligacoes[z].first->delta;

	delta = saida * (1 - saida) * soma; 
	
	if(VERBOSE)
		cout << "Calculando delta derivado: " << delta << endl;
}

/*
* @brief Ajusta os pesos de todas as ligações para a frente do neurónio
*/
void Neuronio::ajustarPesos()
{
	for(int z = 0; z < ligacoes.size(); z++)
		ligacoes[z].second += coeficiente_aprendizagem * ligacoes[z].first->entrada * ligacoes[z].first->delta;
}

void Neuronio::ajustarBias()
{
//	cout << "Bias = " << bias << " + (" << coeficiente_aprendizagem << " * " << delta << ")" << endl;
	bias += coeficiente_aprendizagem * delta;
}
