#include <iostream>
#include <vetor>
#include <string>
#include <cstdint>
uint64_t elevar(int a, int b){
	for(int i = 0; i < b;i++){
		a = a * a;
	}
	return a;
}
uint64_t x = 0;
double radom(float min, float max,uint64_t semilla){
	uint64_t a = 1103515245;
	uint64_t c = 12345;
	static int ini = 0;
	if(!ini){
		uint64_t m = elevar(2,32);
		x = semilla;
		ini = 1;
	}
	x = (a * x + c) % m;
	double randint = min + ((double)x / m) * (max - min);
	return randint;
}
std::vector<std::vector<double>> colocar_pesos_random(int fil, int col){ // fil = FILAS, col = COLUMNAS
	std::vector<std::vector<double>> res(fil, std::vector<double> (col));
	uint64_t semilla = 1797790080;
	for(int f = 0; f < fil; f++){
		for(int c = 0; c < col;c++){
			res[f][c] = radom(-1,1, semilla);
		}
	}
	return res;
}

class network{
private:
	int c_capas;
	int c_pesos;
	int c_neuro;
	std::string funcion;
	std::vector<double> entradas;
	std::vector<double> salidas;
public:
	network(int c_c,int c_p, int c_n,std::string func, std::vector<double> x,std::vector<double> s){
		c_capas = c_c;c_pesos = c_p;c_neuro = c_n;funcion = func;entradas = x, salidas = s;
	}
	// FORMULA DE PROCESAR = W * X + S
	// #######- FUNCIONES -####### \\
	std::vector<double> procesar(std::vector<double> sesgos){
		std::vector<std::vector<double>> pesos_colocados = colocar_pesos_random(c_neuro,c_pesos);
		std::vector<double> final  = {};
		double actual = 0;
		for(int f = 0; f < c_neuro;f++){
			for(int c = 0; c < c_pesos; c++){
				actual += pesos_colocados[f][c] * entradas[f];
			}
			actual+=sesgos[f];
			final.push_back(actual);
		}
		return final;
	}

	// ############ FUNCIONES DE ACTIVACIÓN ############# \\
	std::vector<double> relu(std::vector<double> entry){
		for(size_t i = 0; i < entry.size();i++){
			if(entry[i] > 0){
				entry[i] = 0;
			}
		}
		return entry;
	}
};
int main(){


}
