#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <regex.h>

#define MAX_TEXT_SIZE 500 
#define MAX_WORDS 100    
#define MAX_WORD_LENGTH 50

//-------------------------------------------------------------
void display_results(int total_words, const char* search_word, int frequency) {
    printf("\nResults:\n");
    printf("Total words: %d\n", total_words);
    printf("Frequency of '%s': %d\n", search_word, frequency);
}
//-------------------------------------------------------------

void read_input_file(const char* filename, char* text) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: The file '%s' was not found.\n", filename);
        text[0] = '\0';
        return;
    }

    text[0] = '\0';
    char buffer[MAX_TEXT_SIZE];

    while (fgets(buffer, sizeof(buffer), file)) {
        if (strlen(text) + strlen(buffer) < MAX_TEXT_SIZE) {
            strcat(text, buffer);
        } 
    }
    
    fclose(file);
}

int split_words_regex(const char* text, char words[][MAX_WORD_LENGTH]) {  
    char* word_pattern = "\\b\\w+\\b";  

    regex_t word_regex;  
    if (regcomp(&word_regex, word_pattern, REG_EXTENDED)) {  
        printf("Regex compilation failed\n");  
        return 0;  
    }

    int word_count = 0;  
    const char* current_pos = text;  
    regmatch_t match;  
  
    while (word_count < MAX_WORDS &&  
           regexec(&word_regex, current_pos, 1, &match, 0) == 0) {  

        int word_length = match.rm_eo - match.rm_so;  

        if (word_length >= MAX_WORD_LENGTH)  
            word_length = MAX_WORD_LENGTH - 1;  

        strncpy(words[word_count], current_pos + match.rm_so, word_length);  

        words[word_count][word_length] = '\0'; 

        word_count++; 
        
        current_pos += match.rm_eo; 
    }  

    regfree(&word_regex);  
    return word_count;  
}  

int split_words(char* text, char words[][MAX_WORD_LENGTH]) {
    int word_count = 0;
    char current_word[MAX_WORD_LENGTH];
    int current_length = 0;
    
    for (int i = 0; text[i] != '\0' && word_count < MAX_WORDS; i++) {
        if (text[i] == ' ') {
            if (current_length > 0) {
                current_word[current_length] = '\0';
                strcpy(words[word_count], current_word);
                word_count++;
                current_length = 0;
            }
        } else {
            if (current_length < MAX_WORD_LENGTH - 1) {
                current_word[current_length] = text[i];
                current_length++;
            }
        }
    }
    
    if (current_length > 0 && word_count < MAX_WORDS) {
        current_word[current_length] = '\0';
        strcpy(words[word_count], current_word);
        word_count++;
    }
    
    return word_count;
}

int count_word_frequency(char words[][MAX_WORD_LENGTH], int word_count, const char* target) {
    int count = 0;
    for (int i = 0; i < word_count; i++) {
        if (strcmp(words[i], target) == 0) {
            count++;
        }
    }
    return count;
}

int main() {
    char text[MAX_TEXT_SIZE];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    char search_word[MAX_WORD_LENGTH];
    
    // Read the file
    read_input_file("input.txt", text);
    
    if (text[0] == '\0') {
        // Exit if file was empty or not found
        return 1;  
    }
    
    // Split text into words
    int word_count = split_words_regex(text, words);
    
    // Get word to search from user
    printf("Enter a word to search: ");
    scanf("%s", search_word);
    
    // Count frequency
    int frequency = count_word_frequency(words, word_count, search_word);
    
    // Display results
    display_results(word_count, search_word, frequency);
    
    return 0;
}