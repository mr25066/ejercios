#include <iostream>
#include <conio.h>
int main(){
    int suma,matriz[3][3] = {{1,2,3},{4,5,6}};
    for (int i = 0; i < 3; i++)
    {
        for (int e = 0; e < 3; e++)
        {
            suma=suma+matriz[i][e];
            std::cout<<"+"<<matriz[i][e];
        }
        
    }
    getch();
    std::cout<<""<<suma;
}