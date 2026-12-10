#include <stdio.h>

/*
 * VOKABELTRAINER
 * german[i] und english[i] gehoeren zusammen (gleiche Position).
 */

// Wandelt einen Grossbuchstaben in einen Kleinbuchstaben um.
// Zeichen sind Zahlen (ASCII): 'a' - 'A' = 32
//halloqqss
char lowerCase(char letter)
{
    if (letter >= 'A' && letter <= 'Z')
    {
        letter = letter + ('a' - 'A'); // 32 addieren, z.B. 'C' -> 'c'
    }

    return letter;
}

// Gibt 1 zurueck, wenn beide Texte ohne Beachtung der Gross-/Kleinschreibung gleich sind.
// Ein Text endet in C immer mit '\0'.
int sameAnswers(const char input[], const char solution[])
{
    int i = 0;

    // Zeichen fuer Zeichen vergleichen
    while (input[i] != '\0')
    {
        if (lowerCase(input[i]) != lowerCase(solution[i]))
        {
            return 0; // Unterschied gefunden
        }
        i++;
    }

    // Eingabe ist zu Ende: Loesung muss auch hier enden (sonst ist sie laenger)
    if (solution[i] == '\0')
    {
        return 1;
    }

    return 0;
}

// Fragt alle Vokabeln ab und zaehlt die richtigen Antworten
void vocabularyCheck(const char german[][40], const char english[][40], int amount)
{
    char input[40];
    int correct = 0;

    for (int i = 0; i < amount; i++)
    {
        printf("Translate: %s\n", german[i]);
        printf("Your answer: ");
        scanf("%39s", input); // max. 39 Zeichen, 1 Platz fuer '\0'

        if (sameAnswers(input, english[i]))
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

// Zeigt alle gespeicherten Vokabelpaare an
void showVocabulary(const char german[][40], const char english[][40], int amount)
{
    for (int i = 0; i < amount; i++)
    {
        printf("%s - %s\n", german[i], english[i]);
    }
}

// Fuegt ein Vokabelpaar hinzu und erhoeht die Anzahl.
// "amount" ist ein Pointer, damit die Funktion fixed_amount in main aendern kann.
void addVocabulary(char german[][40], char english[][40], int *amount, int capacity)
{
    // Array voll? Dann nicht ausserhalb des Speichers schreiben
    if (*amount >= capacity)
    {
        printf("No more vocabulary can be added.\n");
        return;
    }

    // Das neue Paar kommt an die naechste freie Stelle (Index = *amount)
    printf("Enter the German word: ");
    if (scanf("%39s", german[*amount]) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    printf("Enter the English word: ");
    if (scanf("%39s", english[*amount]) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    (*amount)++; // Klammern noetig: erhoeht den Wert, nicht den Pointer
    printf("Vocabulary added.\n");
}

int main()
{
    // Gleiche Position = zusammengehoerendes Wortpaar
    char german[50][40] = {"Haus", "Apfel", "Hund"};
    char english[50][40] = {"House", "Apple", "Dog"};

    int fixed_amount = 3; // Anzahl der aktuell gespeicherten Vokabeln
    int choice = 1;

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
                showVocabulary(german, english, fixed_amount);
                break;

            case 2:
                vocabularyCheck(german, english, fixed_amount);
                break;

            case 3:
                // &fixed_amount: Adresse uebergeben, damit die Anzahl geaendert werden kann
                addVocabulary(german, english, &fixed_amount, 50);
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