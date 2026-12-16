#include "strings.h"   // eigene Header-Datei einbinden (Pruefung Deklaration <-> Definition)

// Wandelt einen Grossbuchstaben in einen Kleinbuchstaben um.
// Zeichen sind Zahlen (ASCII): 'a' - 'A' = 32
char lowerCase(char letter)
{
    // Nur Grossbuchstaben (A-Z) werden veraendert
    if (letter >= 'A' && letter <= 'Z')
    {
        letter += ('a' - 'A'); // 32 addieren, z.B. 'C' -> 'c'
    }

    return letter;
}

// Vergleicht zwei Texte ohne Beachtung der Gross-/Kleinschreibung.
// Ein Text endet in C immer mit '\0'.
int checkStrings(const char input[], const char solution[])
{
    int i = 0; // Position im Text

    // Zeichen fuer Zeichen vergleichen, bis die Eingabe zu Ende ist
    while (input[i] != '\0')
    {
        // Beide Zeichen in Kleinbuchstaben umwandeln und vergleichen
        if (lowerCase(input[i]) != lowerCase(solution[i]))
        {
            return 0; // Unterschied gefunden -> nicht gleich
        }
        i++; // naechstes Zeichen
    }

    // Eingabe ist zu Ende: Loesung muss hier auch enden (sonst ist sie laenger)
    if (solution[i] == '\0')
    {
        return 1; // beide Texte gleich lang und gleich
    }

    return 0; // Loesung ist laenger als die Eingabe
}