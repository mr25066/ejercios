#include <iostream>
#include "suma.h"
using namespace std;

int main(){
int numero;
cout<<"escribe un numero:";
cin>>numero;
if (esprimo(numero))
{
   cout<<" es primo";
}
else
{
    cout<<"no es primo";
}


return 0;
}