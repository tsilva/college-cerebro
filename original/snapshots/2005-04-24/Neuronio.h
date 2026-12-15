#include <vector>
#include "math.h"

using namespace std;

//class Neuronio;

class Neuronio
{
	public:
		Neuronio();
		float sigmoid(float num);
		void ajustarPesos();
		void calcularDeltasSaida(float d);
		void calcularDeltasDerivados();
		void reiniciarNeuronio();
		void imprimirEstado();
		void ajustarBias();
		void Neuronio::apagarLigacoesEstaticas();

		vector < pair<Neuronio *, float> > ligacoes;
		float delta;
		float entrada;
		float coeficiente_aprendizagem;
		float saida;
		float bias;
		bool neuronio_estatico;
};