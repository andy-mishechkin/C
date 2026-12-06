/*
A word is an anagram of another word if they have the same letters (usually in a different order).
Given two words, how many letters do you have to remove from them to make them anagrams?
Example
First word : c od e w ar s (4 letters removed)
Second word : ha c k er r a nk (6 letters removed)
Result : 10
*/

#include <stdio.h>

int main(int argc, char *argv[]) {
	if(argc < 3) {
		fprintf(stderr, "Please enter the two words\n");
		return 1;
	}

    printf("First word: %s\n",argv[1]);
    printf("Second word: %s\n",argv[2]);

    return 0;
}