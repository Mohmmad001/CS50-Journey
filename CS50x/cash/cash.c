#include <cs50.h>
#include <stdio.h>

int main(void)
{

    int change, quartar = 0, dimes = 0, nickels = 0, penney = 0, sum;

    do
    {
        // the user must enter a valid value of the change (greater then zero)
        change = get_int("Change owed: ");
    }
    while (change < 0);

    while (change >= 25)
    {
        // Calculate how many quarters you should give customer
        quartar++;

        // Subtract the value of those quarters from cents
        change = change - 25;
    }

    while (change >= 10)
    {
        // Calculate how many dimes you should give customer
        dimes++;

        // Subtract the value of those dimes from remaining cents
        change = change - 10;
    }

    while (change >= 5)
    {
        // Calculate how many nickels you should give customer
        nickels++;

        // Subtract the value of those nickels from remaining cents
        change = change - 5;
    }

    while (change >= 1)
    {
        // Calculate how many pennies you should give customer
        penney++;

        // Subtract the value of those pennies from remaining cents
        change = change - 1;
    }

    // Sum the number of quarters, dimes, nickels, and pennies used
    sum = quartar + dimes + nickels + penney;

    // Print that sum
    printf("%i \n", sum);
}
