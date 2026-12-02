#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

int main()
{
    vector <int> allNumbers;
    int numbers;
    int count = 0;
    ifstream fileReader("U4S2E1.txt");
    int searchTerm = 343;

    while(fileReader >> numbers)
    {
        allNumbers.push_back(numbers);
    }
    
    for (int i = 0; i < allNumbers.size(); i++)
    {
        if (searchTerm == allNumbers[i])
        {
            cout << "The number 343 was found in the list at term " << i << " in the vector" << endl;
            count++;
        }
    }

    cout << "It was found a total number of " << count << " times in the vector!";
}
