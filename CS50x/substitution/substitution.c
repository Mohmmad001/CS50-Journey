#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{

    if (argc != 2)
    { // check of the argument from the user is two or not
        printf("Usage: ./substitution key\n");
        return 1; // if not the program stop
    }

    if (strlen(argv[1]) != 26)
    {
        printf("The key must contain 26 character.\n"); // check of the if string contain 26
                                                        // character (all alphapet letters)
        return 1;
    }

    for (int i = 0, n = strlen(argv[1]); i < n; i++)
    { // check if every  letters(alphapet) is alphabet or not
        if (isalpha(argv[1][i]))
        {

            for (int j = 0; j < n; j++)
            {

                if (i != j)
                {

                    if (toupper(argv[1][i]) == toupper(argv[1][j])) // to ensure there are no same
                                                                    // character in capital or small
                    {
                        printf("Key must not conatian repeated character.\n"); // check there are no
                                                                               // repeated character
                        return 1;
                    }
                }
            }
        }

        else
        {
            printf("Key must contain only alphabetic characters\n");
            return 1;
        }
    }

    string plaintext = get_string("plaintext: ");

    char cypher[strlen(plaintext)];
    char letters[26] = {
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
        'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'}; // the english alpahpet we will
                                                                     // use to compare every
                                                                     // character in letters arayy
                                                                     // with plaintext

    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {

        if (isupper(plaintext[i]))
        {
            for (int j = 0; j < 26; j++)
            {
                if (plaintext[i] ==
                    letters[j]) // check where the character match in the letters array
                {

                    cypher[i] = toupper(
                        argv[1][j]); // the string cypher[i] will store inside it
                                     // toupper(argv[1][j]) where the same charater in the plaintext
                                     // has the opposite in argv[1][j] according to the index
                }
            }
        }

        else if (islower(plaintext[i])) // check where the character match in the letters array
        {
            plaintext[i] =
                toupper(plaintext[i]); // convert the plaintext to upper to compare it with letters
                                       // aray which contain only upper letters

            for (int j = 0; j < 26; j++)
            {
                if (plaintext[i] == letters[j])
                {
                    cypher[i] = tolower(
                        argv[1][j]); // // the string cypher[i] will store inside it
                                     // toupper(argv[1][j]) where the same charater in the plaintext
                                     // has the opposite in argv[1][j] according to the index
                }
            }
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
