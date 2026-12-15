#include <math.h>

float sigmoid(float num) 
{ 
	float sigma;

	sigma = (float) ( 1 / ( 1 + exp( - num ) ) );
	
	return sigma;
}

float maximo(float valor1, float valor2)
{
	if(valor1 >= valor2)
		return valor1;
	else
		return valor2;
}

float minimo(float valor1, float valor2)
{
	if(valor1 <= valor2)
		return valor1;
	else
		return valor2;
}