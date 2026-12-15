#include <vector>
#include "Camada.h"

using namespace std;

class RedeNeuronal 
{
	public:
		RedeNeuronal(unsigned int tamanho_input, unsigned tamanho_output, unsigned int alg);
		float testar(vector <float> input,vector <float> output,int modo);
		float treinar(vector <float> input, vector <float> output);
		float mediaErro(vector <float> output);
		float testarFicheiro(FILE *ficheiro,int modo);
		float treinarCaso(FILE *ficheiro);
		void aprenderFicheiroMemorizar(FILE *ficheiro);
		void aprenderFicheiroGeneralizar(FILE *ficheiro_treino,FILE *ficheiro_teste);
		void imprimirEstadoRede();
		vector <Camada> camadas;

	private:
		void unirCamadas(int x, int y);
		void reiniciarNeuronios();
		void introduzirEntrada(vector <float> input);
		void calcularSaida();
		void calcularErro(vector <float> output);
		void ajustarPesos(unsigned int alg);
		void guardarEstado();
		unsigned int algoritmo_aprendizagem;
};
