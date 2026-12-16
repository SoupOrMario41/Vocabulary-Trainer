#include <stdio.h>        // fuer printf und scanf
#include "vocabulary.h"   // eigene Header-Datei (struct, Konstanten, Deklarationen)
#include "strings.h"      // fuer checkStrings

// Zeigt alle gespeicherten Vokabelpaare an.
// "const": die Funktion darf die Liste nur lesen, nicht veraendern.
void showVocabulary(const Vocabulary list[], int amount)
{
    // Jedes Paar von Index 0 bis amount-1 ausgeben
    for (int i = 0; i < amount; i++)
    {
        printf("%s - %s\n", list[i].german, list[i].english);
    }
}

// Fragt alle Vokabeln ab und zaehlt die richtigen Antworten
void vocabularyCheck(const Vocabulary list[], int amount)
{
    char input[MAX_WORD]; // hier wird die Antwort des Benutzers gespeichert
    int correct = 0;      // Zaehler fuer richtige Antworten

    for (int i = 0; i < amount; i++)
    {
        printf("Translate: %s\n", list[i].german);
        printf("Your answer: ");
        scanf("%39s", input); // max. 39 Zeichen, 1 Platz fuer '\0'

        // Antwort mit der englischen Loesung vergleichen
        if (checkStrings(input, list[i].english))
        {
            printf("Correct!\n");
            correct++; // richtige Antwort mitzaehlen
        }
        else
        {
            printf("Wrong!\n");
        }
    }

    // Ergebnis am Ende ausgeben
    printf("Correct Answers: %d\n", correct);
}

// Fuegt ein Vokabelpaar hinzu und erhoeht die Anzahl.
// "amount" ist ein Pointer, damit die Funktion die Anzahl in main aendern kann.
void addVocabulary(Vocabulary list[], int *amount, int capacity)
{
    // Liste voll? Dann nicht ausserhalb des Speichers schreiben
    if (*amount >= capacity)
    {
        printf("No more vocabulary can be added.\n");
        return;
    }

    // Das neue Paar kommt an die naechste freie Stelle (Index = *amount)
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

    (*amount)++; // Klammern noetig: erhoeht den Wert, nicht den Pointer
    printf("Vocabulary added.\n");
}