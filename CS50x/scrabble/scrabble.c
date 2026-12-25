#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int compute_score(string word);

int main(void)

{

    string PlayerOne = get_string("Player 1: ");
    string PlayerTwo = get_string("Player 2: ");

    int scoreOne = compute_score(PlayerOne);
    int scoreTwo = compute_score(PlayerTwo);

    if (scoreOne > scoreTwo)
    {
        printf("Player 1 wins!\n");
    }

    else if (scoreTwo > scoreOne)
    {
        printf("Player 2 wins!\n");
    }

    else
    {
        printf("Tie!\n");
    }
}

int compute_score(string word)
{

    // int point[27] = {}
    char letters[27] = {'A', 'E', 'I', 'L', 'M', 'N', 'O', 'R', 'S', 'T', 'U', 'D', 'G',
                        'B', // order the numbers based on what number they represest
                        'C', 'M', 'P', 'F', 'H', 'V', 'W', 'Y', 'K', 'J', 'X', 'Q', 'Z'};
    int sum = 0;

    for (int i = 0, n = strlen(word); i < n; i++)
    {

        char word1 =
            toupper(word[i]); // to ensure every letter will be capital so we can score points ,
                              // store the first cpital letter in variable called word1

        for (int j = 0; j < 26; j++) // comparing single letter in the word to the letters array ,
                                     // using contdions to make it easier
        {

            if (word1 == letters[j]) // check
            {
                if (j <= 10) // if the letter is one of the first 10 letters in the letters array
                             // then then add to sum 1
                {
                    sum += 1;
                }

                else if (j <= 12 &&
                         j > 10) // if the letter is grater than 10th index and lower than or equal
                                 // to  12 then we in the  array letters then then add to sum 2
                {
                    sum += 2;
                }

                else if (j <= 16 &&
                         j > 12) // if the letter is grater than 12th index and lower than or equal
                                 // to  16 then we in the  array letters then then add to sum 3
                {
                    sum += 3;
                }

                else if (j <= 20 &&
                         j > 16) // if the letter is grater than 16th index and lower than or equal
                                 // to  20 then we in the  array letters then then add to sum 2
                {
                    sum += 4;
                }

                else if (j == 22) // if the letter is  equal to  22 then it must be the 'k' letter
                                  // so add to sum 5
                {
                    sum += 5;
                }

                else if (j > 22 &&
                         j <= 24) // if the letter is grater than 22th index and lower than or equal
                                  // to  24 then we in the  array letters then then add to sum 8
                {
                    sum += 8;
                }

                else if (j > 24) // of it greater than 24 then it must be 'Q' or 'Z'
                {
                    sum += 10;
                }
            }
        }
    } // any thing is not a letter will not be considered

    return sum;
}
