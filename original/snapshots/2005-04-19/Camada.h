#include <vector>
#include "Neuronio.h"

using namespace std;

class Camada
{
	public:
		Camada(int numero);
		void propagarValores();
		void limitarValores();
		void ajustarPesos();
		void calcularDeltasSaida(float d);
		void calcularDeltasDerivados();
		void reiniciarNeuronios();

		vector <Neuronio> neuronios;
};