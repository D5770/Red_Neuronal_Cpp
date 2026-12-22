#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <type_traits>
template <typename T>
double sum(const T& prop){
	double result = 0;
	if constexpr(std::is_same_v<T, std::vector<std::vector<double>>>){
		for(std::size_t f = 0; f < prop.size();f++){
			for(std::size_t c = 0; c < prop[f].size();c++){
				result += prop[f][c];
			}
		}
	}else if constexpr(std::is_same_v<T, std::vector<double>>){
		for(std::size_t i = 0; i < prop.size();i++){
			result += prop[i];
		}
	}
	return result;
}
uint64_t elevar(uint64_t a, int b){
	uint64_t a2 = a;
	if(b <= 0) return 1;
	for(int i = 0; i < b - 1;i++){
		a = a * a2;
	}
	return a;
}
uint64_t x = 0;
double radom(float min, float max,uint64_t semilla){
	uint64_t a = 1103515245;
	uint64_t c = 12345;
	static uint64_t m = 0;
	static int ini = 0;
	if(!ini){
		m = elevar(2,32);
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
	std::vector<std::vector<std::vector<double>>> p_capas;
	int c_capas;
	int c_pesos;
	int c_neuro;
	std::string funcion;
	std::vector<double> entradas;
	std::vector<double> salidas;
public:
	network(int c_c,int c_p, int c_n,std::string func, std::vector<double> x,std::vector<double> s){
		c_capas = c_c;c_pesos = c_p;c_neuro = c_n;funcion = func;entradas = x, salidas = s;
		p_capas = agregar();
	}
	// FORMULA DE PROCESAR = W * X + S
	// #######- FUNCIONES -####### 

	std::vector<std::vector<std::vector<double>>> agregar(){
		std::vector<std::vector<std::vector<double>>> p_capas = {}; // CAPAS CON PESOS
		for(int i = 0; i < c_capas;i++){
			std::vector<std::vector<double>> pesos_colocados = colocar_pesos_random(c_neuro,c_pesos);
			p_capas.push_back(pesos_colocados);
		}
		return p_capas;
	}

	std::vector<double> procesar(std::vector<double> sesgos){
		std::vector<double> final  = {};
		double actual = 0;
		for(int cc = 0; cc < c_capas;cc++){
			for(int f = 0; f < c_neuro;f++){
				for(int c = 0; c < c_pesos; c++){
					actual += p_capas[cc][f][c] * entradas[c];
				}
				actual+=sesgos[f];
				final.push_back(actual);
			}
		}
		return final;
	}

	// ############ FUNCIONES DE ACTIVACIÓN #############
	std::vector<double> relu(std::vector<double> entry){
		for(size_t i = 0; i < entry.size();i++){
			if(entry[i] < 0){
				entry[i] = 0;
			}
		}
		return entry;
	}
	// ############### DERIVADAS ###################
	std::vector<double> relu_derivada(std::vector<double> prediccion){
		for(int i = 0; i < prediccion.size();i++){
			if(prediccion[i] <= 0){
				prediccion[i] = 0;
			}else if(prediccion[i] > 0) prediccion[i] = 1;
		}
		return prediccion;
	}
	std::vector<double> none_derivada(std::vector<double> prediccion){
		for(int i = 0; i < prediccion.size();i++){
			prediccion[i] = 1;
		}
		return prediccion;
	}

	// ######################### ENTRENAR #####################
	void entrenar(std::vector<double> prediccion, std::vector<double> sesgos){
		// ### CALCULAR ERROR ### //
		for(int i = 0; i < prediccion.size();i++){
			std::vector<double> errores = {};
				double error = prediccion[i] - salidas[i];
				errores.push_back(error);
			}

		// ### DERIVADA ### //
		std::vector<double> pre_derivada = {};
		switch (funcion) {
			case "ReLU":
				pre_derivada = relu_derivada(prediccion);
				break;
			case "NONE":
				pre_derivada = none_derivada(prediccion);
				break;
			default:
				std::cout<<"Pedazo de down\n";
				return -512;
		}
		// ### CONSEGUÍR EL 'DELTA' DE LA SALIDA ### //
		double delta_salida = errores[errores.size() - 1] * pre_derivada[pre_derivada.size() - 1]
		// ### DELTA OCULTAS ### //
		// AQUI USAREMOS  P_CAPAS
		double actual = 0;
		std::vector<double> sumado = {};
		std::vector<std::vector<double>> pre_suma = {};
		for(int cc = p_capas.size() - 2; cc > 0;cc--){
			for(int f = c_neuronas.size() - 1; f > 0;f--){
				for(int c = c_pesos.size - 1; c > 0;c--){
					double error_prop;
					if(cc == p_capas - 1)
						error_prop = p_capas[cc][f][c] * delta_salida;
						pre_suma.push_back(error_prop);
					error_prop = p_capas[cc][f][c] * pre_suma[cc-1][c];
					pre_suma.push_back(error_prop);
				}
			}
			actual = sum(pre_suma);
			sumado.push_back(actual);
			pre_suma.clear();
		}

		// ACTUALIZAR SESGOS
		double lr = 0.00001; // LEARNING RATE DE PRUEBA (DESPUES HARÉ QUE SE PUEDA ELEGIR)
		double suma_deltas = sum(sumado);
/*
		for(int i = 0; i < sesgos.size();i++){
			sesgos[i] -= (lr * sumado);
		}
*/

		// ACTUALIZAR PESOS GGS
		std::vector<double> deltas = sumado;
		deltas.push_back(delta_salidas);
		for(int cc = 0; cc < p_capas.size();cc++){
			for(int f = 0; f < c_neuro;f++){
				sesgos[f] -= (lr * sumado);
				for(int c = 0; c < c_pesos;c++){
					if(cc == 0){
						p_capas[cc][f][c] = p_capas[cc][f][c] - (lr * deltas[c] * entradas[c]);
					}else if(cc > 0){
						p_capas[cc][f][c] = p_capas[cc][f][c] - (lr * deltas[c] * prediccion[c]);
					}
				}
			}
		}



	}
};
int main(){
	std::vector<double> x = {-40.0, -10.0, 0.0, 10.0, 20.0, 25.0, 30.0, 37.0, 50.0, 100.0};
	std::vector<double> s = {-40.0, 14.0, 32.0, 50.0, 68.0, 77.0, 86.0, 98.6, 122.0, 212.0};
	network red(1,1,10,"NONE",x,s);
	std::vector<double> sesgos = {0.32};
	std::vector<double> procesada = red.procesar(sesgos);
	for(int i = 0;i < procesada.size();i++){
		std::cout<<procesada[i]<<"\n";
//		std::cout<<procesada.size()<<"\n";
	}
	return 0;
}
