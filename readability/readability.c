#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int analyze_text(string s);

int main(void)
{
    string s = get_string("Her: ");
    int index = analyze_text(s);

    if (index > 16)
        printf("Grade 16+\n");
    else if (index < 1)
        printf("Before Grade 1\n");
    else
        printf("Grade %i\n", index);
}

int analyze_text(string s)
{
    int char_count = 0;
    int word_count = 1;
    int sentence_count = 0;

    int i, n;
    for (i = 0, n = strlen(s); i < n; i++)
    {
        char c = tolower(s[i]);
        // count english chars
        if (c >= 'a' && c <= 'z')
            char_count += 1;
        // count spaces
        if (c == ' ')
            word_count += 1;
        // count sentences
        if (c == '!' || c == '?' || c == '.')
            sentence_count += 1;
    }

    // calculate coleman-liau index
    float letter_per_100_words = (float) char_count / word_count * 100;
    float sentences_per_100_words = (float) sentence_count / word_count * 100;

    int index = round((0.0588 * (letter_per_100_words)) - (0.296 * sentences_per_100_words) - 15.8);

    return index;
}
