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
	int numeros[3] = {2,100,1};
	vector <int> nr_neuronios(numeros,numeros+sizeof(numeros)/sizeof(int));
	vector <float> input,output;
	input.push_back(1);
	output.push_back(1);

	RedeNeuronal cerebro(nr_neuronios);
	cerebro.camadas[1].alterarCoeficienteAprendizagem((float)0.15);
	cerebro.camadas[2].alterarCoeficienteAprendizagem((float)0.2);


	// Treinar
	for (int i = 0; i < 15000; i++) 
	{
  		input[0] = 0;input[1] = 0;output[0] = 0;
		cerebro.treinar(input,output);
		
  		input[0] = 1;input[1] = 0;output[0] = 1;
		cerebro.treinar(input,output);
		
  		/*input[0] = 0;input[1] = 1;output[0] = 1;
		cerebro.treinar(input,output);
		
  		input[0] = 1;input[1] = 1;output[0] = 1;
		cerebro.treinar(input,output);*/

	/*	//cout << "*******************************" << endl;
		//cout << "&/%&%&%&/ " << i << " época de treino " << "&/%&%&%&/" << endl;
		//cout << "************* 0,0 *************" << endl;
		input[0] = 0.0; input[1] = 0.0; 
		cerebro.treinar(input,0.0);

		//cout << "************* 1,0 *************" << endl;
		input[0] = 1.0; input[1] = 0.0; 
		cerebro.treinar(input,1.0);

		//cout << "************* 0,1 *************" << endl;
		input[0] = 0.0; input[1] = 1.0;
		cerebro.treinar(input,1.0);

		//cout << "************* 1,1 *************" << endl;
		input[0] = 1.0; input[1] = 1.0; 
		cerebro.treinar(input,0.0); */
	}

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