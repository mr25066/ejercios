#include <iostream>
#include<vector>
#include <cmath>
using namespace std;

void buscarpares(const vector<int>& v){
    int conta=0;
    for (size_t i = 0; i < v.size(); i++)
    {
       for (size_t j = i+1; j < v.size(); j++)
       {
        if (abs(v[i]-v[j])==5)
        {
            cout<<"Par encontrado("<< v[i] <<","<<v[j]<<")"<<endl;
            conta++;
        }
        
       }
       
    }
    cout<<conta<<" PARES ENCONTRADOS";
}


int main(){
 vector<int> numeros;
 int numero;
 do
 {
  cout << "Ingresa los numeros,ingresa 0 para terminar" << endl;
  cin>>numero;

  if (numero!=0)
  {
    numeros.push_back(numero);
  }
  

 } while (numero!=0);
 
 buscarpares(numeros);

}