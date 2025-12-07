#include <iostream>
#include <string>
#include <vector>
#include "functions.h"

using namespace std;

int main() {
    string inputFilename, outputFilename;
    
    cout << "Введіть назву файлу для збереження вихідних даних: ";
    cin >> inputFilename;
    
    cout << "Введіть назву файлу для запису результатів: ";
    cin >> outputFilename;
    
    vector<int> numbers = readNumbersFromInput();
    
    // Запис чисел у вхідний файл
    writeNumbersToFile(inputFilename, numbers);
    
    // Обробка файлу та запис сум від'ємних компонент
    processSumsOfNegatives(inputFilename, outputFilename);
    
    // Виведення результатів на екран
    displayFileContent(outputFilename);
    
    return 0;
}
