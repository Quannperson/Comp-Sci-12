#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    vector<int> numbersFromFile;
    int numbers;
    string fileName;

    cout << "What was your txt files name from exercise 1?\n";
    cin >> fileName;

    ofstream textFile(fileName);

    while(textFile << numbers)
    {
        numbersFromFile.push_back(numbers);
    }

    cout << "Were these your numbers?\n";

    for(int i = 0; i < numbersFromFile.size(); i++)
    {
        cout << numbersFromFile[i] << endl;
    }
}