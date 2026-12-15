#include <vector>
#include "Camada.h"

using namespace std;

class RedeNeuronal 
{
	public:
		RedeNeuronal(unsigned int tamanho_input, unsigned tamanho_output, unsigned int alg);
		void testar(vector <float> input);
		float treinar(vector <float> input, vector <float> output);
		void imprimirEstadoRede();;
		float mediaErro(vector <float> output);
		void aprenderFicheiro(FILE *ficheiro);
		void testarFicheiro(FILE *ficheiro);
		vector <Camada> camadas;

	private:
		void unirCamadas(int x, int y);
		void reiniciarNeuronios();
		void introduzirEntrada(vector <float> input);
		void calcularSaida();
		void calcularDeltas(vector <float> output);
		void ajustarPesos(unsigned int alg);
		void guardarEstado();
		unsigned int algoritmo_aprendizagem;
};
