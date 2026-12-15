#include <vector>
#include "math.h"

using namespace std;

//class Neuronio;

class Neuronio
{
	public:
		Neuronio();
		void ajustarPesos(unsigned int alg);
		void calcularDeltasSaida(float d);
		void calcularDeltasDerivados();
		void reiniciarNeuronio();
		void imprimirEstado();
		void ajustarBias();
		void guardarEstado();
		void limitarValor();

		vector < pair<Neuronio *, float> > ligacoes;
		float delta;
		float delta_anterior;
		float momento;
		float momento_anterior;
		float momento_maximo;
		float momento_minimo;
		float n_mais;
		float n_menos;
		float variacao_peso;
		float variacao_peso_anterior;
		float entrada;
		float coeficiente_aprendizagem;
		float saida;
		float bias;

	private:
};

float sigmoid(float num);
float maximo(float valor1, float valor2);
float sinal(float valor);
float minimo(float valor1, float valor2);
