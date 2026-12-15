#include "Neuronio.h"
#include <iostream>
#include <math.h>
#include "constantes.h"

#define VERBOSE 0

/*
* @brief Construtor do objecto Neurónio
*/
Neuronio::Neuronio()
{
	entrada = 0;
	coeficiente_aprendizagem = 0.5;
	saida = 0;
	bias = 0;//(float) (rand()/(32767/2) - 1);
	delta_anterior = 0;
	delta = 0;
	momento = MOMENTO_INICIAL;
	momento_anterior = (float) 0;
	momento_maximo = MOMENTO_MAXIMO;
	momento_minimo = MOMENTO_MINIMO;
	variacao_peso = 0;
	variacao_peso_anterior = 0;
	n_mais = N_MAIS;
	n_menos = N_MENOS;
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
	entrada = 0;
	saida = 0;
	delta = 0;
	coeficiente_aprendizagem = COEFICIENTE_APRENDIZAGEM;
	momento = MOMENTO_INICIAL;
	variacao_peso = 0;
}

/*
* @brief Calcular o delta de um neurónio de output
* @param d Valor de saída desejado
*/
void Neuronio::calcularDeltasSaida(float d)
{
	delta = saida * (1 - saida) * (d - saida);
}

/*
* @brief Calcular o delta de um neurónio com base nos associados
*/
void Neuronio::calcularDeltasDerivados()
{
	float soma = 0;

	for(unsigned int z = 0; z < ligacoes.size(); z++)
		soma += ligacoes[z].second * ligacoes[z].first->delta;

	delta = saida * (1 - saida) * soma; 
}

/*
* @brief Ajusta os pesos de todas as ligações para a frente do neurónio
*/
void Neuronio::ajustarPesos(unsigned int alg)
{
	Neuronio * n;
	float deltas;
	unsigned int z;

	// RPROP (50x mais rápido que o Backpropagation)
	if(alg == RPROP)
	{
		for(z = 0; z < ligacoes.size(); z++)
		{
			n = ligacoes[z].first;
			
			deltas = n->delta_anterior * n->delta;

			if(deltas > 0)
			{
				n->momento = minimo(n->momento_anterior * n_mais,momento_maximo);
				n->variacao_peso = (-1) * sinal(n->delta) * n->momento;
				ligacoes[z].second += n->variacao_peso;
			}
			else
				if(deltas < 0)
				{
					n->momento = maximo(n->momento_anterior * n_menos,momento_minimo);
					ligacoes[z].second -= n->variacao_peso_anterior;
					n->delta = 0;
				}
				else
					if(deltas == 0)
					{
						n->variacao_peso = (-1) * sinal(n->delta) * n->momento;
						ligacoes[z].second += n->variacao_peso;
					}
		}
	}
	else
		// Backpropagation simples
		if(alg == BACKPROPAGATION)
		{
			for(z = 0; z < ligacoes.size(); z++)
				ligacoes[z].second += saida * ligacoes[z].first->coeficiente_aprendizagem * ligacoes[z].first->delta;
		}
}

void Neuronio::ajustarBias()
{
	bias += coeficiente_aprendizagem * delta;
}

void Neuronio::guardarEstado()
{
	momento_anterior = momento;
	delta_anterior = delta;
	variacao_peso_anterior = variacao_peso;
}


float sinal(float valor)
{
	if(valor > (float) 0.0)
		return 1.0;
	else
		if(valor < (float) 0.0)
			return -1.0;
		else
			return 0.0;
	return 0;
}

void Neuronio::limitarValor()
{
	saida = sigmoid(entrada + bias);
}



float sigmoid(float num) 
{ 
	float sigma;

	sigma = (float) ( 1 / ( 1 + exp( - (num) ) ) );
	
	return sigma;
}

float maximo(float valor1, float valor2)
{
	if(valor1 >= valor2)
		return valor1;
	else
		return valor2;
}

float minimo(float valor1, float valor2)
{
	if(valor1 <= valor2)
		return valor1;
	else
		return valor2;
}
