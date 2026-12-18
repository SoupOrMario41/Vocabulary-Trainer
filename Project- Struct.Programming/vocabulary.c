#include <stdio.h>        // für printf und scanf
#include "vocabulary.h"   // eigene Header-Datei (struct, Konstanten, Deklarationen)
#include "strings.h"      // für checkStrings

// Prüft, ob der Text NUR aus Buchstaben besteht (a-z, A-Z).
// Umlaute werden als Bytes mit Wert über 127 gespeichert (UTF-8)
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
            return 0; // ungültiges Zeichen gefunden
        }
    }
    return 1; // nur Buchstaben
}

// Liest ein Wort nur mit Buchstaben ein. Fragt so lange nach, bis die Eingabe passt.
// Gibt 1 zurück bei Erfolg, 0 wenn das Einlesen gar nicht möglich war.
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
            return 1; // gültiges Wort
        }

        printf("Only letters allowed, try again.\n");
    }
}

// Fragt ein einzelnes Wort ab.
// Rückgabe: 1 = richtig, 0 = falsch, -1 = Eingabe nicht möglich (Fehler).
// "entry" ist ein Pointer auf ein Vokabelpaar, Zugriff auf die Felder mit "->".
static int askWord(const Vocabulary *entry)
{
    char input[MAX_WORD]; // hier wird die Antwort des Benutzers gespeichert

    printf("Translate: %s\n", entry->german);

    // Antwort einlesen (nur Buchstaben erlaubt)
    if (!readWord("Your answer: ", input))
    {
        return -1; // Einlesen nicht möglich
    }

    // Antwort mit der englischen Lösung vergleichen
    if (checkStrings(input, entry->english))
    {
        printf("Correct!\n");
        return 1;
    }

    printf("Wrong!\n");
    return 0;
}

// Zeigt alle gespeicherten Vokabelpaare an.
// "const": die Funktion darf die Liste nur lesen, nicht verändern.
void showVocabulary(const Vocabulary list[], int amount)
{
    // Jedes Paar von Index 0 bis amount-1 ausgeben
    for (int i = 0; i < amount; i++)
    {
        printf("%s - %s\n", list[i].german, list[i].english);
    }
}

// Fragt alle Vokabeln ab, zählt die richtigen Antworten und
// wiederholt danach die falsch beantworteten Wörter, bis alle richtig sind.
void vocabularyCheck(const Vocabulary list[], int amount)
{
    int wrong[MAX_VOCAB]; // Indizes der falsch beantworteten Wörter
    int wrongCount = 0;   // Anzahl der falsch beantworteten Wörter
    int correct = 0;      // Zähler für richtige Antworten (nur erste Runde)

    // Runde 1: alle Wörter abfragen
    for (int i = 0; i < amount; i++)
    {
        int result = askWord(&list[i]);

        if (result == -1)
        {
            printf("Invalid input.\n");
            return;
        }

        if (result == 1)
        {
            correct++; // richtige Antwort mitzählen
        }
        else
        {
            wrong[wrongCount] = i; // Index des falschen Wortes merken
            wrongCount++;
        }
    }

    // Ergebnis der ersten Runde ausgeben
    printf("Correct Answers: %d of %d\n", correct, amount);

    // Wiederholungsrunden: so lange, bis kein Wort mehr falsch ist
    while (wrongCount > 0)
    {
        printf("\nRepeat wrong words (%d left):\n", wrongCount);

        int stillCount = 0; // Anzahl der Wörter, die wieder falsch waren

        for (int k = 0; k < wrongCount; k++)
        {
            int result = askWord(&list[wrong[k]]);

            if (result == -1)
            {
                printf("Invalid input.\n");
                return;
            }

            if (result == 0)
            {
                // Wieder falsch: bleibt in der Liste.
                // Sicher in derselben Liste, weil stillCount <= k gilt.
                wrong[stillCount] = wrong[k];
                stillCount++;
            }
        }

        wrongCount = stillCount; // nächste Runde mit den verbleibenden Wörtern
    }

    if (amount > 0)
    {
        printf("All words answered correctly!\n");
    }
}

// Fügt ein Vokabelpaar hinzu und erhöht die Anzahl.
// "amount" ist ein Pointer, damit die Funktion die Anzahl in main ändern kann.
void addVocabulary(Vocabulary list[], int *amount, int capacity)
{
    // Liste voll? Dann nicht ausserhalb des Speichers schreiben
    if (*amount >= capacity)
    {
        printf("No more vocabulary can be added.\n");
        return;
    }

    // Das neue Paar kommt an die nächste freie Stelle (Index = *amount)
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

    (*amount)++; // Klammern nötig: erhöht den Wert, nicht den Pointer
    printf("Vocabulary added.\n");
}