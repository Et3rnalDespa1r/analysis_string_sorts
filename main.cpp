#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include "StringGenerator.h"
#include "StringSortTester.h"

using namespace std;

int lcpCompare(const string& a, const string& b, uint64_t& compCount) {
    int i = 0;
    int min_len = min(a.length(), b.length());
    while (i < min_len) {
        compCount++;
        if (a[i] == b[i]) {
            i++;
        } else {
            break;
        }
    }
    compCount++;
    if (i == a.length() && i == b.length()) return 0;
    if (i == a.length()) return -1;
    if (i == b.length()) return 1;
    return a[i] < b[i] ? -1 : 1;
}

int charAt(const string& s, int d, uint64_t& compCount) {
    compCount++;
    if (d < s.length()) return s[d];
    return -1;
}

void stringMerge(vector<string>& arr, int l, int m, int r, uint64_t& compCount) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<string> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (lcpCompare(L[i], R[j], compCount) <= 0) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void stringMergeSort(vector<string>& arr, int l, int r, uint64_t& compCount) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    stringMergeSort(arr, l, m, compCount);
    stringMergeSort(arr, m + 1, r, compCount);
    stringMerge(arr, l, m, r, compCount);
}

void stringQuickSort(vector<string>& arr, int lo, int hi, int d, uint64_t& compCount) {
    if (hi <= lo) return;
    int lt = lo, gt = hi;
    int v = charAt(arr[lo], d, compCount);
    int i = lo + 1;
    while (i <= gt) {
        int t = charAt(arr[i], d, compCount);
        if (t < v) swap(arr[lt++], arr[i++]);
        else if (t > v) swap(arr[i], arr[gt--]);
        else i++;
    }
    stringQuickSort(arr, lo, lt - 1, d, compCount);
    if (v >= 0) stringQuickSort(arr, lt, gt, d + 1, compCount);
    stringQuickSort(arr, gt + 1, hi, d, compCount);
}

void msdSort(vector<string>& arr, int lo, int hi, int d, vector<string>& aux, uint64_t& compCount) {
    if (hi <= lo) return;
    int R = 256;
    vector<int> count(R + 2, 0);

    for (int i = lo; i <= hi; i++) count[charAt(arr[i], d, compCount) + 2]++;
    for (int r = 0; r < R + 1; r++) count[r + 1] += count[r];
    for (int i = lo; i <= hi; i++) aux[count[charAt(arr[i], d, compCount) + 1]++] = arr[i];
    for (int i = lo; i <= hi; i++) arr[i] = aux[i - lo];
    for (int r = 0; r < R; r++) {
        msdSort(arr, lo + count[r], lo + count[r + 1] - 1, d + 1, aux, compCount);
    }
}

void msdSortWithSwitch(vector<string>& arr, int lo, int hi, int d, vector<string>& aux, uint64_t& compCount) {
    if (hi <= lo) return;
    if (hi - lo + 1 < 74) {
        stringQuickSort(arr, lo, hi, d, compCount);
        return;
    }
    int R = 256;
    vector<int> count(R + 2, 0);

    for (int i = lo; i <= hi; i++) count[charAt(arr[i], d, compCount) + 2]++;
    for (int r = 0; r < R + 1; r++) count[r + 1] += count[r];
    for (int i = lo; i <= hi; i++) aux[count[charAt(arr[i], d, compCount) + 1]++] = arr[i];
    for (int i = lo; i <= hi; i++) arr[i] = aux[i - lo];
    for (int r = 0; r < R; r++) {
        msdSortWithSwitch(arr, lo + count[r], lo + count[r + 1] - 1, d + 1, aux, compCount);
    }
}

void runFullTest(const string& datasetName, const vector<string>& maxArray, StringSortTester& tester, ostream& out) {
    cout << "Тестируем: " << datasetName << "..." << endl;

    out << "=== ТИП МАССИВА: " << datasetName << " ===\n";
    out << "Size,"
         << "StdQS_Time,StdQS_Comp,"
         << "StdMS_Time,StdMS_Comp,"
         << "StrMS_Time,StrMS_Comp,"
         << "StrQS_Time,StrQS_Comp,"
         << "Radix_Time,Radix_Comp,"
         << "RadixSwitch_Time,RadixSwitch_Comp\n";

    for (size_t size = 100; size <= 3000; size += 100) {
        vector<string> subArray(maxArray.begin(), maxArray.begin() + size);

        TestResult stdQS = tester.testStandardSort(subArray, false);
        TestResult stdMS = tester.testStandardSort(subArray, true);

        auto testStrMS = [](vector<string>& arr, uint64_t& comps) {
            stringMergeSort(arr, 0, arr.size() - 1, comps);
        };
        auto testStrQS = [](vector<string>& arr, uint64_t& comps) {
            stringQuickSort(arr, 0, arr.size() - 1, 0, comps);
        };
        auto testRadix = [](vector<string>& arr, uint64_t& comps) {
            vector<string> aux(arr.size());
            msdSort(arr, 0, arr.size() - 1, 0, aux, comps);
        };
        auto testRadixSwitch = [](vector<string>& arr, uint64_t& comps) {
            vector<string> aux(arr.size());
            msdSortWithSwitch(arr, 0, arr.size() - 1, 0, aux, comps);
        };

        TestResult resStrMS = tester.testCustomSort(subArray, testStrMS);
        TestResult resStrQS = tester.testCustomSort(subArray, testStrQS);
        TestResult resRadix = tester.testCustomSort(subArray, testRadix);
        TestResult resRadixSwitch = tester.testCustomSort(subArray, testRadixSwitch);

        out << size << ","
             << stdQS.averageTimeMicroseconds << "," << stdQS.averageComparisons << ","
             << stdMS.averageTimeMicroseconds << "," << stdMS.averageComparisons << ","
             << resStrMS.averageTimeMicroseconds << "," << resStrMS.averageComparisons << ","
             << resStrQS.averageTimeMicroseconds << "," << resStrQS.averageComparisons << ","
             << resRadix.averageTimeMicroseconds << "," << resRadix.averageComparisons << ","
             << resRadixSwitch.averageTimeMicroseconds << "," << resRadixSwitch.averageComparisons << "\n";
    }
    out << "\n";
}

int main() {
    StringGenerator gen(42);
    StringSortTester tester(5);

    auto maxRandom = gen.generateRandomArray(3000);
    auto maxReverse = gen.generateReverseSortedArray(3000);
    auto maxNearly = gen.generateNearlySortedArray(3000);

    ofstream outFile("sort_results.csv");
    if (!outFile.is_open()) {
        cerr << "Ошибка: не удалось создать файл!" << endl;
        return 1;
    }

    runFullTest("Случайный массив", maxRandom, tester, outFile);
    runFullTest("Обратно отсортированный массив", maxReverse, tester, outFile);
    runFullTest("Почти отсортированный массив", maxNearly, tester, outFile);

    outFile.close();
    cout << "\nУспешно! Все данные сохранены в файл sort_results.csv" << endl;

    return 0;
}