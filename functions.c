// functions.c
// Implementations of helper functions declared in functions.h

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <errno.h>
#include "functions.h"   // include the header file
results compare; // stage 5 struct

// function that converts words to lower-case
void to_lower_case(char *s) {
    for (int i = 0; s[i]; i++)
        s[i] = tolower(s[i]);
}

// load stopwords from stopwords.txt into the provided array
void load_stopwords(char stopwords[][32], int *stop_count) {
    FILE *stop = fopen("stopwords.txt", "r");
    if (stop == NULL) {
        printf("ERROR: stopwords.txt not found.\n");
        return;
    }

    // reads stopword.txt line-by-line
    while (fgets(stopwords[*stop_count], sizeof(stopwords[0]), stop)) {

        // trim newline(s) and skip empty lines
        stopwords[*stop_count][strcspn(stopwords[*stop_count], "\r\n")] = '\0';

        if (stopwords[*stop_count][0] != '\0')
            (*stop_count)++;  // count number of stop words
    }

    fclose(stop);
    printf("Loaded %d stopwords.\n\n", *stop_count);
}

// linear search function to check whether a word is a stopword
int is_stopword(char *word, char stopwords[][32], int stop_count) {
    for (int i = 0; i < stop_count; i++)
        if (strcmp(word, stopwords[i]) == 0) // compare each word with the stop word
            return 1;

    return 0;
}

// Hash severity function 
int calculate_hash(const char *word) {

    // we use 5381 as it is a prime number and effectively reduces collision rate and it is used in djb2 hash algorithm
    unsigned int hash = 5381;
    int value;

    // letters, symbols, numbers seen more often in toxic words
    char *toxic_letter[] = {"s","t","c","k","f","b","d","p","h"};
    char *toxic_symbol[] = {"!","@","#","$","%","^","&","+","-","_"};
    char *toxic_number[] = {"0","1","3","4","5","7"};

    int L = sizeof(toxic_letter)/sizeof(toxic_letter[0]);
    int S = sizeof(toxic_symbol)/sizeof(toxic_symbol[0]);
    int N = sizeof(toxic_number)/sizeof(toxic_number[0]);


    while (*word) {
        char letter = *word;
        value = letter;

        // check symbols
        for (int i = 0; i < S; i++)
            if (letter == toxic_symbol[i][0])
            // makes the sum lager if the common symbols exists in the word
                value += 9;

        // check numbers
        for (int i = 0; i < N; i++)
            if (letter == toxic_number[i][0])
            // makes the sum lager if the common numbers exists in the word
                value += 9;

        // check letters
        for (int i = 0; i < L; i++)
            if (letter == toxic_letter[i][0])
            // makes the sum lager if the common letter exists in the word
                value += 9;

        hash = (hash * 31) + value;

        // increment to the next letter in the word
        word++;
    }

    return hash % 10;   // normalise severity between 0–9
}

// Remove spaces inside a string (eg "stupid kid" → "stupidkid")
void remove_space(char *input, char *output) {

    int j = 0;

    // loop through each character in the word
    for (int i = 0; input[i]; i++) {
        if (input[i] != ' ') {
            // adds non space charcters to a different string; removing spaces
            output[j] = tolower(input[i]);
            j++;
        }
    }
    // adds a null charcter to the end of the string
    output[j] = '\0';
}


// Print severity of each toxic word
void severity_toxic_words(char arr[][64], int count) {

    char cleaned[64];
    char result[64];

    // loop throught the array
    for (int i = 0; i < count; i++) {
        remove_space(arr[i], cleaned);
        int sev = calculate_hash(cleaned);

        // using snprintf prevents buffer overflows
        snprintf(result, sizeof(result), "%s = %d", arr[i], sev);
        printf("%s\n", result);
    }
}

//swaps two numbers
void swap_num(int *x, int *y){
    int temp = *x;       // hold a number temporarily while swapping
    *x = *y;
    *y = temp;
}

// swaps two words
void swap_word(char word1[64], char word2[64]) {
    char temp[64];        // holds a word temporarily while swapping
    strcpy(temp, word1);
    strcpy(word1, word2);
    strcpy(word2, temp);
}

// parallel sorts frequncy of a word and the word itslef in decending order
int bubble_sort(int word_freq[], char word_arr[][64], int word_found_count){
    bool flag = false;
    int i = 0;                          // counter for the number of passes

    do{
        flag = false;
        
        // loop through the array of numbers without going to the last one which will be sorted after every pass
        for (int j = 0; j < (word_found_count - 1 - i); j++){
            if (word_freq[j] < word_freq[j+1]){       
                swap_num(&word_freq[j],&word_freq[j+1]);      // swap mechanism for the frequnecy
                swap_word(word_arr[j],word_arr[j+1]);       // swap mechamisnfor word

                flag = true;        // if a swap happens flag is true i.e. array isnt sorted yet
            }
        }
        i++;                        // increment pass

    }while(flag);                   // will run till flag is false i.e. when both lists are sorted in decending order

    return 0;
}

