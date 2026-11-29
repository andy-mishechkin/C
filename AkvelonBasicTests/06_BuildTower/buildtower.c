/*
Build a pyramid-shaped tower, as an array/list of strings, given a positive integer number of floors. 
A tower block is represented with "*" character.
For example, a tower with 3 floors looks like this:
[
  "  *  ",
  " *** ", 
  "*****"
]
And a tower with 6 floors looks like this:
[
  "     *     ", 
  "    ***    ", 
  "   *****   ", 
  "  *******  ", 
  " ********* ", 
  "***********"
]
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_array(const char arr[], int len) {
    for (int i = 0; i < len; i++) {
        printf("%c", arr[i]);
    }
    printf("\n");
}


int str_to_num(char *str) {
  if (str == NULL || *str == '\0') 
    return -1;
  char *endptr;
  /*
  strtol возвращает long, если нужно возвращать int, то необходимо преобразование
  */
	long num = strtol(str, &endptr, 10);
	if (*endptr == '\0' && num > 0 && num <= 1000) // - ограничение max и min для  преобразования в int
    return (int)num; 
  return -1;
} 

void build_tower2(int n) {
  const int floor_row = n*2 - 1;
  const int floor_center = n - 1;

  char (*tower)[floor_row] = malloc(sizeof(char[n][floor_row]));
  if (tower == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    return;
  }

  /*
  Функция memset из библиотеки <string.h> сверхбыстро заполняет указанный участок памяти одним и тем же байтом (символом) 
  без необходимости писать ручные циклы.
  Её сигнатура: memset(адрес_начала, чем_заполнить, сколько_байт).
  Ее работа в данном цикле:
  memset(tower[i], ' ', floor_row); - Заливаем весь этаж пробелами, tower[i] — адрес самого первого элемента текущей строки 
  (то же самое, что &tower[i][0]).
  memset(&tower[i][floor_center - i], '*', 2 * i + 1); - перезаписываем центр звездочками
  На каждом этаже звездочки сдвигаются влево от центра на i шагов.
  Для i = 1: 2 - 1 = 1. Значит, берем адрес ячейки с индексом 1 (&tower[1][1]).
  Примечание: амперсанд & обязателен, потому что tower[1][1] — это сам символ (значение), а memset требует адрес в памяти, куда этот символ
  2 * i + 1 - На нулевом этаже (i = 0) звездочка 1, на каждом следующем добавляется по две штуки (одна слева, одна справа).
  */
  for(int i = 0; i < n; i++) {
    memset(tower[i], ' ', floor_row); // Заполняем весь этаж пробелами
    memset(&tower[i][floor_center - i], '*', 2 * i + 1);
    printf("floor:%d ",i);
    print_array(tower[i], floor_row);
  }
  free(tower);
}

void build_tower(int n) { 
  const int floor_row = n*2 - 1;
  const int floor_center = n - 1;
  /*
  Указатель используется потому, что функция malloc выделяет память в «куче» и возвращает не сам массив, а адрес его начала в памяти.
  Чтобы программа могла обращаться к этой памяти как к двумерному массиву (через tower[i][j]), компилятору нужно знать размер одной строки (шаг смещения в памяти).
  Как это работает под капотом
  1. Что возвращает malloc?
     malloc возвращает бестиповый указатель void* — просто адрес первого байта выделенного блока памяти.
  2. Почему именно (*tower)[...] (указатель на массив)?
     Скобки вокруг *tower критически важны из-за приоритета операций в Си:
	  • char (*tower)[10] — это указатель на массив из 10 символов. Когда вы пишете tower[1], компилятор отступает от начала памяти ровно на 10 байт (на следующую строку).
	  • char *tower[10] (без скобок) — это массив из 10 указателей, что совсем не то, что нам нужно.
  */

  char (*tower)[floor_row] = malloc(sizeof(char[n][floor_row]));
  if (tower == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    return;
  }
	for(int i = 0; i < n; i++) {
    int c_up = floor_center;
    for(int c_down = floor_center; c_down >= 0; c_down--) {
      if (c_down >= (floor_center - i))
        tower[i][c_down] = '*';
      else
        tower[i][c_down] = ' ';
      
      if (c_up <= (floor_center + i))
        tower[i][c_up] = '*';
      else
        tower[i][c_up] = ' ';
      c_up++;
    }
    printf("floor:%d ",i);
    print_array(tower[i], floor_row);
  }
  free(tower);
}

int main(int argc, char *argv[]) {
	if(argc < 2) {
		fprintf(stderr, "Please enter amount of floors\n");
		return 1;
	}

  int num_of_floors = str_to_num(argv[1]);
  if (num_of_floors == -1) {
    fprintf(stderr, "Wrong amount of symbols has been specified\n");
		return 1;
  }
  build_tower(num_of_floors);
  build_tower2(num_of_floors);
  return 0;
}