#include <iostream>
#include <time.h>
#include "RedeNeuronal.h"

/*
* @brief Construtor da rede neuronal
* @param neuronios Cada posição do vector corresponde a uma camada, cada valor indica o número de neurónios nessa camada
*/
RedeNeuronal::RedeNeuronal(unsigned int tamanho_input, unsigned tamanho_output, unsigned int alg) 
{
	unsigned int x;
	
	srand((unsigned)(time(NULL)));

	camadas.push_back(Camada(tamanho_input));
	x = tamanho_input-((unsigned int)(tamanho_input-tamanho_output)/3);
	camadas.push_back(Camada(x));
	x-=((unsigned int)(tamanho_input-tamanho_output)/3);
	camadas.push_back(Camada(x));
	x-=((unsigned int)(tamanho_input-tamanho_output)/3);
	camadas.push_back(Camada(x));

	camadas.push_back(Camada(tamanho_output));

	// Unir todos os neurónios de cada camada a todos os neurónios da próxima camada
	for(x = 0; x < camadas.size()-1; x++)
		unirCamadas(x,x+1);

	algoritmo_aprendizagem = alg;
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
		camadas[x].imprimirEstado();
	}

	cout << "------------------------------------------------------" << endl;
}

/*
* @brief Introduz o vector de input na camada de entrada da rede neuronal
* @param input Vector de input
*/
void RedeNeuronal::introduzirEntrada(vector <float> input)
{
	// Inserir vector de treino na camada de entrada
	for(unsigned int x = 0; x < input.size(); x++)
		camadas[0].neuronios[x].entrada = (float) input[x];
}

/*
* @brief Calcula o vector de output relativo aos valores da camada de entrada
*/
void RedeNeuronal::calcularSaida()
{
	unsigned int x;

	for(x = 0; x < camadas[0].neuronios.size(); x++)
		camadas[0].neuronios[x].saida = camadas[0].neuronios[x].entrada;

	camadas[0].propagarValores();

	for(x = 1; x < (camadas.size() - 1); x++)
	{
		camadas[x].limitarValores();
		camadas[x].propagarValores();
	}
	
	camadas[x].limitarValores();
}

/*
* @brief Calcula os deltas para todos os neurónios (necessário para ajustar os pesos)
* @param d Valor de saída desejado
*/
void RedeNeuronal::calcularDeltas(vector <float> output)
{
	// Calcular deltas na camada de saída
	camadas[camadas.size()-1].calcularDeltasSaida(output);

	// Calcular deltas nas restantes camadas
	for(int x = camadas.size()-2; x > 0; x--)
		camadas[x].calcularDeltasDerivados();
}

/*
* @brief Ajusta os pesos da rede em função dos deltas préviamente calculados
*/
void RedeNeuronal::ajustarPesos(unsigned int alg)
{
	// Ajustar os pesos para todas as ligações de todas as camadas
	for(unsigned int x = 0; x < (camadas.size()-1); x++)
		camadas[x].ajustarPesos(algoritmo_aprendizagem);
}

/*
* @brief Ensina a rede a reconhecer um padrão
* @param input Padrão de input
* @param d Padrão de output respectivo
*/
float RedeNeuronal::treinar(vector <float> input, vector <float> output) 
{
	int x,y;

	// Iniciar
	reiniciarNeuronios(); 
	
	// Apresentar
	introduzirEntrada(input);

	calcularSaida();

	// Aprender
	calcularDeltas(output);

	for(x = 1; x < camadas.size(); x++)
		for(y = 0; y < camadas[x].neuronios.size(); y++)
			camadas[x].neuronios[y].ajustarBias();

	ajustarPesos(algoritmo_aprendizagem);
	guardarEstado();

	return mediaErro(output);
}

float RedeNeuronal::mediaErro(vector <float> output)
{
	float soma = 0;

	for(unsigned int x = 0; x < output.size(); x++)
		soma += (output[x] - camadas[camadas.size()-1].neuronios[x].saida)*(output[x] - camadas[camadas.size()-1].neuronios[x].saida);

	return soma / 2;
}

void RedeNeuronal::guardarEstado()
{
	for(unsigned int x = 0; x < camadas.size(); x++)
		camadas[x].guardarEstado();
}

/*
* @brief Imprime a resposta da rede neuronal a um padrão de input
* @param input Padrão de input
*/
void RedeNeuronal::testar(vector <float> input) 
{
	unsigned int x;

	// Iniciar
	reiniciarNeuronios();

	// Testar
	introduzirEntrada(input);
	calcularSaida();

	for(x = 0; x < input.size(); x++)
		cout << input[x] << " ";
	cout << " = ";

	for(x = 0; x < camadas[camadas.size()-1].neuronios.size(); x++)
	if(camadas[camadas.size()-1].neuronios[x].saida >= 0.5)
		cout << "1 ";
	else
		cout << "0 ";
	cout << endl;
}

void RedeNeuronal::aprenderFicheiro(FILE *ficheiro)
{
	float erro,temp;
	unsigned int contador,epocas = 0,tamanho_input,tamanho_output,y;
	vector <float> input,output;

	// Treinar
	erro = 1;
	while(erro > 0.06)
	{
		erro = 0;
		contador = 0;
		fscanf(ficheiro,"%d %d",&tamanho_input,&tamanho_output);
		while(!feof(ficheiro))
		{
			input.clear();
			output.clear();
			
			for(y = 0; y < tamanho_input; y++)
			{
				fscanf(ficheiro,"%f",&temp);
				input.push_back(temp);
			}

			for(y = 0; y < tamanho_output; y++)
			{
				fscanf(ficheiro,"%f",&temp);
				output.push_back(temp);
			}

			erro += treinar(input,output);
			contador++;
		}

		fseek(ficheiro,0,SEEK_SET);
		erro /= contador;
		epocas++;
		cout << "MSE = " << erro << endl;
	}

	cout << "Convergencia em " << epocas << " epocas" << endl;
}

void RedeNeuronal::testarFicheiro(FILE *ficheiro)
{
	unsigned int tamanho_input,tamanho_output;
	vector <float> input,output;
	unsigned int x;
	float temp;

	fscanf(ficheiro,"%d %d",&tamanho_input,&tamanho_output);
	//Testar
	while(!feof(ficheiro))
	{
		input.clear();
		
		for(x = 0; x < tamanho_input; x++)
		{
			fscanf(ficheiro,"%f",&temp);
			input.push_back(temp);
		}
		
		for(x = 0; x < tamanho_output; x++)
			fscanf(ficheiro,"%f",&temp);

		testar(input);
	}
}