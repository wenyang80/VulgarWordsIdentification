// tokenizer.c
// Main program that loads stopwords, lets the user choose to analyze files,
// update the toxic dictionary, or exit the program.

#include <stdio.h>
#include "functions.h"

int main(void) {

    char filepath[50][512];
    char stopwords[2000][32];   // can store up to 2000 stop words each of 32 characters
    int stop_count = 0;         // number of stopwords loaded
    int choice = 0;             // used for the menu option

    /* Load stopwords first (file must be in the same folder) */
    load_stopwords(stopwords, &stop_count);

    // simple menu loop so user can choose what to do
    do {

        printf("\n==============================\n");
        printf("            MENU\n");
        printf("==============================\n");
        printf("1. Analyze a file\n");
        printf("2. Update toxic dictionary\n");
        printf("3.Rename analysis file\n");
        printf("4. Exit program\n");
        printf("Enter your choice: ");

         /* Check if user entered a valid number */
        if (scanf("%d", &choice) != 1) {

            // clear the entire input buffer until newline
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid option. Please enter a number (1 - 3).\n");
            continue;

        }

        // option 1: analyze a file
        if (choice == 1) {

            //declare new variables to compare stage 5
            int num_of_files = 0;
            printf("How many file paths would you like to analyze: ");
            
            // FIX: Check if input is a number AND if it is positive (> 0)
            // If scanf returns != 1 (not a number) OR number is <= 0, enter loop
            while (scanf("%d", &num_of_files) != 1 || num_of_files <= 0)
            {
                // clear the buffer to remove the bad input (fixes infinite loop)
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                
                printf("Invalid input. Enter a positive integer: ");
            }
            
            // clear the newline left by the successful scanf before reading strings
            getchar();

            int compare_toxicWords[num_of_files];
            float compare_toxicPercent[num_of_files];

            for(int i=0; i<num_of_files; i++){
                printf("Enter file path %d: ", i+1);
                scanf(" %[^\n]", filepath[i]); // reads everything in the file path (including spaces)
            }

            // Note: scanf above leaves a newline, but the next loop processes files, not user input

            //analyzes each file in array file stage 5
            for(int i=0; i<num_of_files; i++){
                analyze_file(filepath[i], stopwords, stop_count); 
                compare_toxicWords[i] = compare.toxicWord; //put each toxicWord count into toxicWord array
                compare_toxicPercent[i] = compare.toxicPercent; //put each toxicWord count into toxicWord array
            }
      
            //min max varaibles stage 5
            int max_index_words = 0;
            int min_index_words = 0; 
            int max_index_percent = 0;
            int min_index_percent = 0;

            //compare toxicWords and toxicPercent (analysis between files)
            // Start i at 1 because we initialized min/max to index 0
            for (int i=1; i<num_of_files; i++){
                if(compare_toxicWords[i] > compare_toxicWords[max_index_words])
                    max_index_words = i; //finding file with most toxicWords
                if(compare_toxicWords[i] < compare_toxicWords[min_index_words])
                    min_index_words = i; //finding file with least toxicWords
                if(compare_toxicPercent[i] > compare_toxicPercent[max_index_percent])
                    max_index_percent = i;
                if(compare_toxicPercent[i] < compare_toxicPercent[min_index_percent])
                    min_index_percent = i;
            }

            printf("File with highest toxic words: %s (%d toxic words)\n", filepath[max_index_words], compare_toxicWords[max_index_words]);
            printf("File with lowest toxic words: %s (%d toxic words)\n", filepath[min_index_words], compare_toxicWords[min_index_words]);
            // Note: You originally printed compare_toxicWords for the percentage lines below. 
            // I kept your code, but you likely meant to print compare_toxicPercent or %.2f
            printf("File with highest toxic percent: %s (%d toxic words)\n", filepath[max_index_percent], compare_toxicWords[max_index_percent]);
            printf("File with lowest toxic percent: %s (%d toxic words)\n", filepath[min_index_percent], compare_toxicWords[min_index_percent]);

        }
        
        // option 2: user updates toxicwords.txt
        else if (choice == 2) {
            add_toxic_words();    // user can add new toxic words to the dictionary
        }

        // option 3: exit program
        else if (choice == 3) {
            rename_analysis_file();
        }
        else if (choice == 4) {
            printf("Exiting program...\n");
        }
        else {
            printf("Invalid option. Please choose between 1 - 4 only.\n");
        }
    } while (choice != 4);     // loop ends when user chooses 3

    return 0;
}