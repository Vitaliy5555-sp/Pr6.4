#include <iostream>
#include <iomanip>
#include <cmath>
#include <Windows.h>

using namespace std;

// Рекурсивне введення масиву
void input(double* a, int n, int i = 0) {
    if (i < n) {
        cout << "a[" << i << "] = ";
        cin >> a[i];
        input(a, n, i + 1);
    }
}

// Рекурсивний вивід масиву
void print(const double* a, int n, int i = 0) {
    if (i < n) {
        cout << fixed << setw(8) << setprecision(3) << a[i] << " ";
        print(a, n, i + 1);
    }
}

// Індекс мінімального елемента
int minIndex(const double* a, int n, int i = 1, int minI = 0) {
    if (i == n) return minI;
    if (a[i] < a[minI]) minI = i;
    return minIndex(a, n, i + 1, minI);
}

// Пошук першого/другого від’ємного
int negIndex(const double* a, int n, int i = 0, int found = 0) {
    if (i == n) return -1;
    if (a[i] < 0) {
        found++;
        if (found == 2) return i;
    }
    int next = negIndex(a, n, i + 1, found);
    if (found == 1 && next == -1 && a[i] < 0) return i; // перше від'ємне
    return next;
}

// Сума між двома індексами
double sumBetween(const double* a, int start, int end) {
    if (start >= end - 1) return 0;
    return a[start + 1] + sumBetween(a, start + 1, end);
}

// Перетворення масиву (|x|?1 ? решта)
void transform(const double* a, double* b, int n, int i = 0, int& pos = *(new int(0))) {
    if (i == 0) pos = 0;
    if (i == n) return;
    if (fabs(a[i]) <= 1) b[pos++] = a[i];
    transform(a, b, n, i + 1, pos);
    if (i == 0) {
        int pos2 = pos;
        for (int j = 0; j < n; j++)
            if (fabs(a[j]) > 1) b[pos2++] = a[j];
    }
}

int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "n = "; cin >> n;
    double* a = new double[n];
    double* b = new double[n];

    cout << "Введіть елементи:\n";
    input(a, n);

    cout << "\nПочатковий масив:\n";
    print(a, n);
    cout << "\n";

    int minI = minIndex(a, n);
    cout << "Індекс мінімального елемента: " << minI << "\n";

    // Знаходимо перше і друге від’ємні
    int firstNeg = -1, secondNeg = -1;
    for (int i = 0, found = 0; i < n; i++) {
        if (a[i] < 0) {
            found++;
            if (found == 1) firstNeg = i;
            if (found == 2) { 
                secondNeg = i; 
                break; 
            }
        }
    }

    if (firstNeg != -1 && secondNeg != -1 && secondNeg > firstNeg)
        cout << "Сума між першим і другим від’ємними: "
        << sumBetween(a, firstNeg, secondNeg) << "\n";
    else
        cout << "Недостатньо від’ємних елементів.\n";

    transform(a, b, n);
    cout << "Після перетворення:\n";
    print(b, n);
    cout << "\n";

    delete[] a;
    delete[] b;
    return 0;
}
