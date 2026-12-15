#include <vector>
#include "Camada.h"

using namespace std;

class RedeNeuronal 
{
	public:
		RedeNeuronal(vector <int> neuronios);
		void testar(vector <float> input);
		void treinar(vector <float> input, vector <float> output);
		void imprimirEstadoRede();
		unsigned int epocas_treino;

		void unirCamadas(int x, int y);
		void reiniciarNeuronios();
		void introduzirEntrada(vector <float> input);
		void calcularSaida();
		void calcularDeltas(vector <float> output);
		void ajustarPesos();
		void apagarLigacoesEstaticas();

		vector <Camada> camadas;
		vector <float> devolverSaida();
};
