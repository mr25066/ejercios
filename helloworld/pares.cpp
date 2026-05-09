#include <iostream>
#include <vector>
#include <conio.h>
using namespace std;

void identificar(const vector<int>&numeros){
    int suma=0,producto=1;
    for (size_t i = 0; i < numeros.size(); i++)
    {
        if (numeros[i]%2==0)
        {
           suma=suma+numeros[i];
        }
        else
        {
            producto=producto*numeros[i];
        }
        
    }
    cout<<"La suma de pares es "<<suma<<endl;
    cout<<"El producto de impares es "<<producto<<endl;
}


void llenar(){
    vector<int> pares;
    int numero;
    do
    {
        cout<<"Ingresa numeros enteros,escribe 0 para terminar"<<endl;
        cin>>numero;
        if (numero!=0)
        {
           pares.push_back(numero);
        }
        
        
    } while (numero!=0);
    
    identificar(pares);
    

}




int main(){

llenar();
getch();
return 0;


}