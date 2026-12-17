#include <stdio.h>        // fuer printf und scanf
#include "vocabulary.h"   // eigene Header-Datei (struct, Konstanten, Deklarationen)
#include "strings.h"      // fuer checkStrings

// Prueft, ob der Text NUR aus Buchstaben besteht (a-z, A-Z).
// Umlaute werden als Bytes mit Wert ueber 127 gespeichert (UTF-8)
// und deshalb ebenfalls erlaubt.
// Gibt 1 zurueck, wenn alles in Ordnung ist, sonst 0.
// "static": die Funktion wird nur in dieser Datei benutzt.
static int onlyLetters(const char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        int isLower = text[i] >= 'a' && text[i] <= 'z';
        int isUpper = text[i] >= 'A' && text[i] <= 'Z';
        int isUmlaut = (unsigned char)text[i] > 127;

        if (!isLower && !isUpper && !isUmlaut)
        {
            return 0; // ungueltiges Zeichen gefunden
        }
    }
    return 1; // nur Buchstaben
}

// Liest ein Wort nur mit Buchstaben ein. Fragt so lange nach, bis die Eingabe passt.
// Gibt 1 zurueck bei Erfolg, 0 wenn das Einlesen gar nicht moeglich war.
static int readWord(const char prompt[], char word[])
{
    for (;;) // Endlosschleife, wird mit return verlassen
    {
        printf("%s", prompt);
        if (scanf("%39s", word) != 1)
        {
            return 0; // Einlesen fehlgeschlagen
        }

        if (onlyLetters(word))
        {
            return 1; // gueltiges Wort
        }

        printf("Only letters allowed, try again.\n");
    }
}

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

        // Antwort einlesen (nur Buchstaben erlaubt)
        if (!readWord("Your answer: ", input))
        {
            printf("Invalid input.\n");
            return;
        }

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
    if (!readWord("Enter the German word: ", list[*amount].german))
    {
        printf("Invalid input.\n");
        return;
    }

    if (!readWord("Enter the English word: ", list[*amount].english))
    {
        printf("Invalid input.\n");
        return;
    }

    (*amount)++; // Klammern noetig: erhoeht den Wert, nicht den Pointer
    printf("Vocabulary added.\n");
}