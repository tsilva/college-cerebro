#include <vector>
#include "math.h"

using namespace std;

//class Neuronio;

class Neuronio
{
	public:
		Neuronio();
		static float sigmoid(float num) { return (float)(1/(1+exp(-num)));}
		void ajustarPesos();
		void calcularDeltasSaida(float d);
		void calcularDeltasDerivados();
		void reiniciarNeuronio();

		vector < pair<Neuronio *, float> > ligacoes;
		float delta;
		float valor;
		float coeficiente_aprendizagem;
};