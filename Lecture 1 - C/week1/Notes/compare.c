#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int a = get_int("What is a? ");
    int b = get_int("what is b? ");

    if (a < b)
    {
        printf("a is less than b\n");
    }

    else if (a > b)
    {
        printf("a is greater than b\n");
    }

    else
    {
        printf("a is equal to b\n");
    }
}
