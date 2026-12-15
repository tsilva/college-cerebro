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

void Camada::alterarCoeficienteAprendizagem(float coff)
{
	coeficiente_aprendizagem = coff;

	for(unsigned x = 0; x < neuronios.size(); x++)
		neuronios[x].coeficiente_aprendizagem = coeficiente_aprendizagem;
}

void Camada::imprimirEstado()
{
	unsigned int x,y;

	for(x = 0; x < neuronios.size(); x++)
	{
		neuronios[x].imprimirEstado();
		
		for(y = 0; y < neuronios[x].ligacoes.size(); y++)
			cout << "\t ligacoes com peso: " << neuronios[x].ligacoes[y].second << endl;
	}

}

void Camada::apagarLigacoesEstaticas()
{
	unsigned int y;

	for(y = 0; y < neuronios.size(); y++)
		neuronios[y].apagarLigacoesEstaticas();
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
void Camada::calcularDeltasSaida(vector <float> output)
{
	for(int y = 0; y < neuronios.size(); y++)
		neuronios[y].calcularDeltasSaida(output[y]);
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
		neuronios[x].saida = neuronios[x].sigmoid(neuronios[x].entrada);
}

/*
* @brief Propaga os valores de uma camada para a próxima
*/
void Camada::propagarValores()
{
	unsigned int x, y;

	for(x = 0; x < neuronios.size(); x++)
		for(y = 0; y < neuronios[x].ligacoes.size(); y++)
			neuronios[x].ligacoes[y].first->entrada += neuronios[x].saida * neuronios[x].ligacoes[y].second;

}
