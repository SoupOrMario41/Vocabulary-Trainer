#include <stdio.h>        // fuer printf und scanf
#include "vocabulary.h"   // struct Vocabulary und die Vokabel-Funktionen

int main()
{
    // Liste mit Platz fuer MAX_VOCAB Paare, die ersten drei sind schon gefuellt
    Vocabulary list[MAX_VOCAB] = {
        {"Haus", "House"},
        {"Apfel", "Apple"},
        {"Hund", "Dog"}
    };

    int amount = 3; // Anzahl der aktuell gespeicherten Vokabeln
    int choice = 1; // Menuewahl (1, damit die Schleife startet)

    // Menue wiederholen, bis 0 eingegeben wird
    while (choice != 0)
    {
        printf("\n====VOCABULARYTRAINER====\n");
        printf("1. Show vocabulary\n");
        printf("2. Start vocabulary test\n");
        printf("3. Add vocabulary\n");
        printf("0. Quit\n");
        printf("Your choice: ");

        // Keine Zahl eingegeben -> Programm beenden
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
                // &amount: Adresse uebergeben, damit die Anzahl geaendert werden kann
                addVocabulary(list, &amount, MAX_VOCAB);
                break;

            case 0:
                printf("Goodbye\n");
                break;

            default:
                // Zahl ist keine gueltige Menueoption
                printf("This menu does not exist.\n");
                break;
        }
    }

    return 0; // Programm erfolgreich beendet
}