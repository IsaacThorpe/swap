#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>

const unsigned int HEIGHT = 36;
const unsigned int WIDTH = 86;
const unsigned int SLEEP_TIME = 100;

// "\033[#A
// up # lines

// This redundancy is necessary because it preserves padding when looping over arr
void applyParallel(bool* nextArr, bool* thisArr, bool(*func)(bool* thisArr, unsigned int x, unsigned int y)) {
    for (unsigned int y = 1; y <= HEIGHT ; y++) {
        for (unsigned int x = 1; x <= WIDTH ; x++) {
            nextArr[y * (WIDTH + 2) + x] = func(thisArr, x, y);
        }
    }
}

int main() {
    bool cellArr1[(HEIGHT + 2) * (WIDTH + 2)] = {0};
    bool cellArr2[(HEIGHT + 2) * (WIDTH + 2)] = {0};
    bool* cellArrs[2] = {cellArr1, cellArr2}; // these act as buffers between frames
    unsigned int iter = 0;
    srand(std::chrono::microseconds().count());

    // Initialization
    applyParallel(cellArrs[iter & 1], nullptr, [](bool* thisArr, unsigned int x, unsigned int y) {
        return static_cast<bool>(rand() & 1);
        // return x > 10 && y > 10 && x < 20 && y < 20; // Square
    });
    iter++;

    while (1) {
        // Update
        applyParallel(cellArrs[iter & 1], cellArrs[(iter + 1) & 1], [](bool* thisArr, unsigned int x, unsigned int y) { 
            int sum = 0;
            for (int i = -1; i <= 1; i++)
                for (int j = -1; j <= 1; j++)
                    sum += thisArr[(y + i) * (WIDTH + 2) + x + j];
            sum -= thisArr[y * (WIDTH + 2) + x];

            return (sum == 3) || (thisArr[y * (WIDTH + 2) + x] && sum == 2);
        });
        iter++; // swaps buffers

        // Print
        for (unsigned int y = 1; y <= HEIGHT + 1; y++) {
            for (unsigned int x = 1; x <= WIDTH; x++) {
                std::cout << (cellArrs[iter & 1][y * (WIDTH + 2) + x] ? '#' : ' ') << ' ';
            }
            std::cout << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_TIME));
        // "\033[#A
        // up # lines
        std::cout << "\r\033[" << HEIGHT + 2 << "A";
    }
    return 0;
}
