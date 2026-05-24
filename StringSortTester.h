#include <chrono>
#include <functional>

struct TestResult {
    double averageTimeMicroseconds;
    uint64_t averageComparisons;
};

class StringSortTester {
private:
    int numRuns;

public:
    StringSortTester(int runs = 5) : numRuns(runs) {}

    TestResult testStandardSort(std::vector<std::string> arr, bool useMergeSort = false) {
        double totalTime = 0;
        uint64_t totalComps = 0;

        for (int run = 0; run < numRuns; ++run) {
            std::vector<std::string> copy = arr;
            uint64_t compCount = 0;

            auto comp = [&compCount](const std::string& a, const std::string& b) {
                size_t minLen = std::min(a.length(), b.length());
                for (size_t i = 0; i < minLen; ++i) {
                    compCount++;
                    if (a[i] != b[i]) return a[i] < b[i];
                }
                compCount++;
                return a.length() < b.length();
            };

            auto start = std::chrono::high_resolution_clock::now();
            
            if (useMergeSort) {
                std::stable_sort(copy.begin(), copy.end(), comp);
            } else {
                std::sort(copy.begin(), copy.end(), comp);
            }
            
            auto end = std::chrono::high_resolution_clock::now();
            
            totalTime += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
            totalComps += compCount;
        }

        return { totalTime / numRuns, totalComps / numRuns };
    }

    TestResult testCustomSort(std::vector<std::string> arr, 
                              std::function<void(std::vector<std::string>&, uint64_t&)> sortFunc) {
        double totalTime = 0;
        uint64_t totalComps = 0;

        for (int run = 0; run < numRuns; ++run) {
            std::vector<std::string> copy = arr;
            uint64_t compCount = 0;

            auto start = std::chrono::high_resolution_clock::now();
            sortFunc(copy, compCount);
            auto end = std::chrono::high_resolution_clock::now();

            totalTime += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
            totalComps += compCount;
        }

        return { totalTime / numRuns, totalComps / numRuns };
    }
};