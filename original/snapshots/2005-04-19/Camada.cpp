#include "Camada.h"
#include <iostream>

/*
* @brief Construtor da camada de neurónios
* @param numero Número de neurónios na camada
*/
Camada::Camada(int numero)
{
	for(unsigned int x = 0; x < numero; x++)
		neuronios.push_back(Neuronio());
}

/*
* @brief Reinicia todos os neurónios da camada
*/
void Camada::reiniciarNeuronios()
{
	for(unsigned int y = 0; y < neuronios.size(); y++)
		neuronios[y].reiniciarNeuronio();
}

/*
* @brief Calcular os deltas da camada de output
* @param d Valor de saída desejado
*/
void Camada::calcularDeltasSaida(float d)
{
	for(int y = 0; y < neuronios.size(); y++)
		neuronios[y].calcularDeltasSaida(d);
}

/*
* @brief Calcular os deltas derivados de uma camada com base nos da seguinte
*/
void Camada::calcularDeltasDerivados()
{
	for(int y = 0; y < neuronios.size(); y++)
		neuronios[y].calcularDeltasDerivados();
}

/*
* @brief Ajusta os pesos de uma camada em função dos deltas préviamente calculados
*/
void Camada::ajustarPesos()
{
	for(unsigned int y = 0; y < neuronios.size(); y++)
		neuronios[y].ajustarPesos();
}

/*
* @brief Limita os valores dos neurónios de uma camada
*/
void Camada::limitarValores()
{
	for(unsigned int x = 0; x < neuronios.size(); x++)
		neuronios[x].valor = neuronios[x].sigmoid(neuronios[x].valor);
}


/*
* @brief Propaga os valores de uma camada para a próxima
*/
void Camada::propagarValores()
{
	unsigned int x, y;

	for(x = 0; x < neuronios.size(); x++)
		for(y = 0; y < neuronios[x].ligacoes.size(); y++)
		{
			if(x == 1 && y == 0)
				cout << "propagar valores: " << neuronios[x].ligacoes[y].second << endl;
			neuronios[x].ligacoes[y].first->valor += neuronios[x].valor * neuronios[x].ligacoes[y].second;
		}
}
