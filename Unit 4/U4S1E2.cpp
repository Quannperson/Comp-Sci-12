#include <iostream>
#include <fstream>
#include <vector>
#include "U4S1E2.h"

using namespace std;

int main()
{
    string fileName;
    vector<int> numbersFromFile;
    int number;
    ifstream textFile(fileName);

    while(textFile >> number)
    {
        numbersFromFile.push_back(number);
    }
}