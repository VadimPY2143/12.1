#include <gtest/gtest.h>
#include <fstream>
#include <sstream>
#include <vector>
#include "functions.h"

using namespace std;

class FileOperationsTest : public ::testing::Test {
protected:
    const string testInputFile = "test_input.txt";
    const string testOutputFile = "test_output.txt";
    
    void TearDown() override {
        remove(testInputFile.c_str());
        remove(testOutputFile.c_str());
    }
};

// Тест для writeNumbersToFile
TEST_F(FileOperationsTest, WriteNumbersToFileCreatesFile) {
    vector<int> numbers = {5, -3, 8, -2};
    writeNumbersToFile(testInputFile, numbers);
    
    ifstream file(testInputFile);
    EXPECT_TRUE(file.is_open());
    file.close();
}

TEST_F(FileOperationsTest, WriteNumbersToFileContainsCorrectData) {
    vector<int> numbers = {10, -5, 20, -15};
    writeNumbersToFile(testInputFile, numbers);
    
    ifstream file(testInputFile);
    int number;
    vector<int> readNumbers;
    while (file >> number) {
        readNumbers.push_back(number);
    }
    file.close();
    
    EXPECT_EQ(readNumbers, numbers);
}

// Тест для processSumsOfNegatives
TEST_F(FileOperationsTest, ProcessSumsOfNegativesWithMixedNumbers) {
    vector<int> numbers = {5, -3, 8, -2, 10, -1};
    writeNumbersToFile(testInputFile, numbers);
    
    processSumsOfNegatives(testInputFile, testOutputFile);
    
    ifstream file(testOutputFile);
    vector<int> results;
    int value;
    while (file >> value) {
        results.push_back(value);
    }
    file.close();
    
    // Очікувані результати: -3, -5 (-3-2), -6 (-3-2-1)
    vector<int> expected = {-3, -5, -6};
    EXPECT_EQ(results, expected);
}

TEST_F(FileOperationsTest, ProcessSumsOfNegativesWithNoNegatives) {
    vector<int> numbers = {5, 8, 10};
    writeNumbersToFile(testInputFile, numbers);
    
    processSumsOfNegatives(testInputFile, testOutputFile);
    
    ifstream file(testOutputFile);
    vector<int> results;
    int value;
    while (file >> value) {
        results.push_back(value);
    }
    file.close();
    
    // Результат має бути порожній
    EXPECT_TRUE(results.empty());
}

TEST_F(FileOperationsTest, ProcessSumsOfNegativesWithAllNegatives) {
    vector<int> numbers = {-1, -2, -3, -4};
    writeNumbersToFile(testInputFile, numbers);
    
    processSumsOfNegatives(testInputFile, testOutputFile);
    
    ifstream file(testOutputFile);
    vector<int> results;
    int value;
    while (file >> value) {
        results.push_back(value);
    }
    file.close();
    
    // Очікувані результати: -1, -3, -6, -10
    vector<int> expected = {-1, -3, -6, -10};
    EXPECT_EQ(results, expected);
}

TEST_F(FileOperationsTest, ProcessSumsOfNegativesWithSingleNegative) {
    vector<int> numbers = {5, -7, 10};
    writeNumbersToFile(testInputFile, numbers);
    
    processSumsOfNegatives(testInputFile, testOutputFile);
    
    ifstream file(testOutputFile);
    vector<int> results;
    int value;
    while (file >> value) {
        results.push_back(value);
    }
    file.close();
    
    vector<int> expected = {-7};
    EXPECT_EQ(results, expected);
}

// Тест для displayFileContent
TEST_F(FileOperationsTest, DisplayFileContentDoesNotThrowError) {
    vector<int> numbers = {1, 2, 3};
    writeNumbersToFile(testInputFile, numbers);
    
    EXPECT_NO_THROW(displayFileContent(testInputFile));
}

// Тест для читання та запису у послідовності
TEST_F(FileOperationsTest, CompleteWorkflow) {
    vector<int> numbers = {3, -5, 7, -2, 9, -1};
    writeNumbersToFile(testInputFile, numbers);
    processSumsOfNegatives(testInputFile, testOutputFile);
    
    ifstream file(testOutputFile);
    vector<int> results;
    int value;
    while (file >> value) {
        results.push_back(value);
    }
    file.close();
    
    // Очікувані результати: -5, -7 (-5-2), -8 (-5-2-1)
    vector<int> expected = {-5, -7, -8};
    EXPECT_EQ(results, expected);
}
