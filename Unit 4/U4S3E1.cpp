#include <iostream>
#include <vector>

using namespace std;

int main()
{
    vector<int> numbers = {34, 40, 45, 48, 53, 63, 87, 87, 88, 8};
    int hi = numbers.size() - 1, lo = 0; 
    int mid;
    int searchTerm = 45;

    while (lo<=hi)
    {
        mid = (hi + lo) / 2;
        
        if (numbers[mid] == searchTerm)
        {
            cout << "45 was found at " << mid << " location\n";
            break;
        }
        else if (numbers[mid] < searchTerm)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid - 1;
        }
    }
}