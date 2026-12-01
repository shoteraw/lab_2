#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int** createMatrix(int n) {
    int** m = new int*[n];
    for (int i = 0; i < n; i++) {
        m[i] = new int[n];
        for (int j = 0; j < n; j++) {
            m[i][j] = rand() % 100;
        }
    }
    return m;
}

void deleteMatrix(int** m, int n) {
    for (int i = 0; i < n; i++) {
        delete[] m[i];
    }
    delete[] m;
}

void printMatrix(int** m, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << m[i][j] << "\t";
        }
        cout << endl;
    }
}

void printArray(int* d, int count) {
    for (int i = 0; i < count; i++) {
        cout << d[i] << " ";
    }
    cout << endl;
}

void fillA(int** m, int n, int* d) {
    int k = 0;
    for (int diff = n - 1; diff >= -(n - 1); diff--) {
        for (int i = 0; i < n; i++) {
            int j = i + diff;
            if (j >= 0 && j < n) {
                d[k] = m[i][j];
                k++;
            }
        }
    }
}

void fillB(int** m, int n, int* d) {
    int k = 0;
    for (int sum = 0; sum <= 2 * n - 2; sum++) {
        for (int i = 0; i < n; i++) {
            int j = sum - i;
            if (j >= 0 && j < n) {
                d[k] = m[i][j];
                k++;
            }
        }
    }
}

void addCell(int** m, int n, int* d, int& k, int i, int j) {
    if (i >= 0 && i < n && j >= 0 && j < n) {
        d[k] = m[i][j];
        k++;
    }
}

void fillC(int** m, int n, int* d) {
    int k = 0;
    int i = (n - 1) / 2;   
    int j = (n - 1) / 2;

    addCell(m, n, d, k, i, j);

    int step = 1;  
    while (k < n * n) {
        // вправо
        for (int s = 0; s < step; s++) {
            j++;
            addCell(m, n, d, k, i, j);
        }
        // вниз
        for (int s = 0; s < step; s++) {
            i++;
            addCell(m, n, d, k, i, j);
        }
        step++;
        // влево
        for (int s = 0; s < step; s++) {
            j--;
            addCell(m, n, d, k, i, j);
        }
        // вверх
        for (int s = 0; s < step; s++) {
            i--;
            addCell(m, n, d, k, i, j);
        }
        step++;
    }
}

void fillD(int** m, int n, int* d) {
    int k = 0;
    int top = 0, bottom = n - 1;
    int left = 0, right = n - 1;

    while (top <= bottom && left <= right) {
        // верхняя строка слева направо
        for (int j = left; j <= right; j++) {
            d[k] = m[top][j];
            k++;
        }
        top++;

        // правый столбец сверху вниз
        for (int i = top; i <= bottom; i++) {
            d[k] = m[i][right];
            k++;
        }
        right--;

        // нижняя строка справа налево
        if (top <= bottom) {
            for (int j = right; j >= left; j--) {
                d[k] = m[bottom][j];
                k++;
            }
            bottom--;
        }

        // левый столбец снизу вверх
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                d[k] = m[i][left];
                k++;
            }
            left++;
        }
    }
}

int main() {
    srand(time(0));

    int n;
    cout << "Введите N: ";
    cin >> n;

    int** m = createMatrix(n);
    cout << "Матрица:" << endl;
    printMatrix(m, n);

    int* D = new int[n * n];   // одномерный массив D

    fillA(m, n, D);
    cout << endl << "a) правые диагонали, с правого верхнего:" << endl;
    printArray(D, n * n);

    fillB(m, n, D);
    cout << "b) левые диагонали, с левого верхнего:" << endl;
    printArray(D, n * n);

    fillC(m, n, D);
    cout << "c) спираль от центра:" << endl;
    printArray(D, n * n);

    fillD(m, n, D);
    cout << "d) спираль от левого верхнего:" << endl;
    printArray(D, n * n);

    delete[] D;
    deleteMatrix(m, n);

    // ----- Задание 2 -----
    cout << endl << "Задание 2 (строки разной длины)" << endl;
    int rows = rand() % 5 + 3;          // количество строк от 3 до 7
    int** jag = new int*[rows];         // массив указателей на строки
    int* sizes = new int[rows];         // длины строк

    for (int i = 0; i < rows; i++) {
        sizes[i] = rand() % 8 + 1;      // длина строки от 1 до 8
        jag[i] = new int[sizes[i]];
        for (int j = 0; j < sizes[i]; j++) {
            jag[i][j] = rand() % 100;
        }
    }

    // печать построчно
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < sizes[i]; j++) {
            cout << jag[i][j] << " ";
        }
        cout << endl;
    }

    // очищение йоу
    for (int i = 0; i < rows; i++) {
        delete[] jag[i];
    }
    delete[] jag;
    delete[] sizes;

    return 0;
}
