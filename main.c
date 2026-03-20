#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

/* function prototypes */
int isLoShuMagicSquare(int square[SIZE][SIZE]);
void printSquare(int square[SIZE][SIZE]);
void fillRandomSquare(int square[SIZE][SIZE]);

int main(void)
{
    /* Part 1: test with known arrays */
    int validSquare[SIZE][SIZE] = {
        {4, 9, 2},
        {3, 5, 7},
        {8, 1, 6}
    };

    int invalidSquare[SIZE][SIZE] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    printf("Testing known valid square:\n");
    printSquare(validSquare);
    if (isLoShuMagicSquare(validSquare))
        printf("This IS a Lo Shu Magic Square.\n\n");
    else
        printf("This is NOT a Lo Shu Magic Square.\n\n");

    printf("Testing known invalid square:\n");
    printSquare(invalidSquare);
    if (isLoShuMagicSquare(invalidSquare))
        printf("This IS a Lo Shu Magic Square.\n\n");
    else
        printf("This is NOT a Lo Shu Magic Square.\n\n");

    /* Part 2: generate random squares until success */
    srand((unsigned int)time(NULL));

    int randomSquare[SIZE][SIZE];
    long count = 0;

    do
    {
        fillRandomSquare(randomSquare);
        count++;
    } while (!isLoShuMagicSquare(randomSquare));

    printf("Random generation success!\n");
    printf("Total number of squares generated and tested: %ld\n", count);
    printSquare(randomSquare);

    return 0;
}

/* checks whether a 3x3 array is a Lo Shu Magic Square */
int isLoShuMagicSquare(int square[SIZE][SIZE])
{
    int used[10] = {0};   /* index 1..9 used to track duplicates */
    int row, col;
    int sum;

    /* check numbers 1-9 appear exactly once */
    for (row = 0; row < SIZE; row++)
    {
        for (col = 0; col < SIZE; col++)
        {
            int value = square[row][col];

            if (value < 1 || value > 9)
                return 0;

            if (used[value] == 1)
                return 0;

            used[value] = 1;
        }
    }

    /* check first row sum */
    sum = square[0][0] + square[0][1] + square[0][2];

    /* check all rows */
    for (row = 0; row < SIZE; row++)
    {
        int rowSum = 0;
        for (col = 0; col < SIZE; col++)
            rowSum += square[row][col];

        if (rowSum != sum)
            return 0;
    }

    /* check all columns */
    for (col = 0; col < SIZE; col++)
    {
        int colSum = 0;
        for (row = 0; row < SIZE; row++)
            colSum += square[row][col];

        if (colSum != sum)
            return 0;
    }

    /* check main diagonal */
    if ((square[0][0] + square[1][1] + square[2][2]) != sum)
        return 0;

    /* check other diagonal */
    if ((square[0][2] + square[1][1] + square[2][0]) != sum)
        return 0;

    return 1;
}

/* prints square in required format */
void printSquare(int square[SIZE][SIZE])
{
    int row, col;

    for (row = 0; row < SIZE; row++)
    {
        printf("[");
        for (col = 0; col < SIZE; col++)
        {
            printf("%d", square[row][col]);
            if (col < SIZE - 1)
                printf(" ");
        }
        printf("]\n");
    }
}

/* fills 3x3 square with numbers 1-9 in random order, no repeats */
void fillRandomSquare(int square[SIZE][SIZE])
{
    int numbers[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int i, j, temp;
    int index = 0;

    /* shuffle numbers array */
    for (i = 8; i > 0; i--)
    {
        j = rand() % (i + 1);
        temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    /* copy shuffled values into 3x3 square */
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            square[i][j] = numbers[index];
            index++;
        }
    }
}