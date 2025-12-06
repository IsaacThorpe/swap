#include <iostream>

void swap(int& a, int& b) {
    a = a^b;
    b = b^a;
    a = a^b;
}

int main() {
    int a, b;
    std::cout << "a: ";
    std::cin >> a;
    std::cout << "b: ";
    std::cin >> b;

    swap(a,b);

    std::cout 
        << "a: " << a << std::endl
        << "b: " << b << std::endl;

    return 0;
}


