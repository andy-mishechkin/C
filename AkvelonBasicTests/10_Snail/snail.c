#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

void print_array(const char *label, const int arr[], size_t len) {
    printf("%s", label);
    for (size_t i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

bool add_elem(int **snail, size_t *snail_size, size_t *snail_capacity, int elem) {
    if (*snail_size >= *snail_capacity) {
        size_t snail_new_capacity = (*snail_capacity == 0) ? 2 : (*snail_capacity * 2);
        int *temp = realloc(*snail, snail_new_capacity * sizeof(int));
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
            return false;
        }
        *snail = temp;
        *snail_capacity = snail_new_capacity;
    }
    (*snail)[(*snail_size)++] = elem;
    return true;
}

bool move_right(int **snail, size_t *snail_size, size_t *snail_capacity, int *arr, int start_pos, int end_pos) {
    for(int i = start_pos; i < end_pos; i++) {
        if (! add_elem(snail, snail_size, snail_capacity, arr[i])) 
            return false;
    }
    return true;
}

bool move_left(int **snail, size_t *snail_size, size_t *snail_capacity, int *arr, int start_pos, int end_pos) {
    for(int i = start_pos; i > end_pos; i--) {
        if (! add_elem(snail, snail_size, snail_capacity, arr[i]))
            return false;
    }
    return true;
}

bool move_up(int **snail, size_t *snail_size, size_t *snail_capacity, int size, int (*arr)[size], int column, int start_pos, int end_pos) {
    for(int i = start_pos; i > end_pos; i--) {
        if (! add_elem(snail, snail_size, snail_capacity, arr[i][column])) 
            return false;
    }
    return true;
}

bool move_down(int **snail, size_t *snail_size, size_t *snail_capacity, int size, int (*arr)[size], int column, int start_pos, int end_pos) {
    for(int i = start_pos; i < end_pos; i++) {
        if (! add_elem(snail, snail_size, snail_capacity, arr[i][column]))
            return false;
    }
    return true;
}

//Моя функция
bool get_snail(int **snail, size_t *snail_size, size_t *snail_capacity, int size, int (*arr)[size]) {
    int StartPos = 0;
    int EndPos = size - 1;
    while (true) {
        if (! move_right(snail, snail_size, snail_capacity, arr[StartPos], StartPos, EndPos) ||
            ! move_down(snail, snail_size, snail_capacity, size, arr, EndPos, StartPos, EndPos) ||
            ! move_left(snail, snail_size, snail_capacity, arr[EndPos], EndPos, StartPos) ||
            ! move_up(snail, snail_size, snail_capacity, size, arr, StartPos, EndPos, StartPos))
                return false;

        if (size % 2 == 0 ) {
            if (EndPos - StartPos == 1) break;
        }
        else {
            if (EndPos == StartPos) break;
        }
        StartPos++;
        EndPos--;
    }
    if (size % 2 != 0 ) {
        if (! add_elem(snail, snail_size, snail_capacity, arr[StartPos][StartPos]))
            return false;
    }
    return true;
}

bool get_snail2(int **snail, size_t *snail_size, size_t *snail_capacity, int size, int (*arr)[size]) {
    int StartPos = 0;
    int EndPos = size - 1;

    while (StartPos < EndPos) {
        if (!move_right(snail, snail_size, snail_capacity, arr[StartPos], StartPos, EndPos) ||
            !move_down(snail, snail_size, snail_capacity, size, arr, EndPos, StartPos, EndPos) ||
            !move_left(snail, snail_size, snail_capacity, arr[EndPos], EndPos, StartPos) ||
            !move_up(snail, snail_size, snail_capacity, size, arr, StartPos, EndPos, StartPos)) {
            return false;
        }
        StartPos++;
        EndPos--;
    }

    if (StartPos == EndPos) { // Сработает для любой нечётной матрицы (1x1, 3x3, 5x5...)
        if (! add_elem(snail, snail_size, snail_capacity, arr[StartPos][StartPos])) {
            return false;
        }
    }
    return true;
}

int *init_snail(size_t *snail_size, size_t *snail_capacity) {
    *snail_size = 0;
    *snail_capacity = 1;

    int *snail = malloc(*snail_capacity * sizeof(int));
    if (snail == NULL) {
        return NULL;
    }
    return snail;
}

int main() {

    int arr1[3][3] = { {1,2,3}, {4,5,6}, {7,8,9} };
    int arr2[4][4] = { {1,2,3,1}, {4,5,6,4}, {7,8,9,7}, {7,8,9,7} };
    int arr3[5][5] = { {1,2,3,1,0}, {4,5,6,4,8}, {7,8,9,7,4}, {7,8,9,7,2}, {2,4,7,8,0} };
    int arr4[6][6] = { {1,2,3,1,0,7}, {4,5,6,4,8,3}, {7,8,9,7,4,9}, {7,8,9,7,2,1}, {0,2,4,7,8,0}, {1,3,4,5,7,8} };

    size_t snail_size;
    size_t snail_capacity;

    int *snail = init_snail(&snail_size, &snail_capacity);
    if (snail == NULL) return 1;
    if (! get_snail2(&snail, &snail_size, &snail_capacity, 3, arr1))
        fprintf(stderr, "[!]ERROR. Out of memory\n");
    else
        print_array("Snail1: ", snail, snail_size);
    printf("\n");
    free(snail);

    snail = init_snail(&snail_size, &snail_capacity);
    if (snail == NULL) return 1;
    if (! get_snail2(&snail, &snail_size, &snail_capacity, 4, arr2))
        fprintf(stderr, "[!]ERROR. Out of memory\n");
    else
        print_array("Snail2: ", snail, snail_size);
    printf("\n");
    free(snail);

    snail = init_snail(&snail_size, &snail_capacity);
    if (snail == NULL) return 1;
    if (! get_snail2(&snail, &snail_size, &snail_capacity, 5, arr3))
        fprintf(stderr, "[!]ERROR. Out of memory\n");
    else
        print_array("Snail3: ", snail, snail_size);
    printf("\n");
    free(snail);

    snail = init_snail(&snail_size, &snail_capacity);
    if (snail == NULL) return 1;
    if (! get_snail2(&snail, &snail_size, &snail_capacity, 6, arr4))
        fprintf(stderr, "[!]ERROR. Out of memory\n");
    else
        print_array("Snail4: ", snail, snail_size);
    printf("\n");
    free(snail);

    return 0;
}