// creates a partition in the array based on a pivot point
int partition(char word_arr[][64], int array[], int low, int high){
    
    int pivot_index = low + (rand() % (high - low + 1));        // randomizes the pivot selection to increase efficiency

    // moves the pivot to the end if it is not at the end
    if (pivot_index != high){
        swap_num(&array[pivot_index], &array[high]);

        swap_word(word_arr[pivot_index], word_arr[high]);
    }

    int pivot_value = array[high];      // compare value which is the last number in the array

    int i = low;        // index 0 in the array

    // loops through the array
    // checks if value > pivot 
    // parallel sorts the word and frequncy in decending order
    for( int j = low; j < high; j++){

        if (array[j] >= pivot_value){

            // if yes it moves it to the index i
            swap_num(&array[i], &array[j]);
            swap_word(word_arr[i], word_arr[j]);
            i++;        //increment i
        }
    }

    // places the pivot in its original correct posiiton
    swap_num(&array[i], &array[high]);
    swap_word(word_arr[i], word_arr[high]);

    return i;       // returns the index of the pivot after the list is sorted
}

// this is where the sorting happens
void quicksort_recursion(char word_arr[][64], int array[], int low, int high){

    // Base Case : checks if the list enough elements to carry out the soritng
    if (low < high){

        // calls the partition function to sort the array
        // numbers less than the pivot go to the left hand side
        // numbers greadter than the pivot go to the right hand side
        int pivot_index = partition(word_arr, array, low, high);      

        quicksort_recursion(word_arr, array, low, pivot_index - 1);     // sorting mechanism for the sub-list on the left side of the pivot
        quicksort_recursion(word_arr, array, pivot_index + 1, high);    // sorting mechanism for the sub-list on the right side of the pivot
    }
}

void quick_sort(char word_arr[][64] ,int array[], int length){
    srand(time(NULL));      // seed the random generator function to full randomize the number chosen

    // starts the recursion with the word array, frequency array, index and the last index in the array
    // we use lenght - 1 to avoid the index out of bounds error
    quicksort_recursion(word_arr, array, 0, length - 1); 
}


