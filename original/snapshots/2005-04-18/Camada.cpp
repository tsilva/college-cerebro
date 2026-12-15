#include "Camada.h"

Camada::Camada(int numero)
{
	for(unsigned int x = 0; x < numero; x++)
		neuronios.push_back(Neuronio());
}

Camada::limitarValores()
{
	for(unsigned int x = 0; x < neuronios.size(); x++)
		neuronios[x].valor = neuronios[x].sigmoid(neuronios[x].valor);
}

Camada::propagarValores()
{
	unsigned int x, y;

	for(x = 0; x < neuronios.size(); x++)
		for(y = 0; y < neuronios[x].ligacoes.size(); y++)
			neuronios[x].ligacoes[y].first->valor += neuronios[x].valor * neuronios[x].ligacoes[y].second;
}
