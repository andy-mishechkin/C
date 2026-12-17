#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

int main() {

    int arr1[3][3] = { {1,2,3}, {4,5,6}, {7,8,9} };
    int arr2[3][3] = { {1,2,3}, {8,9,4}, {7,6,5} };

    int arr3[4][4] = { {1,2,3,1}, {4,5,6,4}, {7,8,9,7}, {7,8,9,7} };
    int arr4[4][4] = { {1,2,3,4}, {5,6,7,8}, {9,10,11,12}, {13,14,15,16} };

}

void add_elem(int *snail, size_t snail_size, size_t snail_capacity, int elem) {
    if (snail_size == snail_capacity) {
        size_t snail_new_capacity = snail_capacity + 1;
        int *temp = realloc(snail, snail_new_capacity * sizeof(int));
        /*
        • snail_new_capacity * sizeof(int) — вычисляет новый объём памяти в байтах. Например, если вместимость выросла до 8 элементов, 
            а один int занимает 4 байта, функция запросит 8 * 4 = 32 байта.
        • realloc(arr, ...) — функция из <stdlib.h>, которая пытается расширить текущий блок памяти по адресу arr.
            Если сразу за старым блоком в куче есть свободное место, она просто расширяет его на месте и возвращает тот же адрес.
        • Если места рядом нет, она находит новый свободный участок нужного размера, копирует туда все старые элементы, освобождает старый блок и возвращает адрес нового места.
        • Если оперативной памяти не хватило, она ничего не меняет, оставляет старый блок нетронутым и возвращает NULL.
        • int *temp = ... — результат сохраняется именно во временную переменную temp, а не сразу в arr. 
            Если бы мы написали arr = realloc(...) и память закончилась, arr перезаписался бы значением NULL, 
            и мы навсегда потеряли бы адрес старого массива (произошла бы утечка памяти).
        */
        if (temp == NULL) {
            free(snail);
            fprintf(stderr, "[!]ERROR. Out of memory\n");
            return 1;
        }
        snail = temp;
        snail_capacity = snail_new_capacity;
    }
    snail[snail_size++] = elem;
}

void move_with_increase(int *snail, size_t snail_size, size_t snail_capacity, int *arr, int start_pos, int end_pos) {
    for(int i = start_pos; i < end_pos; i++)
        add_elem(snail, snail_size, snail_capacity, arr[i]);
}

void move_with_decrease(int *snail, size_t snail_size, size_t snail_capacity, int *arr, int start_pos, int end_pos) {
    for(int i = start_pos; i > end_pos; i--)
        add_elem(snail, snail_size, snail_capacity, arr[i]);
}


void get_rings(int size, int arr[size][size]) {
    size_t snail_size = 0;
    size_t snail_capacity = 1;

    int *snail = malloc(snail_capacity * sizeof(int));
    if (snail == NULL) {
        return 1;
    }
}

