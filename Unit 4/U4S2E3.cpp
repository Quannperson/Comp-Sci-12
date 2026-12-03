#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main()
{
    vector <int> allNumbers;
    int numbers;

    ifstream fileReader("U4S2E2.txt");

    while(fileReader >> numbers)
    {
        allNumbers.push_back(numbers);
    }

    vector <char> letters(allNumbers.begin(), allNumbers.end());
    char max = letters[0];

    for (int i = 0; i < letters.size(); i++)
    {
        cout << letters[i];
    }

    for (int i = 0; i < letters.size(); i++)
    {
        if (max > letters[i])
        {
            max = letters[i];
        }
    }

    cout << "The maximum character of the vector is " << max << " at position " << "i";
}