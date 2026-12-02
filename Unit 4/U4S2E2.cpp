#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main()
{
    vector <int> allNumbers;
    int numbers;
    char searchTerm = 'p';
    ifstream fileReader("U4S2E2.txt");

    while(fileReader >> numbers)
    {
        allNumbers.push_back(numbers);
    }

    vector <char> letters(allNumbers.begin(), allNumbers.end());

    for (int i = 0; i< letters.size(); i++)
    {
        cout << letters[i] << ' ';
    }

    for (int i = 0; i < letters.size(); i++)
    {
        if (searchTerm == letters[i])
        {
            cout << "The letter p was found in the list at term " << i << " in the vector" << endl;
        }
    }

}