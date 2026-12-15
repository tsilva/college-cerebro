#include <vector>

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

void RedeNeuronal::unirCamadas(int x,int y);
void RedeNeuronal::reiniciarNeuronios();
void RedeNeuronal::imprimirEstadoRede();
RedeNeuronal::RedeNeuronal(vector <int> neuronios);
void RedeNeuronal::introduzirEntrada(vector <float> input);
void RedeNeuronal::calcularSaida();
void RedeNeuronal::calcularDeltas(float d);
void RedeNeuronal::ajustarPesos();
void RedeNeuronal::treinar(vector <float> input, float d);
vector <float> RedeNeuronal::devolverSaida();
void RedeNeuronal::testar(vector <float> input);