// tokenize and analyze the file at filepath using stopwords
void analyze_file(char *filepath, char stopwords[][32], int stop_count) {

    FILE *file = fopen(filepath, "r");
    if (file == NULL) {
        printf("ERROR: Could not open file '%s'\n", filepath);
        return;
    }

    char line[300];
    char *token;
    const char *delim = " ,.!\t?;:\"()[]{}\n\r";

    int total = 0, kept = 0;

    // variables for unique kept words
    char unique[5000][32]; // stores unique non-stopwords
    int unique_count = 0;

    // store non-stopwords for toxic analysis
    char non_stopwords[10000][32]; // store each non-stopword occurrence
    int non_stop_count = 0;

    // reads user file line by line
    while (fgets(line, sizeof(line), file)) {

        token = strtok(line, delim); // reads a word until a delimeter is found

        while (token != NULL) {

            to_lower_case(token); // function that converts words to lower-case
            total++; // incrementation of words found in the file

            if (!is_stopword(token, stopwords, stop_count)) { // function checks if the word is a stop word or not

                kept++; // increases the counter of words that are not excluded (non-stop words)

                // save this non-stopword for toxic checking later
                if (non_stop_count < 10000) {
                    strcpy(non_stopwords[non_stop_count], token);
                    non_stop_count++;
                }

                // check if this word is already counted as unique
                int found = 0;
                for (int i = 0; i < unique_count; i++) {
                    if (strcmp(token, unique[i]) == 0) {
                        found = 1;
                        break;
                    }
                }
                
                if (!found) {
                    strcpy(unique[unique_count], token);
                    unique_count++;
                }
            }

            token = strtok(NULL, delim);
        }
    }
    // we want to get all the words in the text file excluding stop words
    char word_arr[5000][64];        // stores each word
    int word_freq[5000] = {0};      // stores the respective frequency of each word
    int word_count = 0;             // counter for the number of words

    // loop through the non_stopwords
    for (int i = 0; i < non_stop_count; i++){
        
        int found = 0;      // flag for weather the word is found or not

        // loop through the word_arr
        for (int j = 0; j < word_count; j++ ){
            if (strcmp(non_stopwords[i],word_arr[j]) == 0){     // if the word exists 
                word_freq[j]++;                                 // increment its frequncy
                found = true;                                   
                break;                                          // stop search since we found a match
            }
        }

        if (!found){                                                // if the word doesnt exist in word_arr
            strcpy(word_arr[word_count], non_stopwords[i]);         // add it to word arr
            word_freq[word_count] = 1;                              // set its frequency to 1
            word_count++;                                           // increment count
        }
    }
 
    fclose(file);

    // calculates lexical diversity index
    float lexical_index = 0.0f;
    if (total > 0)
        lexical_index = (float)unique_count / (float)total;

    float avg_word_len = 0.0f;
    int total_chars = 0;

    for (int i = 0; i < non_stop_count; i++)
        total_chars += strlen(non_stopwords[i]);

    if (non_stop_count > 0)
        avg_word_len = (float)total_chars / (float)non_stop_count; // calculate average word length


    /* -----------------------------
       TOXIC WORD DETECTION SECTION
       ----------------------------- */

    FILE *toxic = fopen("toxicwords.txt", "r");// opens toxicwords file
    if (toxic == NULL) {
        printf("ERROR: toxicwords.txt not found\n");// error message if no file found
        return;
    }

    char toxicList[3000][64];// 3000 words with each 64 in length 
    int toxicCount = 0;

    while (fgets(toxicList[toxicCount], sizeof(toxicList[0]), toxic)) {//stores each line in txt into array
        toxicList[toxicCount][strcspn(toxicList[toxicCount], "\r\n")] = '\0';// replacing \r\n with \0 so that start and end of each toxic word can be known
        to_lower_case(toxicList[toxicCount]);// make all toxicwords unifrom

        if (toxicList[toxicCount][0] != '\0')// ensure empty lines are not included
            toxicCount++;
    }

    fclose(toxic);

    // arrays to record toxic word frequency
    char toxicFound[3000][64]; // store each toxic word we found
    int toxicFreq[3000] = {0}; // store the number of times the toxic word appeared (frequency)
    int toxicFoundCount = 0;   // counter for the number of toxic words
    int toxicWord = 0;

    // compare stored non-stopwords with toxic list
    for (int i = 0; i < non_stop_count; i++) {
        for (int j = 0; j < toxicCount; j++) {

            if (strcmp(non_stopwords[i], toxicList[j]) == 0) {

                toxicWord++; // increment the toxicword counter if it is a toxic word

                // record frequency for this specific toxic word
                int seen = 0;
                for (int k = 0; k < toxicFoundCount; k++) {
                    if (strcmp(non_stopwords[i], toxicFound[k]) == 0) { // loop is to check if the current toxic word has appeared before
                        toxicFreq[k]++; // increase the frequency of the toxic word by 1
                        seen = 1;
                        break; // exit the loop
                    }
                }

                if (!seen && toxicFoundCount < 3000) {
                    strcpy(toxicFound[toxicFoundCount], non_stopwords[i]); // adds toxic word if it has been detected for the first time
                    toxicFreq[toxicFoundCount] = 1; // set the new toxic word frequency to 1
                    toxicFoundCount++;
                }

                break;
            }
        }
    }

    int toxic_freq_length = sizeof(toxicFreq) / sizeof(toxicFreq[0]);   // length of toxicFreq
    int word_freq_length = sizeof(word_freq) / sizeof(word_freq[0]);    // length of word_freq


    // chooses which sorting algotrithm to use depending on the number of elements they have
    if (word_freq_length >= 0 && word_freq_length <= 20){
        bubble_sort(word_freq, word_arr, word_freq_length);
    }else{
        quick_sort(word_arr, word_freq, word_freq_length);
    }
    if (toxic_freq_length >= 0 && toxic_freq_length <= 20){
        bubble_sort(toxicFreq, toxicFound, toxic_freq_length);
    }else{
        quick_sort(toxicFound, toxicFreq, toxic_freq_length);
    }
  
    
    
    float toxicPercent = 0.0f;
    if (total > 0){
        toxicPercent = ((float)toxicWord / (float)total) * 100.0f;
    }

    // menu input validation loops
    int toxic_num;
    int word_num;

    do{
        
        printf("Enter the number of top toxic words to display (0 to %d): ", toxicCount);

        // Check if user entered a valid number
        if (scanf("%d", &toxic_num) != 1) {

                // clear the entire input buffer until newline
                int c;
                while ((c = getchar()) != '\n' && c != EOF){
                printf("Invalid option. Please enter a number (0 - %d).\n", toxicCount);
                continue;
                }

            }
    }while( toxic_num < 0);

    do{
        printf("Enter the number of top frequent words to display (0 to %d): ", word_count);

        // Check if user entered a valid number
        if (scanf("%d", &word_num) != 1) {

                // clear the entire input buffer until newline
                int c;
                while ((c = getchar()) != '\n' && c != EOF){
                printf("Invalid option. Please enter a number (0 - %d).\n", word_count);
                continue;
                }

            }
    }while( word_num < 0);


    // save analysis into analysis_report.txt
    FILE *report = fopen("analysis_report.txt", "a");

    if (report == NULL) {
        printf("ERROR: Could not create analysis_report.txt\n");
        return;
    }
    
        // print the file header
        fprintf(report, "========================================\n");
        fprintf(report, "          FILE ANALYSIS REPORT\n");
        fprintf(report, "========================================\n\n");

        fprintf(report, "File analyzed: %s\n\n", filepath);

        // print basic statistics
        fprintf(report, "Total tokens (raw): %d\n", total);
        fprintf(report, "Tokens kept (non-stopwords): %d\n", kept);
        fprintf(report, "Unique kept words: %d\n", unique_count);
        fprintf(report, "Lexical diversity index: %.3f\n", lexical_index);
        fprintf(report, "Average word length: %.2f characters\n\n", avg_word_len);

        fprintf(report, "----------------------------------------\n");
        fprintf(report, "          Toxic Word Detection\n");
        fprintf(report, "----------------------------------------\n");

        // print toxic word statistics
        fprintf(report, "Toxic words found: %d\n", toxicWord);
        fprintf(report, "Percentage of toxic words: %.2f%%\n\n", toxicPercent);

        fprintf(report, "Toxic word frequencies:\n");
        for (int i = 0; i < toxicFoundCount; i++)
            fprintf(report, "  %-10s : %d\n", toxicFound[i], toxicFreq[i]);

        fprintf(report, "\nSeverity ratings(9 = Maximum - 0 = Minimum):\n");
        for (int i = 0; i < toxicFoundCount; i++) {
            int sev = calculate_hash(toxicFound[i]);
            fprintf(report, "  %-10s = %d\n", toxicFound[i], sev);
        }
        
        // print top toxic words by frequency
        if (toxic_num > 0){
            fprintf(report, "\nTop %d Toxic Words by frequency:\n", toxic_num);
            for (int i = 0; i < toxic_num; i++){
                fprintf(report, "  %-10s : %d\n", toxicFound[i], toxicFreq[i]);

            }
        }

        // print top frequent words
        if (word_num > 0){
            fprintf(report, "\nTop %d Words by frequency:\n", word_num);
            for (int i = 0; i < word_num; i++){
                fprintf(report, "  %-10s : %d\n", word_arr[i], word_freq[i]);

            }
        }

        fprintf(report, "\n----------------------------------------\n");
        fprintf(report, "Report saved successfully.\n\n");

        // stage 5 struct assignment, makes toxicWord accesible outside of function
        compare.toxicWord = toxicWord;
        compare.toxicPercent = toxicPercent;

        // stage 5 ascii barchart
        fprintf(report,"%-30s |","Toxic Words Frequency");//ensure 30 left spacing for string to be printed out
        for(int i=0;i<compare.toxicWord;i++){
            fprintf(report,"#");//prints the total number of # for ascii chart based on toxicWord
        }
        fprintf(report,"\n");
        fprintf(report,"%-30s |","Toxic Words Precentage");//ensure 30 left spacing for string to be printed out
        for(int i=0;i<(int)compare.toxicPercent;i++){
            fprintf(report,"#");//prints the total number of # for ascii char based on toxicPercent
        }
        fprintf(report,"\n");
        fclose(report);

    printf("\n\nAnalysis has been saved to analysis_report.txt\n");
    
}

