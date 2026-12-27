#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // char c1 = 'H';
    // char c2 = 'I';
    // char c3 = '!';

    // printf("%i %i %i\n", c1 , c2 , c3);

    // OR

    // string s = "HI!";
    // printf("%s\n", s);
    // OR
    // printf("%c%c%c\n", s[0] , s[1] , s[2]);
    //  printf("%i %i %i %i\n", s[0] , s[1] , s[2] , s[3]); // --> the s[3] will gives 0(NUL) indicating where the sting ends

     string words[2];
     words [0] = "HI!";
     words [1] = "BYE!";

     printf("%c%c%c\n", words[0][0], words[0][1], words[0][2]);
     printf("%c%c%c%c\n", words[1][0], words[1][1], words[1][2], words[1][3]);
}
