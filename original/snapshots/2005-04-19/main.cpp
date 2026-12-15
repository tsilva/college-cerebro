#include <vector>
#include <map>
#include <math.h>
#include <time.h>
#include <iostream>
#include <stdlib.h>
#include "RedeNeuronal.h"

using namespace std;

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
	for (int i = 0; i < cerebro.epocas_treino; i++) 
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