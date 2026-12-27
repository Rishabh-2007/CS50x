#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{
    // to check command line argument is 2 and argv[1] is a string of 26 letter
    if (argc != 2)
    {
        printf("Usage: ./substitution Key\n");
        return 1;
    }

    // validate key

    if (strlen(argv[1]) != 26)
    {
        printf("Key must Contain 26 Character.\n");
        return 1;
    }
    for (int i = 0, n = strlen(argv[1]); i < n; i++)
    {
        if (isalpha(argv[1][i]) == 0)
        {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
        for (int j = i + 1; j < n; j++)
        {
            if (tolower(argv[1][i]) == tolower(argv[1][j]))
            {
                printf("Key must not contain repeated charcters.\n");
                return 1;
            }
        }
    }

    string key = argv[1];

    // to get input
    string text = get_string("plaintext: ");

    // to give encrypted text
    printf("ciphertext: ");
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isalpha(text[i]))
        {
            if (isupper(text[i]))
            {
                printf("%c", toupper(key[text[i] - 'A']));
            }
            else
            {
                printf("%c", tolower(key[text[i] - 'a']));
            }
        }
        else
        {
            printf("%c", text[i]);
        }
    }
    printf("\n");
}
