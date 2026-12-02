#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    int numbers;
    string fileName;

    cout << "Welcome! What shall we name our text file?\n";
    getline(cin, fileName);

    ofstream textFile(fileName);

    cout << "Say 5 numbers and they'll go into the magic text file!\n";

    for(int i = 0; i < 5; i++)
    {
        cin >> numbers;
        textFile << numbers << '\n';
    }

    textFile.close();
}