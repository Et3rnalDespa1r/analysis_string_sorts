#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>

class StringGenerator {
private:
    const std::string ALPHABET = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-";
    std::mt19937 rng;

    std::string generateRandomString(size_t minLen = 10, size_t maxLen = 200) {
        std::uniform_int_distribution<size_t> lenDist(minLen, maxLen);
        std::uniform_int_distribution<size_t> charDist(0, ALPHABET.size() - 1);
        
        size_t length = lenDist(rng);
        std::string str(length, ' ');
        for (size_t i = 0; i < length; ++i) {
            str[i] = ALPHABET[charDist(rng)];
        }
        return str;
    }

public:
    StringGenerator(uint32_t seed = 42) : rng(seed) {}

    std::vector<std::string> generateRandomArray(size_t size = 3000) {
        std::vector<std::string> arr(size);
        for (size_t i = 0; i < size; ++i) {
            arr[i] = generateRandomString();
        }
        return arr;
    }

    std::vector<std::string> generateReverseSortedArray(size_t size = 3000) {
        std::vector<std::string> arr = generateRandomArray(size);
        std::sort(arr.begin(), arr.end(), std::greater<std::string>());
        return arr;
    }

    std::vector<std::string> generateNearlySortedArray(size_t size = 3000) {
        std::vector<std::string> arr = generateRandomArray(size);
        std::sort(arr.begin(), arr.end());
        
        size_t numSwaps = size * 0.05; // 5% пар меняем местами
        std::uniform_int_distribution<size_t> idxDist(0, size - 1);
        
        for (size_t i = 0; i < numSwaps; ++i) {
            size_t idx1 = idxDist(rng);
            size_t idx2 = idxDist(rng);
            std::swap(arr[idx1], arr[idx2]);
        }
        return arr;
    }
};