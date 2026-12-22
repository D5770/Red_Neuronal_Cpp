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
	std::vector<double> salidas;
	std::vector<double> sesgos;
public:
	std::vector<double> entradas;
	network(int c_c,int c_p, int c_n,std::string func, std::vector<double> x,std::vector<double> s, std::vector<double> ses){
		c_capas = c_c; c_pesos = c_p; c_neuro = c_n; funcion = func; entradas = x; salidas = s;
		p_capas = agregar();sesgos = ses;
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

	std::vector<double> procesar(){
		std::vector<double> salida_actual = entradas;
		for(int cc = 0; cc < c_capas;cc++){
			std::vector<double> final = {};
			for(int f = 0; f < c_neuro;f++){
				double actual = 0;
				for(int c = 0; c < c_pesos; c++){
					actual += p_capas[cc][f][c] * salida_actual[c];
				}
				actual+=sesgos[cc];
				if(funcion == "ReLU"){actual = relu(actual);}
				final.push_back(actual);
			}
			salida_actual = final;
		}
		return salida_actual;
	}

	// ############ FUNCIONES DE ACTIVACIÓN #############
	template <typename T>
	T relu(T entry){
		if constexpr(std::is_same_v<T, std::vector<double>>){
			for(size_t i = 0; i < entry.size();i++){
				if(entry[i] < 0){
					entry[i] = 0;
				}
			}
		}else if constexpr(std::is_same_v<T, double>){
			if(entry <= 0){
				entry = 0;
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
	void entrenar(std::vector<double> prediccion,std::vector<double> esperado){
		// ### CALCULAR ERROR ### //
		std::vector<double> errores = {};
		for(int i = 0; i < prediccion.size();i++){
			double error = prediccion[i] - esperado[i];
			errores.push_back(error);
		}

		// ### DERIVADA ### //
		std::vector<double> pre_derivada = {};
		if(funcion == "ReLU"){
			pre_derivada = relu_derivada(prediccion);
		}else if(funcion == "NONE"){
			pre_derivada = none_derivada(prediccion);
		}else{std::cout<<"Down\n";}

		// SECCION DE DELTAS
		// ### CONSEGUÍR EL 'DELTA' DE LA SALIDA ### //
		std::vector<double> delta_salida = {};
		for(int i = 0; i < c_neuro;i++){
			double d = (prediccion[i] - esperado[i]) * pre_derivada[i];
			delta_salida.push_back(d);
		}

		// ### DELTA OCULTAS ### //
		double actual = 0;
		std::vector<double> delta_siguiente = delta_salida;
		std::vector<double> sumado = {};
		std::vector<double> pre_suma = {};
		for(int cc = p_capas.size() - 2; cc >= 0;cc--){
			sumado.clear();
			for(int f = c_neuro - 1; f >= 0;f--){
				for(int c = delta_siguiente.size() - 1;c >= 0;c--){
					double error_prop = 0.0;
					error_prop = p_capas[cc + 1][c][f] * delta_siguiente[c];
					pre_suma.push_back(error_prop);
				}
				actual = sum(pre_suma) * pre_derivada[f];
				sumado.push_back(actual);
				pre_suma.clear();
			}
			delta_siguiente = sumado;
		}

		std::vector<double> deltas = sumado;
		deltas.insert(deltas.end(), delta_salida.begin(),delta_salida.end());

		// ACTUALIZAR PESOS Y SESGOS
		double lr = 0.01;
		int idx_delta = 0;
		for(int cc = 0; cc < (int)p_capas.size();cc++){
			double suma_delta_capa = 0.0;
			for(int f = 0; f < (int)p_capas[cc].size();f++){
				double d_actual = deltas[idx_delta++];
				suma_delta_capa += d_actual;
				for(int c = 0; c < (int)p_capas[cc][f].size();c++){
					if(cc == 0){
						p_capas[cc][f][c] -= (lr * d_actual * entradas[c]);
					}else{
						p_capas[cc][f][c] -= (lr * d_actual * prediccion[c]);
					}
				}
			}
			sesgos[cc] -= (lr * suma_delta_capa);
		}
	}
};

std::vector<double> normalizar(std::vector<double> sx){
	for(int i = 0; i < sx.size();i++){
		sx[i] /= 100;
	}
	return sx;
}

int main(){
	std::vector<double> x = {-40.0, -10.0, 0.0, 10.0, 20.0, 25.0, 30.0, 37.0, 50.0, 100.0};
	std::vector<double> s = {-40.0, 14.0, 32.0, 50.0, 68.0, 77.0, 86.0, 98.6, 122.0, 212.0};
	x = normalizar(x);
	s = normalizar(s);
	std::vector<double> sesgos = {0.0};
	network red(1,1,1,"NONE",{x[0]},{s[0]},sesgos);

	std::cout<<"SIN ENTRENAR\n";
	for(int i = 0; i < x.size();i++){
		red.entradas = {x[i]};
		std::cout<< x[i] * 100 << " C -> " << red.procesar()[0] * 100 << " F\n";
	}

	int epocas = 5000;
	for(int z = 0; z < epocas; z++){
		for(int i = 0; i < x.size();i++){
			red.entradas = {x[i]};
			std::vector<double> procesada = red.procesar();
			red.entrenar(procesada,{s[i]});
		}
	}

	std::cout<<"\n--- ENTRENADA ---\n";
	for(int i = 0; i < x.size();i++){
		red.entradas = {x[i]};
		std::cout<< x[i] * 100 << " C -> " << red.procesar()[0] * 100 << " F\n";
	}

	std::cout<<"\n--- PRUEBAS CON DATOS NUEVOS ---\n";
	std::vector<double> pruebas = {15, 40, -20, 200, -100, 36.5, 5, 12, 80, 150};
	std::vector<double> pruebas_norm = normalizar(pruebas);
	for(int i = 0; i < pruebas.size();i++){
		red.entradas = {pruebas_norm[i]};
		std::cout<< pruebas[i] << " C -> " << red.procesar()[0] * 100 << " F\n";
	}

	return 0;
}
