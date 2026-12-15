#include <vector>
#include "Neuronio.h"

using namespace std;

class Camada
{
	public:
		Camada(int numero);
		void propagarValores();
		void limitarValores();
		void ajustarPesos(unsigned int alg);
		void calcularDeltasSaida(vector <float> output);
		void calcularDeltasDerivados();
		void reiniciarNeuronios();
		void imprimirEstado();
		void alterarCoeficienteAprendizagem(float coff);
		void guardarEstado();

		float coeficiente_aprendizagem;
		vector <Neuronio> neuronios;
};