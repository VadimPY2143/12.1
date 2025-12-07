#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include <vector>

using namespace std;

// Функція для читання чисел з клавіатури
vector<int> readNumbersFromInput();

// Функція для запису чисел у файл
void writeNumbersToFile(const string& filename, const vector<int>& numbers);

// Функція для обробки файлу і запису сум від'ємних компонент
void processSumsOfNegatives(const string& inputFilename, const string& outputFilename);

// Функція для виведення вмісту файлу на екран
void displayFileContent(const string& filename);

#endif
