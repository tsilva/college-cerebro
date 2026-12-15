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
	bias = (float) (rand()/(32767/2) - 1);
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

/*
* @brief Imprime informações sobre o estado do neurónio
*/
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
* @brief Calcular o erro de um neurónio de output
* @param d Valor de saída desejado
*/
void Neuronio::calcularErroSaida(float d)
{
	delta = saida * (1 - saida) * (d - saida);
}

/*
* @brief Calcular o erro derivado de um neurónio a partir do erro dos neurónios associados da camada seguinte
*/
void Neuronio::calcularErroDerivado()
{
	float soma = 0;

	for(unsigned int z = 0; z < ligacoes.size(); z++)
		soma += ligacoes[z].second * ligacoes[z].first->delta;

	delta = saida * (1 - saida) * soma; 
}

/*
* @brief Ajusta os pesos de todas as ligações para a frente do neurónio
* @param alg Algoritmo de aprendizagem (0 = Backpropagation, 1 = RPROP)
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

/*
* @brief Ajusta os bias dos neuronios
*/
void Neuronio::ajustarBias()
{
	bias += coeficiente_aprendizagem * delta;
}

/*
* @brief Guarda as variáveis da época anterior necessárias para alguns algoritmos de aprendizagem
*/
void Neuronio::guardarEstado()
{
	momento_anterior = momento;
	delta_anterior = delta;
	variacao_peso_anterior = variacao_peso;
}


/*
* @brief Devolve o sinal de um valor
* @param valor Valor onde determinar o sinal
* @return Devolve -1 se menor que 0, 0 se igual a 0, 1 se maior que 0
*/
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


/*
* @brief Aplica o limitador à entrada do neurónio para activar a sua saida
*/
void Neuronio::limitarValor()
{
	saida = sigmoid(entrada + bias);
}


//********** PASSAR ESTA PARTE PARA matematica.cpp ***************

/*
* @brief Devolve o valor resultante da aplicação da função sigmoide
* @param num Valor a transformar
* @return Valor transformado
*/
float sigmoid(float num) 
{ 
	float sigma;

	sigma = (float) ( 1 / ( 1 + exp( - (num) ) ) );
	
	return sigma;
}

/*
* @brief Devolve o máximo de dois valores
* @param valor1,valor2 Valores a comparar
* @return Valor máximo
*/
float maximo(float valor1, float valor2)
{
	if(valor1 >= valor2)
		return valor1;
	else
		return valor2;
}

/*
* @brief Devolve o minimo de dois valores
* @param valor1,valor2 Valores a comparar
* @return Valor minimo
*/
float minimo(float valor1, float valor2)
{
	if(valor1 <= valor2)
		return valor1;
	else
		return valor2;
}