// check if a word already exists in the file
int does_word_exist(char *filename, char *word) {

    char buffer[100];
    char cleaned[100];

    strcpy(cleaned, word);
    to_lower_case(cleaned);     // converts the word to lower case to avoid case sensitivity issues

    FILE *ptr = fopen(filename, "r");
    if (ptr == NULL)
        return -1;

    while (fgets(buffer, 100, ptr)) {
        buffer[strcspn(buffer, "\n")] = '\0';// removes any trailing new-line characters
        to_lower_case(buffer);   //  // converts the word to lower case to avoid case sensitivity issues

        if (strcmp(buffer, cleaned) == 0) {     //return 1 if word exists
            fclose(ptr);
            return 1;
        }
    }

    fclose(ptr);
    return 0;                               // return 0 otherwise
}


// ask user Y/N 
int yes_or_no(char *question) {

    char ans[10];
    printf("%s", question);
    scanf("%9s", ans);
    to_lower_case(ans);         // avoids case sensiitivity issues

    // makes sure user input is y or n only
    while (!(strcmp(ans,"y") == 0 || strcmp(ans,"n") == 0)) {
        printf("Please enter Y/N only: ");
        scanf("%9s", ans);
        to_lower_case(ans);
    }

    return (strcmp(ans,"y")==0);        // returns 1 if answer is y
}


