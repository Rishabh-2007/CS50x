#include <cs50.h>
#include <stdio.h>

void print_row(int space, int brick1, int brick2);

int main(void)
{
    int n;
    do
    {
        n = get_int("Height: ");
    }
    while (n < 1 || n > 8);

    for (int i = 0; i < n; i++)
    {
        print_row(n - i - 1, i + 1, i + 1);
    }
}

void print_row(int space, int brick1, int brick2)
{
    for (int x = 0; x < space; x++)
    {
        printf(" ");
    }
    for (int x = 0; x < brick1; x++)
    {
        printf("#");
    }
    printf("  ");
    for (int x = 0; x < brick2; x++)
    {
        printf("#");
    }
    printf("\n");
}
