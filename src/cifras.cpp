#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int numeros[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 25, 50, 75, 100};
const int maximo = 1000;
const int cantidad_num = 14;
const int tam_aleat = 6;

class Resultado{
   private:
      int valor;
      string pasos;

   public:
      Resultado(int valor = 0, string pasos = "") : valor(valor), pasos(pasos) {}

	
      string get_pasos() const{
         return pasos;
      }
      
      int get_valor() const{
         return valor;
      }

      bool mejor(Resultado resultado, int numero) const{
      	int dif1 = valor - numero;
        int dif2 = resultado.valor - numero;
         
        if(dif1 < 0){
        	dif1 = dif1 * -1;
        }
        if(dif2 < 0){
        	dif2 = dif2 * -1;
        }
	
	return dif1 <= dif2;
        
      }
};

int numero_aleat(int max){
   int aleat = random() % max;
   
   return aleat;
   
}

vector<int> pasos_con_aleatorio(){
   vector<int> resultado;

   for(int i = 0; i < tam_aleat;i++){
   	resultado.push_back(numeros[numero_aleat(cantidad_num)]);
   }
   return resultado;
}

vector<Resultado> operacion(const Resultado &resultado1, int num){
   
   vector<Resultado> resultado;
   string pasos = resultado1.get_pasos();
   int valor_actual = resultado1.get_valor(); 

   int valor_suma = valor_actual + num;
   resultado.push_back(Resultado(valor_suma, pasos + " \n" + to_string(valor_actual) + " + " + to_string(num) + " = " + to_string(valor_suma)));
   
   int valor_resta = valor_actual - num;
   if(valor_resta >= 0){
      resultado.push_back(Resultado(valor_resta, pasos + "\n" + to_string(valor_actual) + " -  " + to_string(num) + " == " + to_string(valor_resta)));
   }
   
   int valor_multiplicacion = valor_actual * num;
   resultado.push_back(Resultado(valor_multiplicacion, pasos + "\n " + to_string(valor_actual) + " * " + to_string(num) + " = " + to_string(valor_multiplicacion)));

   int valor_division;
   if(valor_actual % num == 0 && num != 0){
      valor_division = valor_actual / num;
      resultado.push_back(Resultado(valor_division, pasos + "\n " + to_string(valor_actual) + " /  " + to_string(num) + " = " + to_string(valor_division)));
   }  
   
   
   return resultado;
}

void Cifras(vector<int> restantes, int objetivo, const Resultado &actual, Resultado &mejor_opcion){
   bool salida = false;
   if(actual.get_valor() == objetivo){
      salida = true;
      mejor_opcion = actual;
   }

   if(!salida){
      if(actual.mejor(mejor_opcion, objetivo)){
         mejor_opcion = actual;
      }

      for(int i = 0; i < restantes.size();i++){
         int nums = restantes[i];
         
         vector<int> restantes2 = restantes;
         restantes2.erase(restantes2.begin() + i);
         vector<Resultado> operaciones = operacion(actual, nums);

         for(Resultado &resultado : operaciones){
            Cifras(restantes2, objetivo, resultado, mejor_opcion);
         }
      }
   }
}

Resultado mejor_opcion(const vector<int> &numeros, int objetivo){
   bool salida = false;
   Resultado resultado(9999999);

   for(unsigned i = 0; i < numeros.size() && !salida; i++){
      int n = numeros[i];
      Resultado resultados(n, to_string(n));
      
      vector<int> restantes = numeros;
      restantes.erase(restantes.begin() + i);

      Cifras(restantes, objetivo, resultados, resultado);

      if(resultado.get_valor() == objetivo){
         salida = true;
      }
   }

   return resultado;
   
}

int main(){

   srand(time(0));
   
   char salida = ' ';
   
   do{
      vector<int> num_aleatorios = pasos_con_aleatorio();
      int num_buscado = numero_aleat(maximo);
      Resultado resultado(mejor_opcion(num_aleatorios, num_buscado));

      cout << "Los numeros son: ";
      for(const int &num : num_aleatorios){
         cout << num << ' ';
      }

      cout << endl << "el numero buscadoo es: " << num_buscado << endl;

      if(resultado.get_valor() == num_buscado){
         cout << "Los pasos para llegar a el numero son: " << endl << resultado.get_pasos() << endl;
      }
      else{
         cout << " los pasos para llegar a el numero mas cercano al numero buscado son: " << endl << resultado.get_pasos() << endl;
      }

      cout << endl << "¿quieres jugar otra partida? " << endl;
      cout << endl << "pulsa S (si) o sino pulsa N (no)" << endl;
      cin >> salida;
      cout << endl;
      
   } while(salida != 'N');
}




