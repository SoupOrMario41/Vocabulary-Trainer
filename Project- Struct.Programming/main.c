#include <stdio.h>
#include "vocabulary.h"

int main()
{
    Vocabulary list[MAX_VOCAB] = {
        {"Haus", "House"},
        {"Apfel", "Apple"},
        {"Hund", "Dog"}
    };

    int amount = 3;
    int choice = 1;

    while (choice != 0)
    {
        printf("\n====VOCABULARYTRAINER====\n");
        printf("1. Show vocabulary\n");
        printf("2. Start vocabulary test\n");
        printf("3. Add vocabulary\n");
        printf("0. Quit\n");
        printf("Your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid Input. Quit Program\n");
            break;
        }

        switch (choice)
        {
            case 1:
                showVocabulary(list, amount);
                break;

            case 2:
                vocabularyCheck(list, amount);
                break;

            case 3:
                addVocabulary(list, &amount, MAX_VOCAB);
                break;

            case 0:
                printf("Goodbye\n");
                break;

            default:
                printf("This menu does not exist.\n");
                break;
        }
    }

    return 0;
}