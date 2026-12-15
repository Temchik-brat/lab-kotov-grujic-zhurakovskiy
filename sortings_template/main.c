// Шаблон для выполнения лабораторной работы № 1 по курсу «Основы программирования».
// Подробную информацию см. в readme.md.
// Кирилл Егоров, ННГУ, 2024. Переработано в 2026 году.

#include "sortings.h"
#include <windows.h>


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // Исходный массив. Заполняется один раз в начале программы.
    int* baseArray;

    // Рабочая копия массива. Именно её сортирует каждый алгоритм.
    int* currentArray;
    int arraySize = 0;

    // Моменты начала и окончания сортировки.
    clock_t start, end;

    // Время работы каждого алгоритма в секундах.
    double times[5];

    // Названия сортировок. Название и время одной сортировки
    // записываются в names и times под одним и тем же индексом.
    char** names;
    names = (char**)malloc(5 * sizeof(char*));
    // Не забудьте выделить память для массива названий!

    printf("Введите размер массива: ");
    if (scanf_s("%d", &arraySize) != 1 || arraySize <= 0) {
       printf("Некорректный размер массива\n");
       free(names);
       return 1;
    }

    baseArray = generateArray(arraySize);
    currentArray = (int*)malloc(arraySize * sizeof(int));
    copyArray(baseArray, currentArray, arraySize);

    // Пузырьковая сортировка
    start = clock();
    bubbleSort(currentArray, arraySize);
    end = clock();

    double timeBubble = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Пузырьковая сортировка: %d элементов, %.6f с\n",
           arraySize, timeBubble);
    // Добавить время в times, а название сортировки в names.
    times[0] = timeBubble;
    names[0] = "Пузырьковая сортировка";
    // Восстанавливаем исходный порядок элементов перед следующей сортировкой.
    copyArray(baseArray, currentArray, arraySize);

    // Рекурсивная сортировка слиянием
    start = clock();
    mergeSortRec(currentArray, arraySize);
    end = clock();

    double timemergeSortRec = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Рекурсивная сортировка слиянием: %d элементов, %.6f с\n",
           arraySize, timemergeSortRec);
    // Добавить время в times, а название сортировки в names.

    times[1] = timemergeSortRec;
    names[1] = "Рекурсивная сортировка слиянием";

    copyArray(baseArray, currentArray, arraySize);

    // Сортировка слиянием
    start = clock();
    mergeSort(currentArray, arraySize);
    end = clock();

    double timemergeSort = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Сортировка слиянием: %d элементов, %.6f с\n",
           arraySize, timemergeSort);
    // Добавить время в times, а название сортировки в names.
    times[2] = timemergeSort;
    names[2] = "Сортировка слиянием";

    copyArray(baseArray, currentArray, arraySize);

    // Быстрая сортировка
    start = clock();
    quickSort(currentArray, arraySize);
    end = clock();

    double timequickSort = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Быстрая сортировка: %d элементов, %.6f с\n",
           arraySize, timequickSort);
    // Добавить время в times, а название сортировки в names.
    times[3] = timequickSort;
    names[3] = "Быстрая сортировка";
    
        copyArray(baseArray, currentArray, arraySize);

    // Сортировка выбором
    start = clock();
    selectionSort(currentArray, arraySize);
    end = clock();

    double timeSelectionSort = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Сортировка выбором: %d элементов, %.6f с\n",
           arraySize, timeSelectionSort);

    times[4] = timeSelectionSort;
    names[4] = "Сортировка выбором";

    // Выводим таблицу результатов.
    printTable(names, times);

    // Сохраняем результаты в файл.
    saveResults(names, times, "result.txt");

    // Освобождаем выделенную память.
    free(baseArray);
    free(currentArray);
    free(names);

    return 0;
}
