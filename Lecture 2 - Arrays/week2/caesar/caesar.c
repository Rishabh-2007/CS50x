#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{
    // to check command line argument is 2 and argv[1] is a digit
    if (argc != 2)
    {
        printf("Usage: ./caesar Key\n");
        return 1;
    }

    for (int i = 0, n = strlen(argv[1]); i < n; i++)
    {
        if (!isdigit(argv[1][i]))
        {
            printf("Usage: ./caesar Key\n");
            return 1;
        }
    }

    int key = atoi(argv[1]); // to covert string as digit eg. "7" --> 7

    while (key > 26)
    {
        key -= 26;
    }

    // to take input from user
    string text = get_string("plaintext: ");

    // to give encrypted text
    printf("ciphertext: ");
    int temp = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isalpha(text[i]))
        {
            if (isupper(text[i]))
            {
                temp = text[i] + key;
                if (temp > 'Z')
                {
                    printf("%c", temp - 26);
                }
                else
                {
                    printf("%c", temp);
                }
            }
            else
            {
                temp = text[i] + key;
                if (temp > 'z')
                {
                    printf("%c", temp - 26);
                }
                else
                {
                    printf("%c", temp);
                }
            }
        }
        else
        {
            printf("%c", text[i]);
        }
    }
    printf("\n");
}
