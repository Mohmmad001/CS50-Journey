#include <cs50.h>
#include <stdio.h>

int main(void)
{

    long number, visa, master, amex, sum = 0, sum1 = 0, length = 0;

    do
    {

        number = get_long("number: ");
    }
    while (number < 0);

    while (number > 0)
    {

        if (number > 0) // the length to calculate the size of the number
        {
            length += 1;
        }

        sum = (number % 10) +
              sum; // calculate the first and the ther third and the fifth numbers and so on

        number = number / 10; // every time we divide the number by 10 to decreas the number

        if (length == 13)
        {
            amex = number; // the length of amex should be 15 and when the length is 13 we can know
                           // the last two number to check if it amex or not
        }

        if (length == 15)
        {
            visa = number; // if the length of the visa is 16 then we can know the last digit to
                           // check if it a valid visa or not when the lenght is 16
        }

        sum1 = (((number % 10) * 2) / 10) + (((number % 10) * 2) % 10) +
               sum1; // calculate the second the fourth number and so on (luhan's algorthim)

        if (number > 0)
        {
            length += 1;
        }

        number = number / 10;

        if (length == 12)
        {
            visa = number; // if the visa lenght is 13 then we can know the last digit in length 12
        }

        if (length == 14)
        {
            master = number; // the lenght of master card should be 16 so we can know the last digit
                             // when the length is 14
        }
    }

    // check if the all condition satisfy master card condtions
    if (length == 16 && ((sum + sum1) % 10) == 0 &&
        (master == 51 || master == 52 || master == 53 || master == 54 || master == 55))

    {
        printf("MASTERCARD\n");
    }

    // check if the all condition amex condtions
    else if (length == 15 && ((sum + sum1) % 10) == 0 && (amex == 34 || amex == 37))
    {
        printf("AMEX\n");
    }

    // check if the all condition satisfy visa condtions
    else if ((length == 13 || length == 16) && ((sum + sum1) % 10) == 0 && (visa == 4))
    {
        printf("VISA\n");
    }

    // if any of the cards satisfy the condtions then the number that the user enter is invalid card
    else
    {
        printf("INVALID\n");
    }
}
