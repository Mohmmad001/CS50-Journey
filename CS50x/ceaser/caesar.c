#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{

    if (argc != 2)
    { // check of the argument from the user is two or not
        printf("Usage: ./caesar key\n");
        return 1; // if not the program stop
    }

    for (int i = 0, n = strlen(argv[1]); i < n; i++)
    { // check of the argumeant contain numbers or not
        if (argv[1][i] > '9' || argv[1][i] < '0')
        {
            printf("Usage: ./caesar key\n");
            return 1;
        }
    }

    int shiffting = atoi(argv[1]);

    string plaintext = get_string("plaintext: ");
    int index;

    char cypher[strlen(plaintext)];
    char letters[26] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
                        'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {

        if (isupper(plaintext[i]))
        {
            index = ((plaintext[i] - 65) + shiffting) %
                    26; // the formula to reach any letter from the index
            cypher[i] = letters[index];
        }

        else if (islower(plaintext[i]))
        {

            index = ((toupper(plaintext[i]) - 65) + shiffting) %
                    26; // make the character first capital to match the letters arry then  convert
                        // it to the correct number in capital character then convert it to small
            cypher[i] = tolower(letters[index]);
        }

        else
        {
            cypher[i] =
                plaintext[i]; // if the character not letter do nothing , jut store that character
        }
    }

    cypher[strlen(plaintext)] = '\0'; // the last character is  null terminator to ensure there will
                                      // not be any unexpected behavior

    printf("ciphertext: %s\n", cypher); // printf the ciphertext

    return 0;
}
