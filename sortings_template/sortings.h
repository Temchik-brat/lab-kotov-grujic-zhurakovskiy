#pragma once
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

// Вспомогательные функции

// Создаёт массив и заполняет его случайными целыми числами от 0 до 99. (уже реализована)
int* generateArray(int arraySize) {
    // Инициализируем генератор случайных чисел.
    srand(time(NULL));

    int* arrTemp = (int*)malloc(arraySize * sizeof(int));

    // Если выделить память не удалось, возвращаем NULL.
    if (arrTemp == NULL) {
        return NULL;
    }

    for (int i = 0; i < arraySize; i++) {
        arrTemp[i] = rand() % 100;
    }

    return arrTemp;
}

// Копирует элементы из исходного массива baseArray в рабочий массив currentArray. (уже реализована)
void copyArray(int* baseArray, int* currentArray, int size) {
    for (int i = 0; i < size; i++) {
        currentArray[i] = baseArray[i];
    }
}

// Выводит на экран индекс и значение каждого элемента массива. (уже раелизована)
void printArray(int* array, int arraySize) {
    for (int i = 0; i < arraySize; i++) {
        printf("%d: %d\n", i, array[i]);
    }
}

// Сохраняет результаты сортировок в файл. (ЛАЗАР)
void saveResults(char** names, double* times, const char* fileName) {
    FILE* file;
    if (fopen_s(&file, fileName, "w") != 0 || file == NULL) {
        printf("Greska pri otvaranju fajla!\n");
        return;
    }

    for (int i = 0; i < 4; i++) { // ili 5 kada dodate 5. algoritam
        fprintf(file, "%s: %.6f seconds\n", names[i], times[i]);
    }

    fclose(file);
    printf("Rezultati su sacuvani u fajl %s\n", fileName);
}

// Выводит таблицу результатов на экран. (АНДРЕЙ)
void printTable(char** names, double* times) {
    // Эту функцию нужно реализовать самостоятельно.
}

// Алгоритмы сортировки
// Сейчас функции ниже только выводят сообщения.
// Замени printf в каждой функции кодом соответствующей сортировки.
// Для сортировки по своему варианту создай ещё одну функцию по этому образцу.

// Пузырьковая сортировка   (ЛАЗАР)
void bubbleSort(int* array, int arraySize) {

    for (int i = 0; i < arraySize - 1; i++) {
        int flag = 0;
        for (int j = 0; j < arraySize - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                flag = 1;
            }
        }
        if (flag == 0) {
            break;
        }
    }
}

// Сортировка слиянием (рекурсивный вариант)    (АНДРЕЙ)
void mergeSortRec(int* array, int arraySize) {
    if (arraySize <= 1) {
        return;
    }

    int mid = arraySize / 2;

    mergeSortRec(array, mid);
    mergeSortRec(array + mid, arraySize - mid);

    int* tempArray = (int*)malloc(arraySize * sizeof(int));

    if (tempArray == NULL) {
        printf("Ошибка\n");
        exit(EXIT_FAILURE);
    }

    int left = 0;
    int right = mid;
    int k = 0;
}
    

// Сортировка слиянием (итеративный вариант)    (ЛАЗАР)
void mergeSort(int* array, int arraySize) {
    

    int* temp = (int*)malloc(arraySize * sizeof(int));

    for (int width = 1; width < arraySize; width *= 2) {
        for (int i = 0; i < arraySize; i += 2 * width) {

            int left = i;
            int mid = i + width;
            int right = i + 2 * width;

            if (mid > arraySize)
                mid = arraySize;

            if (right > arraySize)
                right = arraySize;

            int a = left;
            int b = mid;
            int k = left;

            while (a < mid && b < right) {
                if (array[a] <= array[b])
                    temp[k++] = array[a++];
                else
                    temp[k++] = array[b++];
            }

            while (a < mid)
                temp[k++] = array[a++];

            while (b < right)
                temp[k++] = array[b++];

            for (int j = left; j < right; j++)
                array[j] = temp[j];
        }
    }

    free(temp);
}
   

// Быстрая сортировка    (АНДРЕЙ)
void quickSort(int* array, int arraySize) {

    if (arraySize <= 1) {
        return;
    }

    int pivot = array[(arraySize - 1) / 2];
    int l = 0, r = arraySize - 1;

    while (l <= r) {
        while (array[l] < pivot) {
            l++;
        }

        while (array[r] > pivot) {
            r--;
        }

        if (l <= r) {
            int temp = array[l];
            array[l] = array[r];
            array[r] = temp;

            l++;
            r--;
        }
    }

    if (r > 0) {
        quickSort(array, r + 1);
    }

    if (l < arraySize - 1) {
        quickSort(array + l, arraySize - l);
    }
}   
// Сортировка выбором    (АРТУР)
void selectionSort(int* array, int arraySize) {

    for (int i = 0; i < arraySize - 1; i++) {
        int minIndex = i;

        
        for (int j = i + 1; j < arraySize; j++) {
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = array[i];
            array[i] = array[minIndex];
            array[minIndex] = temp;
        }
    }
}