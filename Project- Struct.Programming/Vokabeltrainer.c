#include <stdio.h>

// Wandelt einen Grossbuchstaben in einen Kleinbuchstaben um
char lowerCase(char letter)
{
    if (letter >= 'A' && letter <= 'Z')
    {
        letter = letter + ('a' - 'A');
    }

    return letter;
}

// Vergleicht zwei Texte ohne Beachtung der Gross- und Kleinschreibung
int sameAnswers(const char input[], const char solution[])
{
    int i = 0;

    while (input[i] != '\0')
    {
        if (lowerCase(input[i]) != lowerCase(solution[i]))
        {
            return 0;
        }
        i++;
    }

    // Pruefen, ob beide Texte gleich lang sind
    if (solution[i] == '\0')
    {
        return 1;
    }

    return 0;
}

// Fragt die Vokabeln ab und zaehlt richtige Antworten
void vocabularyCheck(const char german[][40], const char english[][40], int amount)
{
    char input[40];
    int correct = 0;

    for (int i = 0; i < amount; i++)
    {
        printf("Translate: %s\n", german[i]);
        printf("Your answer: ");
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

// Zeigt alle Vokabelpaare an
void showVocabulary(const char german[][40], const char english[][40], int amount)
{
    for (int i = 0; i < amount; i++)
    {
        printf("%s - %s\n", german[i], english[i]);
    }
}

void addVocabulary(char german[][40], char english[][40], int *amount, int capacity)
{
    char input[40];

    for(int i = 0; i < amount; i++)
    {
        if(input < amount)
        {
            printf("Enter your new vocabulary: \n");
            scanf("%s", input);
        }
    }

}

int main()
{
    // Tests fuer den Textvergleich
    printf("%d\n", sameAnswers("Haus", "Haus"));
    printf("%d\n", sameAnswers("Haus", "Maus"));
    printf("%d\n", sameAnswers("Haus", "Hausboot"));

    char german[50][40] = {"Haus", "Apfel", "Hund"};
    char english[50][40] = {"House", "Apple", "Dog"};

    int fixed_amount = 3;
    int choice = 1;

    // Menü anzeigen, bis 0 eingegeben wird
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
                showVocabulary(german, english, fixed_amount);
                break;

            case 2:
                vocabularyCheck(german, english, fixed_amount);
                break;

            case 3:
                printf("Add vocabulary\n");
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