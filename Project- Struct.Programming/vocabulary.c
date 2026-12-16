#include <stdio.h>
#include "vocabulary.h"
#include "strings.h"

void showVocabulary(const Vocabulary list[], int amount)
{
    for (int i = 0; i < amount; i++)
    {
        printf("%s - %s\n", list[i].german, list[i].english);
    }
}

void vocabularyCheck(const Vocabulary list[], int amount)
{
    char input[MAX_WORD];
    int correct = 0;

    for (int i = 0; i < amount; i++)
    {
        printf("Translate: %s\n", list[i].german);
        printf("Your answer: ");
        scanf("%39s", input);

        if (checkStrings(input, list[i].english))
        {
            printf("Correct!\n");
            correct++;
        }
        else
        {
            printf("Wrong!\n");
        }
    }

    printf("Correct Answers: %d\n", correct);
}

void addVocabulary(Vocabulary list[], int *amount, int capacity)
{
    if (*amount >= capacity)
    {
        printf("No more vocabulary can be added.\n");
        return;
    }

    printf("Enter the German word: ");
    if (scanf("%39s", list[*amount].german) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    printf("Enter the English word: ");
    if (scanf("%39s", list[*amount].english) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    (*amount)++;
    printf("Vocabulary added.\n");
}