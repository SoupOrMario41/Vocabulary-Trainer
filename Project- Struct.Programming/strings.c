#include "strings.h"

char lowerCase(char letter)
{
    if (letter >= 'A' && letter <= 'Z')
    {
        letter += ('a' - 'A');
    }

    return letter;
}

int checkStrings(const char input[], const char solution[])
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

    if (solution[i] == '\0')
    {
        return 1;
    }

    return 0;
}