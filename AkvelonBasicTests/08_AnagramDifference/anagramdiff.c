/*
A word is an anagram of another word if they have the same letters (usually in a different order).
Given two words, how many letters do you have to remove from them to make them anagrams?
Example
First word : c od e w ar s (4 letters removed)
Second word : ha c k er r a nk (6 letters removed)
Result : 10
*/

#include <stdio.h>
#include <string.h>

void create_anagram(const char *str1, const char *str2) {
	/*
	Создание массив-карту из 256 ячеек и заполняет все его элементы нулями.
	• Почему размер именно 256? В языке Си один стандартный символ (char) занимает 1 байт (8 бит). 
	  В 1 байт помещается ровно 2⁸ = 256 различных комбинаций (числа от 0 до 255). 
	  Поэтому массив такого размера гарантированно вмещает абсолютно любой однобайтовый символ (всю таблицу ASCII и расширенные кодировки).
	• Как символ становится индексом? Для компьютера символ 'a' — это просто число 97 (его код в таблице ASCII). Когда мы пишем seen['a'] = 1;, 
	  программа обращается к ячейке seen[97] и записывает туда единицу. Это работает мгновенно и избавляет от необходимости искать символ перебором.
	*/
	size_t str1_len = strlen(str1);
	size_t str2_len = strlen(str2);

	int seen[256] = {0};
	for (int i = 0; str1[i] != '\0'; i++) {
        seen[(unsigned char)str1[i]] = 1;
    }
	printf("Common symbols: ");
	size_t common_sym_amount = 0;
	for (int i = 0; str2[i] != '\0'; i++) {
		unsigned char c = (unsigned char)str2[i];
		if (seen[c] == 1) {
			common_sym_amount++;
            printf("%c ", c);
            seen[c] = 2; // Меняем статус, чтобы не выводить символ повторно
        }
	}
	printf(". Common symbols amount: %d\n", common_sym_amount);
	printf("\n");
	
	size_t str1_del_amount = str1_len - common_sym_amount;
	size_t str2_del_amount = str2_len - common_sym_amount;

	printf("Needs to remove %zu symbols from first string\n", str1_del_amount);
	printf("Needs to remove %zu symbols from second string\n", str2_del_amount);
	printf("Total removing: %zu\n", str1_del_amount + str2_del_amount);
}

int main(int argc, char *argv[]) {
	if(argc < 3) {
		fprintf(stderr, "Please enter the two words\n");
		return 1;
	}

    printf("First word: %s\n",argv[1]);
    printf("Second word: %s\n",argv[2]);

	create_anagram(argv[1], argv[2]);

    return 0;
}