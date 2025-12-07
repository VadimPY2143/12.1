#include "functions.h"
#include <iostream>
#include <fstream>

using namespace std;

// Функція для читання чисел з клавіатури
vector<int> readNumbersFromInput() {
    vector<int> numbers;
    int number;
    
    cout << "Введіть числа (введіть 0 для завершення):\n";
    while (true) {
        cin >> number;
        if (number == 0) break;
        numbers.push_back(number);
    }
    
    return numbers;
}

// Функція для запису чисел у файл
void writeNumbersToFile(const string& filename, const vector<int>& numbers) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Помилка при відкритті файлу для запису: " << filename << endl;
        return;
    }
    
    for (int number : numbers) {
        file << number << "\n";
    }
    
    file.close();
}

// Функція для обробки файлу і запису сум від'ємних компонент
void processSumsOfNegatives(const string& inputFilename, const string& outputFilename) {
    ifstream inputFile(inputFilename);
    if (!inputFile.is_open()) {
        cerr << "Помилка при відкритті файлу для читання: " << inputFilename << endl;
        return;
    }
    
    ofstream outputFile(outputFilename);
    if (!outputFile.is_open()) {
        cerr << "Помилка при відкритті файлу для запису: " << outputFilename << endl;
        inputFile.close();
        return;
    }
    
    int number;
    int sumNegative = 0;
    
    while (inputFile >> number) {
        if (number < 0) {
            sumNegative += number;
            outputFile << sumNegative << "\n";
        }
    }
    
    inputFile.close();
    outputFile.close();
}

// Функція для виведення вмісту файлу на екран
void displayFileContent(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Помилка при відкритті файлу для читання: " << filename << endl;
        return;
    }
    
    cout << "\nВміст файлу " << filename << ":\n";
    cout << "================\n";
    
    string line;
    while (getline(file, line)) {
        cout << line << "\n";
    }
    
    cout << "================\n";
    file.close();
}
