#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long ull;

void print_array(const char *label, const ull arr[], ull len) {
    printf("%s", label);
    for (ull i = 0; i < len; i++) {
        printf("%llu ", arr[i]);
    }
    printf("\n");
}

// Функция без массива чисел Фибоначи
ull *productFib(ull prod) {
    ull *result = malloc(3 * sizeof(ull));
    if (result == NULL) {
        return NULL;
    }

    ull a = 0;
    ull b = 1;

    while (a * b < prod) {
        ull next = a + b;
        a = b;
        b = next;
    }

    result[0] = a;
    result[1] = b;
    result[2] = (a * b == prod) ? 1 : 0;

    return result;
}

// Функция с массивом Фибоначи (сделал для закрепления передачи массива в функцию)
ull *productFib2(const ull fibo[], ull size, ull prod) {
    ull *result = malloc(3 * sizeof(ull));
    if (result == NULL) {
        return NULL;
    }

    for (ull i = 1; i < size; i++) {
        if (fibo[i] * fibo[i-1] >= prod) {
            result[0] = fibo[i-1];
            result[1] = fibo[i];
            result[2] = (fibo[i] * fibo[i-1] == prod) ? 1 : 0;

            return result;
        }
    }
    free(result);
    return NULL;
}

int main(int argc, char *argv[]) {
    if(argc < 2) {
		fprintf(stderr, "Please enter the prod number\n");
		return 1;
	}

    char *endptr;

	ull prod = strtoull(argv[1], &endptr, 10);
	if (*endptr == '\0') {
        printf("Prod Number: %llu\n", prod); 
    } 
	else {
        fprintf(stderr, "Wrong symbols in Prod Number\n");
    	return 1;
    }
   
    const ull fib_end = 94ULL;
    
    // Массив чисел Фибоначи
    ull *fibo = malloc(fib_end * sizeof(ull));
    if (fibo == NULL) return 1;

    fibo[0] = 0;
    fibo[1] = 1;
    for (ull i = 2; i < fib_end; i++ )
        fibo[i] = fibo[i - 1] + fibo[i - 2];
    print_array("Fibo number", fibo, fib_end);

    printf("\nResults of functions.\n");
    ull *result = productFib(prod);
    ull result_size = 3;
    print_array("Result of productFib: ", result, result_size);

    ull *result2 = productFib2(fibo, fib_end, prod);
    if (result2 != NULL) 
        print_array("Result of productFib: ", result2, result_size);

    free(fibo);
    free(result);
    free(result2);

    return 0;
}