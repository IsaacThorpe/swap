#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// I didn't want to use selection sort because I forgot what it is. But I know the algorithm for quicksort so I just did that
void quicksort(double* arr, int size);

int main() {
    srand(time(0));
    const int size = 20;
    double arr[size]; 

    for (auto& d : arr) {
        d = rand() % 50;
    }

    quicksort(arr, size);

    for (auto& d : arr) {
        cout << d << ' ';
    }

    return 0;
}

void pivot(double* arrBegin, double* arrEnd) {
    if (arrEnd - arrBegin <= 1) return; 

    const double pivotv = *arrBegin; // This is the value
    double* pl = arrBegin - 1;
    double* pr = arrEnd;

    while (1) {
        do { pl++; } while (*pl < pivotv); // find next incorrect on left side
        do { pr--; } while (*pr > pivotv); // find next incorrect on right side

        if (pl >= pr) // all zipped up, done
            break;
        
        swap(*pl, *pr); // swap to correct them
    }

    pivot(arrBegin, pr + 1);
    pivot(pr + 1, arrEnd);
}

void quicksort(double* arr, int size) {
    pivot(arr, arr + size);
}

