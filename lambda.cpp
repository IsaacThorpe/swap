#include <iostream>
#include <cmath>
#include <vector>

template<typename T>
std::size_t findIf(std::vector<T>& vec, bool(*test)(T), size_t start = 0) {
    if (start >= vec.size())
        return vec.size();
    for (std::size_t i = start; i < vec.size(); i++) {
        if (test(vec[i])) 
            return i;
    }
    return vec.size();
}

template<typename T>
bool isPrime(T num) {
    if (num == 0 || num == 1)
        return false;
    for (T i = 2; i <= sqrt(num); i++) {
        if (num % i == 0)
            return false;
    }
    return true;
}

int main() {

    std::vector<int> vec = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    std::size_t idx = 0;
    while (1) {
        idx = findIf(vec, isPrime, idx + 1);
        if (idx >= vec.size())
            break;
        std::cout << vec[idx] << std::endl;
    }

    return 0;
}
