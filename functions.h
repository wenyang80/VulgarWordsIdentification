// this file tells the compiler what functions exist and their parameters
// all functions used by tokenizer.c are declared here

#ifndef FUNCTIONS_H     // prevents duplication of this header file
#define FUNCTIONS_H


// Converts a word to lowercase 
void to_lower_case(char *s);


// Load stopwords from stopwords.txt into a 2D array 
void load_stopwords(char stopwords[][32], int *stop_count);


// Returns 1 if word is a stopword, else 0 
int is_stopword(char *word, char stopwords[][32], int stop_count);


// Tokenize and analyze the file (main analysis function) 
void analyze_file(char *filepath, char stopwords[][32], int stop_count);


// Removes spaces from a string 
void remove_space(char *input, char *output);


// Calculates severity/hash value of a toxic word 
int calculate_hash(const char *word);


// Prints toxic word with its severity 
void severity_toxic_words(char arr[][64], int count);


// Check if a toxic word already exists in the dictionary file 
int does_word_exist(char *filename, char *word);


// Asks the user a Yes/No question and validates the input
int yes_or_no(char *question);


// Adds user-provided toxic words to toxicwords.txt 
int add_toxic_words();


int bubble_sort(int toxic_freq[], char toxic_word[][64], int toxic_found_count);

void swap_num(int *x, int *y);

void swap_word(char word1[64], char word2[64]);

int partition(char word_arr[][64], int array[], int low, int high);

void quicksort_recursion(char word_arr[][64], int array[], int low, int high);

void quick_sort(char word_arr[][64] ,int array[], int length);

int check_file_name( char file_name[256]);

int rename_analysis_file();

//accessing local variables in functions for comparing results stage 5

typedef struct{
    int toxicWord;
    float toxicPercent;
    int toxic_freq_length;
}results;//struct named results

extern results compare;//stage 5 struct declaration object

#endif // FUNCTIONS_H
