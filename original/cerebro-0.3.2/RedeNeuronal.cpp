#include <iostream>
#include <time.h>
#include "RedeNeuronal.h"
#include "constantes.h"

/*
* @brief Construtor da rede neuronal
* @param neuronios Cada posição do vector corresponde a uma camada, cada valor indica o número de neurónios nessa camada
*/
RedeNeuronal::RedeNeuronal(unsigned int tamanho_input, unsigned tamanho_output, unsigned int alg) 
{
	unsigned int x;
	
	srand((unsigned)(time(NULL)));


	// ********** AINDA NÃO ESCOLHE A MELHOR CONFIGURAÇÃO *****************+

	camadas.push_back(Camada(tamanho_input));
	x = tamanho_input-((unsigned int)(tamanho_input-tamanho_output)/3);
	camadas.push_back(Camada(x));
	x-=((unsigned int)(tamanho_input-tamanho_output)/3);
	camadas.push_back(Camada(x));
	x-=((unsigned int)(tamanho_input-tamanho_output)/3);
	camadas.push_back(Camada(x));

	//camadas.push_back(Camada(9));
	//camadas.push_back(Camada(7));
	//camadas.push_back(Camada(5));
	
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
* @brief Calcula os erro para todos os neurónios (necessário para ajustar os pesos)
* @param d Valor de saída desejado
*/
void RedeNeuronal::calcularErro(vector <float> output)
{
	// Calcular deltas na camada de saída
	camadas[camadas.size()-1].calcularErroSaida(output);

	// Calcular deltas nas restantes camadas
	for(int x = camadas.size()-2; x > 0; x--)
		camadas[x].calcularErroDerivado();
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
* @param d Padrão de output esperado
*/
float RedeNeuronal::treinar(vector <float> input, vector <float> output) 
{
	// Iniciar
	reiniciarNeuronios(); 
	
	// Apresentar
	introduzirEntrada(input);

	calcularSaida();

	// Aprender
	calcularErro(output);

	for(unsigned int x = 1; x < camadas.size(); x++)
		camadas[x].ajustarBias();

	ajustarPesos(algoritmo_aprendizagem);
	guardarEstado();

	return mediaErro(output);
}

/**
* @brief Devolve o MSE (mean squared error) actual
* @param output Resultado esperado
* @return MSE actual
*/
float RedeNeuronal::mediaErro(vector <float> output)
{
	float soma = 0;

	for(unsigned int x = 0; x < output.size(); x++)
		soma += (output[x] - camadas[camadas.size()-1].neuronios[x].saida)*(output[x] - camadas[camadas.size()-1].neuronios[x].saida);

	return soma / 2;
}

/**
* @brief Pede a todas as camadas para pedirem a todos os neurónios para guardarem o seu estado.
*		 O estado será usado pelo algoritmo de aprendizagem na próxima época
*/
void RedeNeuronal::guardarEstado()
{
	for(unsigned int x = 0; x < camadas.size(); x++)
		camadas[x].guardarEstado();
}

/*
* @brief Imprime a resposta da rede neuronal a um padrão de input
* @param input Padrão de input
* @param output Resultado esperado
* @return Devolve o MSE (mean squared error) do caso de teste
*/
float RedeNeuronal::testar(vector <float> input, vector <float> output, int modo) 
{
	unsigned int x;
	bool certo = true;
	float erro;

	// Iniciar
	reiniciarNeuronios();

	// Testar
	introduzirEntrada(input);
	calcularSaida();

	erro = mediaErro(output);

	if(modo == RESPOSTA)
	{

		// Imprimir o caso de input
		for(x = 0; x < input.size(); x++)
			cout << input[x] << " ";
		cout << " = ";

		// Imprimir o respectivo output obtido (já arredondado)
		for(x = 0; x < camadas[camadas.size()-1].neuronios.size(); x++)
		{
			if(camadas[camadas.size()-1].neuronios[x].saida >= 0.5)
			{
				camadas[camadas.size()-1].neuronios[x].saida = 1;
				cout << "1 ";
			}
			else
			{
				camadas[camadas.size()-1].neuronios[x].saida = 0;
				cout << "0 ";
			}
		}

		// Dizer se o resultado era ou não o esperado
		for(x = 0; x < camadas[camadas.size()-1].neuronios.size(); x++)
		{
			if(camadas[camadas.size()-1].neuronios[x].saida != output[x])
			{
				x = camadas[camadas.size()-1].neuronios.size();
				certo = false;
			}
		}
	
		if(certo)
			cout << " CERTO" << endl;
		else
			cout << " ERRADO" << endl;
	}

	return erro;
}

/**
* @brief Treina a rede com o ficheiro durante uma época
* @param ficheiro Ficheiro de treino
* @return Devolve o MSE (mean squared error) da rede para o ficheiro de treino
*/
float RedeNeuronal::treinarCaso(FILE *ficheiro)
{
	float erro = 0,temp;
	unsigned int contador = 0,y,tamanho_input,tamanho_output;
	vector <float> input,output;
	
	// Ler o tamanho do input e do output
	fscanf(ficheiro,"%d %d",&tamanho_input,&tamanho_output);
	
	// Treinar a rede com todos os casos contidos no ficheiro
	while(!feof(ficheiro))
	{
		input.clear();
		output.clear();

		// Ler o input
		for(y = 0; y < tamanho_input; y++)
		{
			fscanf(ficheiro,"%f",&temp);
			input.push_back(temp);
		}

		// Ler o output respectivo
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

	return erro;
}

/**
* @brief Ensina a rede a encontrar os padrões do arquivo de treino
* @param ficheiro Apontador para o arquivo de treino
*/
void RedeNeuronal::aprenderFicheiroMemorizar(FILE *ficheiro)
{
	float erro;
	unsigned int epocas = 0;

	// Treinar
	do
	{
		erro = treinarCaso(ficheiro);
		epocas++;
		cout << "MSE = " << erro << endl;
	}
	while(erro > 0.04);

	cout << "Convergencia em " << epocas << " epocas" << endl;
}

/**
* @brief Ensina a rede a generalizar um padrão pelo método "Early Stopping Method of Training"
* @param ficheiro_treino Apontador para o arquivo de treino
* @param ficheiro_teste Apontador para o arquivo de teste
*/
void RedeNeuronal::aprenderFicheiroGeneralizar(FILE *ficheiro_treino,FILE *ficheiro_teste)
{
	float erro = 2,temp;
	unsigned int epocas = 0;
	bool stop = false;

	// Enquanto o erro do caso de teste não for maior que o anterior, treinar
	while(!stop && epocas < 200)
	{
		treinarCaso(ficheiro_treino);
		epocas++;

		// De 5 em 5 épocas decidir se o treino para ou não
		if((epocas % 5) == 0)
		{
			temp = testarFicheiro(ficheiro_teste,SILENCIO);

			if(temp <= erro)
				erro = temp;
			else	
				stop = true;
		}
	}

	cout << "Convergencia em " << epocas << " epocas" << endl;
}

/**
* @brief Testa a rede neuronal com um ficheiro de teste
* @param ficheiro Apontador para um ficheiro de teste
* @param modo Modo de teste (SILENCIO,RESPOSTA)
*/
float RedeNeuronal::testarFicheiro(FILE *ficheiro,int modo)
{
	unsigned int tamanho_input,tamanho_output,x,contador = 0;
	vector <float> input,output;
	float temp, erro = 0;

	fseek(ficheiro,0,SEEK_SET);

	// Ler o tamanho do input e do output
	fscanf(ficheiro,"%d %d",&tamanho_input,&tamanho_output);
	
	// Percorrer todo o ficheiro de teste
	while(!feof(ficheiro))
	{
		input.clear();
		output.clear();
		
		// Ler o caso de input 
		for(x = 0; x < tamanho_input; x++)
		{
			fscanf(ficheiro,"%f",&temp);
			input.push_back(temp);
		}

		// Ler o caso de output	
		for(x = 0; x < tamanho_output; x++)
		{
			fscanf(ficheiro,"%f",&temp);
			output.push_back(temp);
		}
		
		contador++;
		erro += testar(input,output,modo);
	}

	// Voltar ao inicio do ficheiro
	fseek(ficheiro,0,SEEK_SET);
	
	return erro/contador;
}