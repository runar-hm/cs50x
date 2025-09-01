#include <cs50.h>
#include <math.h>
#include <stdio.h>

bool checksum(long cc);
void check_card_provider(long cc);

int main(void)
{
    long cc;
    cc = get_long("Totally safe to enter your cc here: ");
    if (checksum(cc) == false)
    {
        printf("INVALID\n");
    }
    else
        check_card_provider(cc);
}

bool checksum(long cc)
{
    // Variables for summing every other numbers
    int sum = 0;

    long modulo = 10;
    long divider = 1;
    int i;
    
    // Looping through each cc number, multiplying every other n by 2 and adding to running sum
    for (i = 0; i < 16; i++)
    {
        int number = (cc % modulo) / divider;
        int number_multiplied = number * 2;

        if (i % 2 == 0)
        {
            sum += number;
        }

        else if (number_multiplied < 10)
        {
            sum += number_multiplied;
        }
        // if multiplied number is bigger than 9, split digits
        else
        {
            int first_digit = number_multiplied % 10;
            int second_digit = number_multiplied / 10;
            sum += first_digit;
            sum += second_digit;
        }

        modulo *= 10;
        divider *= 10;
    }

    // Check if checksum % 10 = 0
    if (sum % 10 == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// check if cc number has 13, 15 or 16 digits
void check_card_provider(long cc)
{
    const long TEN_TO_THE_12 = 1000000000000;
    const long TEN_TO_THE_13 = 10000000000000;
    const long TEN_TO_THE_15 = 1000000000000000;
    const long TEN_TO_THE_16 = 10000000000000000;
    const long TEN_TO_THE_14 = 100000000000000;

    // Invalid if under 13 digits.
    if (cc / TEN_TO_THE_12 == 0)
    {
        printf("INVALID\n");
    }

    // Visa if 13 digits and starts with 4
    else if (cc / TEN_TO_THE_13 == 0)
    {
        int first_digit = cc / TEN_TO_THE_12;
        if (first_digit == 4)
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }

    // Handle 15 digits
    else if (cc / TEN_TO_THE_15 == 0)
    {
        int first_digit = cc / TEN_TO_THE_14;
        int second_digit = (cc / TEN_TO_THE_13) % 10;
        if (first_digit == 3 && (second_digit == 4 || second_digit == 7))
        {
            printf("AMEX\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    // Handle 16 digits
    else if (cc / TEN_TO_THE_16 == 0)
    {
        int first_digit = cc / TEN_TO_THE_15;
        int second_digit = (cc / TEN_TO_THE_14) % 10;

        if (first_digit == 4)
        {
            printf("VISA\n");
        }
        else if (first_digit == 5 && second_digit > 0 && second_digit < 6)
        {
            printf("MASTERCARD\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
}
