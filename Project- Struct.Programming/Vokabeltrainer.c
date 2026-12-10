#include <stdio.h>

// Wandelt einen englischen Grossbuchstaben in einen Kleinbuchstaben um.
// Kleinbuchstaben und andere Zeichen bleiben unveraendert.
char lowerCase(char letter)
{
    if (letter >= 'A' && letter <= 'Z')
    {
        letter = letter + ('a' - 'A');
    }

    return letter;
}

// Vergleicht zwei Texte ohne Beachtung der Gross- und Kleinschreibung.
// Gibt 1 zurueck, wenn beide Texte gleich sind, sonst 0.
int sameAnswers(const char input[], const char solution[])
{
    int i = 0;

    // Vergleicht beide Texte Zeichen fuer Zeichen
    while (input[i] != '\0')
    {
        if (lowerCase(input[i]) != lowerCase(solution[i]))
        {
            return 0; // Ein Zeichen ist verschieden
        }
        i++;
    }

    // Die Loesung muss ebenfalls an dieser Stelle zu Ende sein
    if (solution[i] == '\0')
    {
        return 1;
    }

    return 0; // Die Loesung ist laenger als die Eingabe
}

// Fragt alle Vokabeln ab und zaehlt die richtigen Antworten.
void vocabularyCheck(const char german[][40], const char english[][40], int amount)
{
    char input[40];
    int correct = 0;

    // Geht jede gespeicherte Vokabel der Reihe nach durch
    for (int i = 0; i < amount; i++)
    {
        printf("Translate: %s\n", german[i]);
        printf("Your answer: ");

        // Liest hoechstens 39 Zeichen ein, damit Platz fuer '\0' bleibt
        scanf("%39s", input);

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

// Gibt alle deutschen und englischen Vokabelpaare aus.
// Beide Woerter eines Paares haben denselben Array-Index.
void showVocabulary(const char german[][40], const char english[][40], int amount)
{
    for (int i = 0; i < amount; i++)
    {
        printf("%s - %s\n", german[i], english[i]);
    }
}

// Fuegt ein Vokabelpaar an der naechsten freien Array-Stelle hinzu.
// amount ist ein Pointer, damit die Funktion die Anzahl in main veraendern kann.
void addVocabulary(char german[][40], char english[][40], int *amount, int capacity)
{
    // *amount ist die aktuelle Anzahl der Vokabeln.
    // Wenn sie die Kapazitaet erreicht hat, ist kein Platz mehr frei.
    if (*amount >= capacity)
    {
        printf("No more vocabulary can be added.\n");
        return;
    }

    // Das neue deutsche Wort kommt an die erste freie Position.
    printf("Enter the German word: ");
    if (scanf("%39s", german[*amount]) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    // Das englische Wort kommt an dieselbe Position wie das deutsche Wort.
    printf("Enter the English word: ");
    if (scanf("%39s", english[*amount]) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    // Erhoeht die Anzahl ueber den Pointer direkt in main.
    // Danach kennt das Programm auch die neu gespeicherte Vokabel.
    (*amount)++;

    printf("Vocabulary added.\n");
}

int main()
{
    // Deutsche und englische Woerter eines Paares stehen am gleichen Index.
    char german[50][40] = {"Haus", "Apfel", "Hund"};
    char english[50][40] = {"House", "Apple", "Dog"};

    int fixed_amount = 3; // Aktuelle Anzahl der gespeicherten Vokabeln
    int choice = 1;

    // Zeigt das Menü wiederholt an, bis der Benutzer 0 eingibt.
    while (choice != 0)
    {
        printf("\n====VOCABULARYTRAINER====\n");
        printf("1. Show vocabulary\n");
        printf("2. Start vocabulary test\n");
        printf("3. Add vocabulary\n");
        printf("0. Quit\n");
        printf("Your choice: ");

        // scanf gibt 1 zurueck, wenn eine Zahl erfolgreich eingelesen wurde.
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid Input. Quit Program\n");
            break;
        }

        // Ruft je nach Menueauswahl die passende Funktion auf.
        switch (choice)
        {
            case 1:
                showVocabulary(german, english, fixed_amount);
                break;

            case 2:
                vocabularyCheck(german, english, fixed_amount);
                break;

            case 3:
                // &fixed_amount uebergibt die Adresse,
                // damit addVocabulary die Anzahl veraendern kann.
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