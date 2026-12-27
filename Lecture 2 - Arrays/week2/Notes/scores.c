//  Averages 3 numbers using an array, a constant and a helper function

#include <cs50.h>
#include <stdio.h>

// Constant
const int N = 3;

// Prototype
float average(int length, int array[]);

int main(void)
{
    // Get scores
    int scores[N];
    for (int i = 0; i < N; i++)
    {
        scores[i] = get_int("Score: ");
    }


    // Printing Average
    // printf("Average: %f\n", (score1 + score2 + score3) / 3.0); // --> since writing 3 will truncate it and will not show numbers after decimal
                                                               // --> for eg with 3 it will give 59 and with 3.0 or (float) 3 it will give 59.3333
    // Printing Average
    printf("Average: %f\n", average(N , scores));
}

float average(int length, int array[])
{
    // Calculate average
    int sum = 0;
    for (int i = 0; i < length; i++)
    {
        sum += array[i];
    }
    return sum / (float) length;
}
