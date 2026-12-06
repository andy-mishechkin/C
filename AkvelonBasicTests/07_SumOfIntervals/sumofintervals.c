/*
Write a function called sumIntervals/sum_intervals that accepts an array of intervals, and returns the sum of all the interval lengths. 
Overlapping intervals should only be counted once.
Intervals are represented by a pair of integers in the form of an array. The first value of the interval will always be less than the second value. 
Interval example: [1, 5] is an interval from 1 to 5. The length of this interval is 4.
Overlapping Intervals
List containing overlapping intervals:
[
   [1, 4],
   [7, 10],
   [3, 5]
]
The sum of the lengths of these intervals is 7. Since [1, 4] and [3, 5] overlap, we can treat the interval as [1, 5], which has a length of 4.
Examples:
sumIntervals( [
   [1, 2],
   [6, 10],
   [11, 15]
] ) => 9

sumIntervals( [
   [1, 4],
   [7, 10],
   [3, 5]
] ) => 7

sumIntervals( [
   [1, 5],
   [10, 20],
   [1, 6],
   [16, 19],
   [5, 11]
] ) => 19

sumIntervals( [
   [0, 20],
   [-100000000, 10],
   [30, 40]
] ) => 100000030
*/

#include <stdlib.h>
#include <stdio.h>

typedef struct {
   int first;
   int last;
} interval;

//Передача переменной size по ссылке, чтоб в функции через указатель менялось значение
// оригинальной переменной

void remove_interval(interval *v, int *count, int indexToRemove) {
   for (int i = indexToRemove; i < *count - 1; i++) 
      v[i] = v[i + 1];
   (*count)--;
}

/*
Когда отрезки НЕ пересекаются?
Отрезок A находится полностью левее отрезка B (конец A меньше начала B):
A: [---]
B:       [---]
A.last < B.first
Отрезок A находится полностью правее отрезка B (конец B меньше начала A):
A:       [---]
B: [---]
B.last < A.first
Чтобы отрезки пересекались, ни один из этих двух случаев не должен выполняться. То есть нужно инвертировать оба условия:
• Отрезок A не левее B: A.last >= B.first
• И отрезок A не правее B: B.last >= A.first
Когда выполняются оба условия одновременно, отрезки гарантированно накладываются друг на друга (или соприкасаются границами).
*/

int join_intervals(interval *v, int *p_size) {
   int is_joined = 0;
   for (int i = 0; i < *p_size - 1; i++) {
      for(int j = i+1; j < *p_size; j++) {
         if ((v[i].last >= v[j].first) && (v[j].last >= v[i].first)) {
            if(v[i].last < v[j].last)
               v[i].last = v[j].last;
            if(v[i].first > v[j].first)
               v[i].first = v[j].first;
            remove_interval(v, p_size, j); //Поскольку в функцию передан указатель, p_size - адрес переменной size, *p_size - значение size
            j--; // Важно: проверяем элемент, который встал на место удалённого
            is_joined = 1;
         }
      }
   }
   return is_joined;
}

/*
Рекомендация: Передавайте структуры по значению только если они очень маленькие (1–2 числа). 
Во всех остальных случаях используйте указатель, добавляя const, если функция не должна менять данные.
*/
void sum_intervals(interval *v, int size) {
   int is_joined;
   do {
      is_joined = join_intervals(v, &size);
   } while (is_joined == 1);

   int sum = 0;
   for (int i = 0; i < size; i++) {
      printf("Interval%d: {%d, %d}\n", i, v[i].first, v[i].last);
      sum += (v[i].last - v[i].first);
   }
   printf("Sum of intervals: %d\n", sum);
}

