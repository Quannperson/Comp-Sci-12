#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

int main()
{
    vector <int> allNumbers;
    int numbers;
    int searchTerm = 3738;

    ifstream fileReader("U4S3E2.txt");

    while (fileReader >> numbers)
    {
        allNumbers.push_back(numbers);
    }

    int hi = allNumbers.size() - 1, lo = 0; 
    int mid;

    while (lo<=hi)
    {
        mid = (hi + lo) / 2;
        
        if (allNumbers[mid] == searchTerm)
        {
            cout << "3738 was found at " << mid << " location\n";
            break;
        }
        else if (allNumbers[mid] < searchTerm)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid - 1;
        }
    }
}