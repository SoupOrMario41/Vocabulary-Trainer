#ifndef STRINGS_H   // Include-Guard: Header nur einmal einbinden
#define STRINGS_H

// Wandelt einen Grossbuchstaben in einen Kleinbuchstaben um
char lowerCase(char letter);

// Gibt 1 zurueck, wenn beide Texte ohne Beachtung der Gross-/Kleinschreibung gleich sind, sonst 0
int checkStrings(const char input[], const char solution[]);

#endif