// Add words to toxicwords.txt
int add_toxic_words() {

    printf("\n====================================\n");
    printf("        TOXIC WORD DICTIONARY\n");
    printf("====================================\n\n");

    // confirmation for if the user wants to update his dictionary
    if (!yes_or_no("Would you like to update the dictionary (Y/N): "))
        return 0;

    char filename[] = "toxicwords.txt";
    char word[100];

    printf("\nType new toxic words.\n");
    printf("Enter '@0' to stop.\n\n");

    // loop indifinately to allow the user to add as many words as they want
    while (1) {

        printf("Add word: ");
        scanf("%99s", word);
        to_lower_case(word);

        // checks the exit condtion
        if (strcmp(word, "@0") == 0) {
            printf("\nDictionary update finished.\n");
            return 0;
        }
        // checks if the word exists to avoid duplicates
        int exists = does_word_exist(filename, word);

        if (exists == 1)
            printf("'%s' is already in the dictionary.\n\n", word);

        else if (exists == -1)
            printf("ERROR: Could not open toxicwords.txt\n");

        else {
            FILE *ptr = fopen(filename, "a");   // opens file in append mode to add the word to the end of the file
            fprintf(ptr, "\n%s", word);     // writes word to a new line
            fclose(ptr);

            printf("'%s' has been added successfully.\n\n", word);
        }
    }

    return 0;
}

// validates the user input file name
int check_file_name( char file_name[256]){

     int invalid = 0;
    do{
        invalid = 0;
    
        char *dot = strrchr(file_name,'.'); // finds the last occurence of '.' in the user input

        // checks if '.' exists in the file name
        if (dot == NULL){
            strcat(file_name,".txt");       // if it doesnt, adds the extension to the end
            printf("Added '.txt' extension to the file name. New file name is %s\n", file_name);
   
        // checks if user put file name for example  "file."
        } else if (*(dot + 1) == '\0'){
            printf("File name cannot end with '.'\n");
            invalid = 1;
        
        // checks if file type is the correct one
        } else if(strcmp(dot, ".txt") != 0){
            printf("File type has to be .txt\n");
            invalid = 1;
        }

        // asks user to input a valid file name
        if (invalid == 1){
            printf("File name invalid.\nEnter a new file name: ");
            scanf("%255s", file_name);
        }

    }while (invalid == 1);          // loop will run as long as the file name is invalid

    return 0;
}

// function to rename an exisiting analysis file
int rename_analysis_file(){
    char current_file[256], new_file[256];

    printf("Enter the full name of the analysis file: ");
    scanf("%255s", current_file);
    check_file_name(current_file);      // ensures  the input has .txt extension

    // checks if the file exists
    FILE *current_fptr = fopen(current_file,"r");
    // if it doesnt it indefinately asks the user a file name that exists
    while (current_fptr == NULL){
        printf("File does not exist. Enter the correct file name or '0' to exit function: ");
        scanf("%255s", current_file);
        // allows the user to exit 
        if (strcmp(current_file,"0") == 0){
            return 1;
        }
        check_file_name(current_file);
        current_fptr = fopen(current_file, "r");   
    }
    fclose(current_fptr);       //closes the file to avoid errors
    
    printf("Enter the new name for the analysis file: ");
    scanf("%255s", new_file);
    check_file_name(new_file);      // ensures  the input has .txt extension

    // checks if the file exists
    FILE *new_fptr = fopen(new_file,"r");
    // if it already exists it indefinately asks the user to enter a file name that doesnt exist
    while(new_fptr != NULL){
        fclose(new_fptr);
        printf("The file name already exists. Enter a new file name: ");
        scanf("%255s", new_file);
        check_file_name(new_file);

        new_fptr = fopen(new_file, "r");
    }
    // renames the file. returns 0 on success, other number otherwise
    if (rename(current_file, new_file) != 0){
        // prrints error number and message if any any error occurs
        fprintf(stderr, "Errno: %d\n", errno);
        perror("Error message");
    } else {
        printf("\nName change successful.\n%s -> %s", current_file, new_file);
    }
    
    return 0;
}