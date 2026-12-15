#include <vector>
#include <map>
#include <math.h>
#include <time.h>
#include <iostream>
#include <stdlib.h>

#define COEFICIENTE_APRENDIZAGEM (float)(0.5)
#define EPOCAS 5000

using namespace std;

class Neuronio;

class Neuronio
{
	public:
		Neuronio();
		static float sigmoid(float num) { return (float)(1/(1+exp(-num)));}
		float valor;
		vector < pair<Neuronio *, float> > ligacoes;
		float delta;
};

class Camada
{
	public:
		Camada(int numero);
		void propagarValores();
		void limitarValores();
		vector <Neuronio> neuronios;
};

class RedeNeuronal 
{
	public:
		RedeNeuronal(vector <int> neuronios);
		void RedeNeuronal::treinar(vector <float> input, float d);
		void testar(vector <float> input);
		vector <Camada> camadas;
		void unirCamadas(int x, int y);
		void imprimirEstadoRede();
		void reiniciarNeuronios();
		void introduzirEntrada(vector <float> input);
		void calcularSaida();
		void calcularDeltas(float d);
		vector <float> devolverSaida();
		void ajustarPesos();
};

Neuronio::Neuronio()
{
	valor = 0;
	delta = 0;
}

void RedeNeuronal::unirCamadas(int x,int y)
{
	unsigned int iter1, iter2;

	for(iter1 = 0; iter1 < camadas[x].neuronios.size(); iter1++)
		for(iter2 = 0; iter2 < camadas[y].neuronios.size();iter2++)
			camadas[x].neuronios[iter1].ligacoes.push_back(pair <Neuronio *,float> (&camadas[y].neuronios[iter2],(float)(rand())/(32767/2) - 1));
}

void RedeNeuronal::reiniciarNeuronios()
{
	unsigned int x,y;

	for(x = 0; x < camadas.size(); x++)
		for(y = 0; y < camadas[x].neuronios.size(); y++)
		{
			camadas[x].neuronios[y].valor = 0;
			camadas[x].neuronios[y].delta = 0;
		}
}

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
			{
				cout << "\t\t" << "ligado com peso " << camadas[x].neuronios[y].ligacoes[z].second << endl;
			}
		}
	}

	cout << "------------------------------------------------------" << endl;
}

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
}


void RedeNeuronal::introduzirEntrada(vector <float> input)
{
	unsigned int x;

	// Inserir vector de treino na camada de entrada
	for(x = 0; x < input.size(); x++)
	{
		camadas[0].neuronios[x].valor = (float) input[x];
	}
}

void RedeNeuronal::calcularSaida()
{
	unsigned int x;

	// Propaga os valores até à camada de saída
	for(x = 0; x < (camadas.size() - 1); x++)
	{
		camadas[x].propagarValores();
		camadas[x+1].limitarValores();
		//imprimirEstadoRede();
	}
}

void RedeNeuronal::calcularDeltas(float d)
{
	int x;
	unsigned int y,z;
	float soma,valor,peso,delta;

	// Calcular deltas
	x = camadas.size()-1;

	while(x >= 0)
	{
		for(y = 0; y < camadas[x].neuronios.size(); y++)
		{
			valor = camadas[x].neuronios[y].valor;

			if(x == camadas.size()-1)
				camadas[x].neuronios[y].delta = valor * (1 - valor) * (d - valor);
			else
			{
				soma = 0;
				
				for(z = 0; z < camadas[x].neuronios[y].ligacoes.size(); z++)
				{
					peso = camadas[x].neuronios[y].ligacoes[z].second;
					delta = camadas[x].neuronios[y].ligacoes[z].first->delta;
					soma += peso * delta;
				}
				
				camadas[x].neuronios[y].delta = valor * (1 - valor) * soma; 

				/*if(x == 0) 
				{
					cout << "peso " << peso << endl;
					cout << "delta " << delta << endl;
					cout << "soma " << soma << endl;
					cout << "valor " << valor << endl;
					cout << "resultado " << camadas[x].neuronios[y].delta << endl;
				}*/
			}
		}

		x--;
	}
}

void RedeNeuronal::ajustarPesos()
{
	unsigned int x,y,z;

	// Recalcular pesos
	for(x = 0; x < camadas.size(); x++)
		for(y = 0; y < camadas[x].neuronios.size(); y++)
			for(z = 0; z < camadas[x].neuronios[y].ligacoes.size(); z++)
				camadas[x].neuronios[y].ligacoes[z].second += COEFICIENTE_APRENDIZAGEM * camadas[x].neuronios[y].ligacoes[z].first->valor * camadas[x].neuronios[y].ligacoes[z].first->delta;
}

void RedeNeuronal::treinar(vector <float> input, float d) 
{
	reiniciarNeuronios();
	introduzirEntrada(input);
	calcularSaida();
	calcularDeltas(d);
	ajustarPesos();
}

vector <float> RedeNeuronal::devolverSaida()
{
	unsigned int x;
	vector <float> saida;

	for(x = 0; x < camadas[camadas.size()-1].neuronios.size(); x++)
		saida.push_back(camadas[camadas.size()-1].neuronios[x].sigmoid(camadas[camadas.size()-1].neuronios[x].valor));

	return saida;
}

void RedeNeuronal::testar(vector <float> input) 
{
	unsigned int x;
	vector <float> teste;

	reiniciarNeuronios();

	introduzirEntrada(input);
	calcularSaida();

	teste = devolverSaida();

	for(x = 0; x < teste.size(); x++)
		cout << teste[x];
}

Camada::Camada(int numero)
{
	for(unsigned int x = 0; x < numero; x++)
		neuronios.push_back(Neuronio());
}

void Camada::limitarValores()
{
	for(unsigned int x = 0; x < neuronios.size(); x++)
		neuronios[x].valor = neuronios[x].sigmoid(neuronios[x].valor);
}

void Camada::propagarValores()
{
	unsigned int x, y;

	for(x = 0; x < neuronios.size(); x++)
		for(y = 0; y < neuronios[x].ligacoes.size(); y++)
			neuronios[x].ligacoes[y].first->valor += neuronios[x].valor * neuronios[x].ligacoes[y].second;
}

void main() 
{
	int numeros[3] = {2,3,1};
	vector <int> nr_neuronios(numeros,numeros+sizeof(numeros)/sizeof(int));
	vector <float> input;
	input.push_back(1);
	input.push_back(2);

	RedeNeuronal cerebro(nr_neuronios);

	cerebro.imprimirEstadoRede();

	// Treinar
	for (int i = 0; i < EPOCAS; i++) 
	{
		input[0] = 0.0; input[1] = 0.0; 
		cerebro.treinar(input,0.0);
		
		input[0] = 1.0; input[1] = 0.0; 
		cerebro.treinar(input,1.0);
		
		input[0] = 0.0; input[1] = 1.0;
		cerebro.treinar(input,1.0);
		
		input[0] = 1.0; input[1] = 1.0; 
		cerebro.treinar(input,0.0);

	
	}
	cerebro.imprimirEstadoRede();

	// Testar treino
	input[0] = 0.0; input[1] = 0.0;
	cout << "0,0 = "; cerebro.testar(input); cout << endl;
	input[0] = 1.0; input[1] = 0.0;
	cout << "0,1 = "; cerebro.testar(input); cout << endl;
	input[0] = 0.0; input[1] = 1.0;
	cout << "1,0 = "; cerebro.testar(input); cout << endl;
	input[0] = 1.0; input[1] = 1.0;
	cout << "1,1 = "; cerebro.testar(input); cout << endl;
}