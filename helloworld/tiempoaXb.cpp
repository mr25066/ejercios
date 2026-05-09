#include <iostream>
#include <vector>

void compararVectores(const std::vector<int>& vecA, const std::vector<int>& vecB) {
    std::cout << "Comparando elementos de ambos vectores..." << std::endl;
    for (int i = 0; i < vecA.size(); i++) {
        for (int j = 0; j < vecB.size(); j++) {
            if (vecA[i] == vecB[j]) {
                std::cout << "Coincidencia: vecA[" << i << "] = " << vecA[i]
                          << " y vecB[" << j << "] = " << vecB[j] << std::endl;
            }
        }
    }
}

int main() {
    std::vector<int> arr1 = {1, 2, 3};
    std::vector<int> arr2 = {4, 5, 2, 6, 3};
    compararVectores(arr1, arr2);
    return 0;
}