#include <iostream>
#include <time.h>
#include "RedeNeuronal.h"

/*
* @brief Construtor da rede neuronal
* @param neuronios Cada posição do vector corresponde a uma camada, cada valor indica o número de neurónios nessa camada
*/
RedeNeuronal::RedeNeuronal(vector <int> neuronios) 
{
	unsigned int x;
	
	srand((unsigned)(time(NULL)));

	// Criar os neurónios de cada camada
	for(x = 0; x < neuronios.size(); x++)
		camadas.push_back(Camada(neuronios[x]));

	// Unir todos os neurónios de cada camada a todos os neurónios da próxima camada
	for(x = 0; x < neuronios.size()-1; x++)
		unirCamadas(x,x+1);

	epocas_treino = 100000;
}

/*
* @brief Une todos os neurónios da camada x a todos os neurónios da camada y
* @param x Número da camada inicial
* @param y Número da camada final
*/
void RedeNeuronal::unirCamadas(int x,int y)
{
	unsigned int iter1, iter2;

	for(iter1 = 0; iter1 < camadas[x].neuronios.size(); iter1++)
		for(iter2 = 0; iter2 < camadas[y].neuronios.size();iter2++)
			camadas[x].neuronios[iter1].ligacoes.push_back(pair <Neuronio *,float> (&camadas[y].neuronios[iter2],(float)(rand())/(32767/2) - 1));
}

/*
* @brief Reinicia todos os neurónios da rede neuronal
*/
void RedeNeuronal::reiniciarNeuronios()
{
	for(unsigned int x = 0; x < camadas.size(); x++)
		camadas[x].reiniciarNeuronios();
}

/*
* @brief Imprime a configuração actual da rede
*/
void RedeNeuronal::imprimirEstadoRede()
{

	cout << "------------------------------------------------------" << endl;

	for(int x = 0; x < camadas.size(); x++)
	{
		cout << "Camada nr: " << x << endl;

		for(int y = 0; y < camadas[x].neuronios.size(); y++)
		{
			cout << "\t" << "Neuronio " << y << ": " << (float) camadas[x].neuronios[y].valor << endl;
			for(int z = 0; z < camadas[x].neuronios[y].ligacoes.size(); z++)
				cout << "\t\t" << "ligado com peso " << camadas[x].neuronios[y].ligacoes[z].second << endl;
		}
	}

	cout << "------------------------------------------------------" << endl;
}

/*
* @brief Introduz o vector de input na camada de entrada da rede neuronal
* @param input Vector de input
*/
void RedeNeuronal::introduzirEntrada(vector <float> input)
{
	unsigned int x;

	// Inserir vector de treino na camada de entrada
	for(x = 0; x < input.size(); x++)
		camadas[0].neuronios[x].valor = (float) input[x];
}

/*
* @brief Calcula o vector de output relativo aos valores da camada de entrada
*/
void RedeNeuronal::calcularSaida()
{
	unsigned int x;

	// Propaga os valores até à camada de saída
	for(x = 0; x < (camadas.size() - 1); x++)
	{
		camadas[x].propagarValores();
		camadas[x+1].limitarValores();
	}
}

/*
* @brief Calcula os deltas para todos os neurónios (necessário para ajustar os pesos)
* @param d Valor de saída desejado
*/
void RedeNeuronal::calcularDeltas(float d)
{
	// Calcular deltas na camada de saída
	camadas[camadas.size()-1].calcularDeltasSaida(d);

	// Calcular deltas nas restantes camadas
	for(int x = camadas.size()-1; x >=0; x--)
		camadas[x].calcularDeltasDerivados();
}

/*
* @brief Ajusta os pesos da rede em função dos deltas préviamente calculados
*/
void RedeNeuronal::ajustarPesos()
{
	// Ajustar os pesos para todas as ligações de todas as camadas
	for(unsigned int x = 0; x < camadas.size(); x++)
		camadas[x].ajustarPesos();
}

/*
* @brief Ensina a rede a reconhecer um padrão
* @param input Padrão de input
* @param d Padrão de output respectivo
*/
void RedeNeuronal::treinar(vector <float> input, float d) 
{
	// Iniciar
	reiniciarNeuronios(); 
	
	// Apresentar
	introduzirEntrada(input);
	calcularSaida();

	// Aprender
	calcularDeltas(d);
	ajustarPesos();
}

/*
* @brief Devolve o vector que se encontra na camada de saída
* @return Vector de saída
*/
vector <float> RedeNeuronal::devolverSaida()
{
	vector <float> saida;

	for(unsigned int x = 0; x < camadas[camadas.size()-1].neuronios.size(); x++)
		saida.push_back(camadas[camadas.size()-1].neuronios[x].sigmoid(camadas[camadas.size()-1].neuronios[x].valor));

	return saida;
}

/*
* @brief Imprime a resposta da rede neuronal a um padrão de input
* @param input Padrão de input
*/
void RedeNeuronal::testar(vector <float> input) 
{
	unsigned int x;
	vector <float> teste;

	// Iniciar
	reiniciarNeuronios();

	// Testar
	introduzirEntrada(input);
	calcularSaida();

	// Verificar
	teste = devolverSaida();

	for(x = 0; x < teste.size(); x++)
		cout << teste[x];
}
