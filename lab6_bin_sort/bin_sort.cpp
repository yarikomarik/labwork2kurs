#include "bin_sort.h"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <algorithm>

using namespace std;

// новый ранд для больших чисел
int myrand(int lo, int hi) {
    long long range = (long long)hi - lo + 1;
    long long r = ((long long)rand() * 32768LL + rand()) % range;
    return (int)(lo + r);
}

// имя файла по параметрам массива
string makeFileName(int n, int lo, int hi) {
    return "array_n" + to_string(n)
         + "_r" + to_string(lo)
         + "_" + to_string(hi) + ".txt";
}

// сохранить массив в файл
bool saveArray(const vector<int>& a, const string& filename) {
    ofstream f(filename.c_str());
    if (!f.is_open()) {
        cout << "cant create file " << filename << endl;
        return false;
    }

    for (int i = 0; i < (int)a.size(); i++) {
        f << a[i] << "\n";
    }

    f.close();
    return true;
}

// прочитать массив из файла
bool loadArray(vector<int>& a, const string& filename) {
    a.clear();

    ifstream f(filename.c_str());
    if (!f.is_open()) {
        cout << "file not found: " << filename << endl;
        return false;
    }

    int x;
    while (f >> x) {
        a.push_back(x);
    }

    return true;
}

// проверка, что массив отсортирован по возрастанию
bool isSorted(const vector<int>& a) {
    for (int i = 0; i < (int)a.size() - 1; i++) {
        if (a[i] > a[i + 1]) {
            return false;
        }
    }
    return true;
}

// генерация массива
vector<int> generateArray(int n, int lo, int hi) {
    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        a[i] = myrand(lo, hi);
    }

    return a;
}

// если файл уже есть — читаем, иначе создаём и сохраняем
vector<int> getOrGenerateArray(int n, int lo, int hi) {
    string filename = makeFileName(n, lo, hi);
    vector<int> a;

    ifstream check(filename.c_str());
    if (check.is_open()) {
        check.close();

        if (loadArray(a, filename) && (int)a.size() == n) {
            return a;
        }
    }

    a = generateArray(n, lo, hi);
    saveArray(a, filename);
    return a;
}

//получить значение бита у числа
static int getBit(int x, int bit) {
    return (x >> bit) & 1;
}

// рекурсивная побитовая обменная сортировка
static void bitwiseSortRec(vector<int>& a, int left, int right, int bit) {
    if (left >= right || bit < 0) {
        return;
    }

    int i = left;
    int j = right;

    // Для самого старшего бита отрицательные числа должны идти левее, поэтому условие разбиения инвертировано.
    bool isSignBit = (bit == (int)(sizeof(int) * 8 - 1));

    while (i <= j) {
        if (!isSignBit) {
            // Обычное разбиение
            while (i <= j && getBit(a[i], bit) == 0) {
                i++;
            }
            while (i <= j && getBit(a[j], bit) == 1) {
                j--;
            }
        } else {
            // Инвертированное разбиение
            while (i <= j && getBit(a[i], bit) == 1) {
                i++;
            }
            while (i <= j && getBit(a[j], bit) == 0) {
                j--;
            }
        }

        if (i < j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }

    bitwiseSortRec(a, left, j, bit - 1);
    bitwiseSortRec(a, i, right, bit - 1);
}

// Побитовая обменная сортировка, работающая с любыми числами
void bitwiseSort(vector<int>& a) {
    if (a.empty()) {
        return;
    }

    int maxBit = (int)(sizeof(int) * 8 - 1);
    bitwiseSortRec(a, 0, (int)a.size() - 1, maxBit);
}