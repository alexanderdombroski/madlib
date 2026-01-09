//
//  main.c
//  madlib
//
//  Created by Alex Dombroski on 2/17/24.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define fileName "madlib.txt"
#define maxLineLength 120
#define maxPrompts 30
#define maxLines 15

void displayInstructions(void) { // Display instructions
    printf("Welcome to the madlib program!\n");
    printf("There is an example madlib in the file %s. This can be replaced by your own!\n", fileName);
    printf("You can have up to %d prompts in your madlib, each enclosed with brackets. ie [noun]\n", maxPrompts);
    printf("Each line can have up to %d characters, and up to %d lines\n", maxLineLength - 2, maxLines);
}

void waitForUser(void) { // Provide the user an opportunity to read the information in the terminal and wait for their input to continue program execution.
    printf("Press Enter to continue...");
    while (getchar() != '\n') {}
}

void printMadlib(char phrases[][maxLineLength], int arrayLength) {
    for (int i=0; i < arrayLength; i++) {
        printf("%s", phrases[i]);
    }
}

void strip(char *str) {
    char *start = str;
    char *end = str + strlen(str) - 1;
    while (*start == ' ' || *start == '\n') {
        start++;
    }
    while (*end == ' ' || *end == '\n') {
        end--;
    }
    memmove(str, start, end - start + 1);
    str[end - start + 1] = '\0';
}

int main(int argc, const char * argv[]) {
    
    displayInstructions();
    waitForUser();
    
    // Open the file and check it's existance
    FILE *filePointer;
    filePointer = fopen(fileName, "r");
    if (filePointer == NULL) {
        // If file isn't in the same folder as the executable, get try seeing if it is next to the main.c file
        char* sourceDirectory = strdup(__FILE__);
        char* lastSlash = strrchr(sourceDirectory, '/');
        if (lastSlash != NULL) {
            *lastSlash = '\0';
        }
        char filePath[256];
        snprintf(filePath, sizeof(filePath), "%s/%s", sourceDirectory, fileName);
        
        filePointer = fopen(filePath, "r");
        if (filePointer == NULL) {
            printf("File is missing\n");
            return 1;
        }
    }
    
    // Go through the file and interpret it line by line
    char buffer[maxLineLength];
    int stringArrayMaxIndex = maxLines + maxPrompts * 2;
    char strings[stringArrayMaxIndex][maxLineLength];
    int numStrings = 0;
    int lineLength = 0;
    while (fgets(buffer, maxLineLength, filePointer) != NULL) { // Loop through each line of the file
        if (buffer[0] != '\n') {
            strip(buffer);
        } else {
            strcpy(strings[numStrings++], "\n\0");
            continue;
        }
        char phrase[maxLineLength];
        int phraseIndex = 0;
        int insideBrackets = 0;
        for (int i = 0; buffer[i] != '\0'; i++) { // Loop through the characters of each line
            if (buffer[i] == '[') {
                if (i != 0) {
                    phrase[phraseIndex+1] = '\0'; // end the phrase
                    strcpy(strings[numStrings++], phrase); // Save the phrase to phrases
                    phraseIndex = 0;
                    memset(phrase, '\0', sizeof(phrase)); // Set phrase to an empty string
                }
                insideBrackets = 1;
            } else {
                if (insideBrackets) { // build the placeholder word letter by letter and prompt the user for the part of speech
                    if (buffer[i] == ']') {
                        char wordChoice[15];
                        printf("Please enter a %s: ", phrase);
                        scanf("%s", wordChoice);
                        insideBrackets = 0;
                        strcpy(strings[numStrings++], wordChoice);
                        phraseIndex = 0;
                        memset(phrase, '\0', sizeof(phrase));
                    } else {
                        phrase[phraseIndex] = buffer[i];
                        phraseIndex++;
                    }
                } else {
                    phrase[phraseIndex] = buffer[i];
                    phraseIndex++;
                }
            }
            lineLength = i;
        } // for loop ends
        if (buffer[lineLength] != ']') {
            strcpy(strings[numStrings++], strcat(phrase, "\n\0"));
            memset(phrase, '\0', sizeof(phrase));
        } else {
            strcpy(strings[numStrings++], "\n\0");
        }
    } // while loop end
    
    fclose(filePointer);
    
    printMadlib(strings, numStrings);
    
    return 0;
}
