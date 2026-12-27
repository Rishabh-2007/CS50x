#include <cs50.h>
#include <string.h>
#include <stdio.h>

int main(void)
{
    string names[] = {"Rishabh", "Aniruddh", "Mayank"};
    string numbers[] = {"+91-8840368766", "+91-98707654321", "+91-9022522544"};

    string name = get_string("Name: ");

    for (int i = 0; i < 3; i++)
    {
        if (strcmp(names[i], name) == 0)
        {
            printf("%s.\n", numbers[i]);
            return 0;
        }
    }
    printf("Not Found.\n");
    return 1;
}
