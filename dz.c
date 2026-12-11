#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

// Заполнение массива случайными числами
void fillRandom(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

// Копирование массива (чтобы все алгоритмы сортировали одинаковые данные)
void copyArray(int* src, int* dst, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// 1. Сортировка выбором
void selectionSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[minIdx];
        arr[minIdx] = temp;
    }
}

// 2. Пузырьковая сортировка
void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// 3. Коктейльная (шейкерная) сортировка
void cocktailSort(int* arr, int n) {
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                swapped = 1;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (arr[i] < arr[i - 1]) {
                int temp = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = temp;
                swapped = 1;
            }
        }
        left++;
    }
}

// 4. Сортировка вставками
void insertionSort(int* arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Функция замера времени сортировки (в миллисекундах)
double measureTime(void (*sortFunc)(int*, int), int* baseArr, int* workArr, int n) {
    copyArray(baseArr, workArr, n);
    clock_t start = clock();
    sortFunc(workArr, n);
    clock_t end = clock();
    return ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned int)time(NULL));

    int sizes[] = { 100, 1000, 10000 };
    int numSizes = 3;

    printf("Вычислительный эксперимент: сравнение простых сортировок (время в мс)\n");
    printf("------------------------------------------------------------------------\n");
    printf("| Размер  | Выбором (мс) | Пузырьковая (мс) | Коктейльная (мс) | Вставками (мс) |\n");
    printf("------------------------------------------------------------------------\n");

    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        int* baseArr = (int*)malloc(n * sizeof(int));
        int* workArr = (int*)malloc(n * sizeof(int));

        fillRandom(baseArr, n);

        double tSel = measureTime(selectionSort, baseArr, workArr, n);
        double tBub = measureTime(bubbleSort, baseArr, workArr, n);
        double tCoc = measureTime(cocktailSort, baseArr, workArr, n);
        double tIns = measureTime(insertionSort, baseArr, workArr, n);

        printf("| %-7d | %-12.3f | %-16.3f | %-16.3f | %-14.3f |\n",
               n, tSel, tBub, tCoc, tIns);

        free(baseArr);
        free(workArr);
    }

    printf("------------------------------------------------------------------------\n");
    return 0;
}