/*---------------------------------------------------------------------------------------------------------
Решение с qsort
----------------------------------------------------------------------------------------------------------
функция — компаратор (функция сравнения) для стандартной сортировки qsort
void * (указатель на пустоту): Стандартная функция qsort умеет сортировать любые массивы (числа, строки, структуры), 
поэтому она не знает их заранее и передаёт адреса двух сравниваемых элементов в виде универсальных «слепых» указателей void *.
*/
int compare_intervals(const void *a, const void *b) {
    /* 
    Приведение типов
    Напрямую обратиться к полям a->first нельзя — компилятор выдаст ошибку, так как не знает, что скрывается за void *
    */
    const interval *ia = (const interval *)a;
    const interval *ib = (const interval *)b;
    
    if (ia->first < ib->first) return -1;
    if (ia->first > ib->first) return 1;

    return 0;
}

long sum_intervals_qsort(const interval *v, size_t size) {
    if (size == 0) return 0;

    // Создаём копию массива, чтобы не изменять исходные данные
    interval *copy = malloc(size * sizeof(interval));
    if (!copy) return 0;
    for (size_t i = 0; i < size; i++) {
        copy[i] = v[i];
    }

    /* 1. Сортируем интервалы по начальной точке
    qsort (Quick Sort) — это встроенная в стандартную библиотеку Си (<stdlib.h>) универсальная функция для быстрой сортировки любых массивов.
    Поскольку язык Си не знает заранее, что именно лежит в твоём массиве (числа int, строки или твои структуры interval), 
    ему нужно объяснить два момента: сколько памяти занимает один элемент и как сравнивать два элемента между собой.
    1. copy (void *base) — указатель на начало массива, который нужно отсортировать.
    2. size (size_t nmemb) — количество элементов в массиве.
    3. sizeof(interval) (size_t size) — размер одного элемента в байтах (для структуры из двух int это обычно 8 байт). 
       Это нужно, чтобы qsort знал, на сколько байт сдвигаться в памяти для перехода к следующему элементу.
    4. compare_intervals (compar) — указатель на твою собственную функцию-компаратор, которая учит qsort сравнивать два интервала.
    После вызова qsort все интервалы выстраиваются строго по возрастанию левой границы first:
    • До qsort: {10, 20}, {1, 5}, {16, 19}, {5, 11}, {1, 6}
    • После qsort: {1, 5}, {1, 6}, {5, 11}, {10, 20}, {16, 19}
    Теперь пересекаться могут только соседние элементы, и всю задачу можно решить за один линейный проход слева направо.
    */
    qsort(copy, size, sizeof(interval), compare_intervals);

    long total_sum = 0;
    int current_first = copy[0].first;
    int current_last = copy[0].last;

    // 2. Проходим одним циклом и объединяем пересекающиеся
    for (size_t i = 1; i < size; i++) {
        if (copy[i].first <= current_last) {
            // Интервалы пересекаются — расширяем правую границу
            if (copy[i].last > current_last) {
                current_last = copy[i].last;
            }
        } else {
            // Пересечения нет — прибавляем длину текущего и начинаем новый
            total_sum += (long)current_last - current_first;
            current_first = copy[i].first;
            current_last = copy[i].last;
        }
    }

    // Добавляем последний накопленный интервал
    total_sum += (long)current_last - current_first;

    free(copy);
    return total_sum;
}


int main() {
   interval intervals[5][3] = {
      { {1, 4}, {7, 10}, {7, 8} },
      { {1, 2}, {6, 10}, {11, 15} },
      { {1, 4}, {7, 10}, {3, 5} },
      { {0, 20}, {-100000000, 10}, {30, 40} }
   };

   int size;
   interval interval5[] = { {1, 5}, {10, 20}, {1, 6}, {16, 19}, {5, 11} };

   for (int i = 0; i < 4; i++ ) {
      size = sizeof(intervals[i])/sizeof(intervals[i][0]);
      sum_intervals(intervals[i], size);
      printf("Sum from QSORT function %d: %ld\n", i + 1, sum_intervals_qsort(intervals[i], size));
      printf("--------------------------------------\n");
   }

   size = sizeof(interval5)/sizeof(interval5[0]);
   sum_intervals(interval5, size);
   printf("Sum 5 from QSORT function: %ld\n", sum_intervals_qsort(interval5, size));

   return 0;
}