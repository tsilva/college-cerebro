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

/**
* @brief Altera o coeficiente de aprendizagem para a camada
* @param Coeficiente de aprendizagem
*/
void Camada::alterarCoeficienteAprendizagem(float coff)
{
	coeficiente_aprendizagem = coff;

	for(unsigned x = 0; x < neuronios.size(); x++)
		neuronios[x].coeficiente_aprendizagem = coeficiente_aprendizagem;
}

/*
* @brief Imprime o estado actual de todos os neurónios da camada
*/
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
void Camada::calcularErroSaida(vector <float> output)
{
	for(int y = 0; y < neuronios.size(); y++)
		neuronios[y].calcularErroSaida(output[y]);
}

/*
* @brief Calcular os deltas derivados de uma camada com base nos da seguinte
*/
void Camada::calcularErroDerivado()
{
	for(int y = 0; y < neuronios.size(); y++)
		neuronios[y].calcularErroDerivado();
}

/*
* @brief Ajusta os pesos de uma camada em função do erro préviamente calculado
*/
void Camada::ajustarPesos(unsigned int alg)
{
	for(unsigned int y = 0; y < neuronios.size(); y++)
		neuronios[y].ajustarPesos(alg);
}

/**
* @brief Ajusta o valor fixo a ser somado à entrada de cada neurónio
*/
void Camada::ajustarBias()
{
	for(unsigned int y = 0; y < neuronios.size(); y++)
		neuronios[y].ajustarBias();
}

/*
* @brief Calcula a saída de todos os neurónios da camada
*/
void Camada::limitarValores()
{
	for(unsigned int x = 0; x < neuronios.size(); x++)
		neuronios[x].limitarValor();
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

/*
* @brief Pede aos neurónios da camada para guardarem o seu estado,
*        para ser usado pelo algoritmo de aprendizagem na próxima época
*/
void Camada::guardarEstado()
{
	for(unsigned int x = 0; x < neuronios.size(); x++)
		neuronios[x].guardarEstado();
}