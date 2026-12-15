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
		void calcularDeltasSaida(vector <float> output);
		void calcularDeltasDerivados();
		void reiniciarNeuronios();
		void imprimirEstado();
		void apagarLigacoesEstaticas();
		void alterarCoeficienteAprendizagem(float coff);

		float coeficiente_aprendizagem;
		vector <Neuronio> neuronios;
};