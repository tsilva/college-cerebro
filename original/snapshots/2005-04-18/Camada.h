#include <vector>
#include "Neuronio.h"

class Camada
{
	public:
		Camada(int numero);
		propagarValores();
		limitarValores();
		vector <Neuronio> neuronios;
};

Camada::Camada(int numero);
Camada::limitarValores();
Camada::propagarValores();