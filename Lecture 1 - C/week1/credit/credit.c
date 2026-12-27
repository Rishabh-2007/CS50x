#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Take input from user
    long n;
    do
    {
        n = get_long("Number: ");
    }
    while (n < 0);

    // Count the length of Credit Card number
    int length = 0;
    long card = n; // --> This is to preserve the original value of n
    do
    {
        length++;
        card = card / 10; // --> This will eliminate the last digit as .something is not considered
                          // in long it is consider in float or double
    }
    while (card > 0);

    if (length != 13 && length != 15 && length != 16)
    {
        printf("INVALID\n");
        return 0;
    }

    // To check IF luhn's Algorithm is valid

    int sum1 = 0, sum2 = 0, total = 0;
    long mod1, mod2, a1, a2;
    card = n; // --> reassigning the original value of n

    do
    {
        // for last digit and alternate digits and adding them up
        mod1 = card % 10; // --> this only leave last digits as remainder
        sum1 = sum1 + mod1;
        card = card / 10; // --> to eliminate last digit and make 2nd last digit as last digit

        // for 2nd last digits and alternate digits and multiplying(*) them by 2
        mod2 = card % 10;
        mod2 = mod2 * 2;
        a1 = mod2 / 10; // --> this will make 2 digit no as 1 digit no ex: 14/10 = 1.4 = 1
        a2 = mod2 % 10; // --> this will only leave reaminder ex: 14 % 10 = 4
        sum2 = sum2 + a1 + a2;

        // to eliminate 2nd last and this loop will repeat
        card = card / 10;
    }
    while (card > 0);

    total = sum1 + sum2;

    if (total % 10 != 0)
    {
        printf("INVALID\n");
        return 0;
    }
    else
    {
        // To get the first two digit of the card no
        long x = n;
        do
        {
            x = x / 10;
        }
        while (x >= 100);

        // To get the card type with accurate

        if ((length == 13 || length == 16) && (x / 10 == 4))
        {
            printf("VISA\n");
        }
        else if (length == 15 && (x == 34 || x == 37))
        {
            printf("AMEX\n");
        }
        else if (length == 16 && (x > 50 && x < 56))
        {
            printf("MASTERCARD\n");
        }
        else
        {
            printf("INVALID\n");
        }
        return 0;
    }
}
