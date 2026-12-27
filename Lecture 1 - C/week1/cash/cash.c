#include <cs50.h>
#include <stdio.h>

int calculate_quarters(int cents);
int calculate_dimes(int cents);
int calculate_nickels(int cents);
int calculate_pennies(int cents);

int main(void)
{
    int cents;
    do
    {
        cents = get_int("Change owed: ");
    }
    while(cents < 0);
    int quarters = calculate_quarters(cents);
    cents = cents % 25;

    int dimes = calculate_dimes(cents);
    cents = cents %  10;

    int nickels = calculate_nickels(cents);
    cents = cents % 5;

    int pennies = calculate_pennies(cents);
    cents = cents %  1;

    int coins_remaining = quarters + dimes + nickels + pennies;

    printf("%i\n", coins_remaining);
}

int calculate_quarters(int cents)
{
     int quarters = cents / 25;
     return quarters;
}
int calculate_dimes(int cents)
{
     int dimes = cents / 10;
     return dimes;
}
int calculate_nickels(int cents)
{
     int nickels = cents / 5;
     return nickels;
}
int calculate_pennies(int cents)
{
     int pennies = cents / 1;
     return pennies;
}

