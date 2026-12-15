#include <vector>
#include <math.h>

using namespace std;

class Neuronio
{
	public:
		Neuronio();
		static float sigmoid(float num) { return (float)(1/(1+exp(-num)));}
		float valor;
		vector < pair<Neuronio *, float> > ligacoes;
		float delta;
};

Neuronio::Neuronio();

