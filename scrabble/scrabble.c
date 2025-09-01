// takes two input words and prints scrabble winner

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int compute_score(string w);

int main(void)
{
    // Prompt two users for words
    string w1 = get_string("Player 1: ");
    string w2 = get_string("Player 2: ");

    // Compute scores for each player
    int s1 = compute_score(w1);
    int s2 = compute_score(w2);

    // Print winner
    if (s1 > s2)
    {
        printf("Player 1 wins!\n");
    }
    else if (s2 > s1)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

// Compute score by converting to lower case and only counting a-z characters
int compute_score(string w)
{
    int score = 0;
    int i, n;
    for (i = 0, n = strlen(w); i < n; i++)
    {
        char c = tolower(w[i]);

        // check if character is within a-z range
        if (c >= 'a' && c <= 'z')
        {
            score += POINTS[c - 'a'];
        }
        else
            continue;
    }
    return score;
}
