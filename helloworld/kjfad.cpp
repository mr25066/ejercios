#include <iostream>
#include <string>

int main(){

const int preciot=250;
const int precioc=800;
int telefonos,computadoras,total,clientes,opcion;
std::string opcio;
opcio="s";
telefonos=50;
computadoras=30;
while (telefonos>0 || computadoras>0 )
{
   clientes++;
   int pedido=0;
   while (pedido<3 && opcio=="S" || opcio=="s")
   {
     std::cout<<"¿Que desea pedir?"<<std::endl;
     std::cout<<"1.Telefonos"<<std::endl;
     std::cout<<"2.Computadoras"<<std::endl;
     std::cin>>opcion;
     switch (opcion)
     {
     case 1 :
     do
     {
         std::cout<<"Cuantos desea (maximo 3):";
        std::cin>>pedido;
     } while (pedido<=1 && pedido>=3);
     telefonos=telefonos-pedido;
       total=total+(preciot*pedido);


        break;
     case 2:
     do
     {
         std::cout<<"Cuantos desea (maximo 3):";
        std::cin>>pedido;
     } while (pedido<=1 && pedido>=3);
       computadoras=computadoras-pedido;
        total=total+(precioc*pedido);
       
     break;
     default:
     std::cout<<"No existe esa opcion";
        break;
     }
     std::cout<<"Desea seguir ordenando,S(i) y cualquier letra para No";
     std::cin>>opcio;

   }
   

}
std::cout<<"Total clientes:"<<clientes<<std::endl;
std::cout<<"Total caja"<<total<<std::endl;
std::cout<<"Telefonos"<<telefonos<<std::endl;
std::cout<<"Computadoras"<<computadoras<<std::endl;
return 0;
}