#include "Neuronio.h"
#include <iostream>

/*
* @brief Construtor do objecto Neurónio
*/
Neuronio::Neuronio()
{
	valor = 0;
	delta = 0;
	coeficiente_aprendizagem = 0.5;
}

/*
* @brief Reinicia o neurónio
*/
void Neuronio::reiniciarNeuronio()
{
	valor = 0;
	delta = 0;
}

/*
* @brief Calcular o delta de um neurónio de output
* @param d Valor de saída desejado
*/
void Neuronio::calcularDeltasSaida(float d)
{
	delta = valor * (1 - valor) * (d - valor);
}


/*
* @brief Calcular o delta de um neurónio com base nos associados
*/
void Neuronio::calcularDeltasDerivados()
{
	float soma = 0,valor = 0,peso,delta;

	for(int z = 0; z < ligacoes.size(); z++)
	{
		peso = ligacoes[z].second;
		delta = ligacoes[z].first->delta;
		soma += peso * delta;
	}
				
	delta = valor * (1 - valor) * soma; 
}

/*
* @brief Ajusta os pesos de todas as ligações para a frente do neurónio
*/
void Neuronio::ajustarPesos()
{
	for(int z = 0; z < ligacoes.size(); z++)
	{
		//cout << "antes: " << ligacoes[z].second << endl;
		ligacoes[z].second += coeficiente_aprendizagem * ligacoes[z].first->valor * ligacoes[z].first->delta;
		//cout << "depois: " << ligacoes[z].second << endl;
	}
}
