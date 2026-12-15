#include <vector>
#include "Camada.h"

using namespace std;

class RedeNeuronal 
{
	public:
		RedeNeuronal(vector <int> neuronios);
		void testar(vector <float> input);
		void treinar(vector <float> input, float d);
		void imprimirEstadoRede();
		unsigned int epocas_treino;

	private:
		void unirCamadas(int x, int y);
		void reiniciarNeuronios();
		void introduzirEntrada(vector <float> input);
		void calcularSaida();
		void calcularDeltas(float d);
		void ajustarPesos();

		vector <Camada> camadas;
		vector <float> devolverSaida();
};
