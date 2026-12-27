#include <cs50.h>
#include <stdio.h>

// this indicates that this function is present somewhere in our code
void print_row(int space, int bricks);

int main(void)
{
    int n, space;
    do // --> do while loop is used for asking same thing untill a vaild number is typed
    {
        n = get_int("Height: ");
    }
    while (n < 1 || n > 8);

    for (int i = 0; i < n; i++)
    {
        print_row(n - 1 - i, i + 1); //  n - 1 - i this prints the number of spaces, i + 1 this obivously prints # bricks
    }
}

void print_row(int space, int bricks)
{
    for (int x = 0; x < space; x++)
    {
        printf(" ");
    }
    for (int x = 0; x < bricks; x++)
    {
        printf("#");
    }
    printf("\n"); // \n --> this means going to the next line
}
