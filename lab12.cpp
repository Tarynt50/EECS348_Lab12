#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Function to check if a number is out of the range
int isOutOfRange(double x)
{
    return (x > 1.7e308 || x < -1.7e308);
}

double extractNumber(char str[])
{
    int i = 0;

    // Skip garbage characters
    while (str[i] != '\0' &&
           !isdigit(str[i]) &&
           str[i] != '+' &&
           str[i] != '-' &&
           str[i] != '.')
    {
        i++;
    }

    // No valid starting character found
    if (str[i] == '\0')
    {
        return -99999.99;
    }

    int start = i;

    // checks for sign at the beginning of the number
    if (str[i] == '+' || str[i] == '-')
    {
        // Invalid sign combinations become garbage
        if (!isdigit(str[i + 1]) &&
            str[i + 1] != '.')
        {
            i++;
            return extractNumber(&str[i]);
        }

        i++;
    }

    // Digits before decimal
    int digitsBefore = 0;

    while (isdigit(str[i]))
    {
        digitsBefore++;
        i++;
    }

    // Decimal portion
    int digitsAfter = 0;

    if (str[i] == '.')
    {
        i++;

        while (isdigit(str[i]))
        {
            digitsAfter++;
            i++;
        }
    }

    // Must contain at least one digit
    if (digitsBefore == 0 && digitsAfter == 0)
    {
        return -99999.99;
    }

    // Reject extremely large values
    if (digitsBefore + digitsAfter > 18)
    {
        return -99999.99;
    }

    // Exponent portion
    int hasExponent = 0;
    int exponentSign = 1;
    int exponentValue = 0;

    if (str[i] == 'e' || str[i] == 'E')
    {
        hasExponent = 1;
        i++;

        // Exponent sign
        if (str[i] == '+' || str[i] == '-')
        {
            if (str[i] == '-')
            {
                exponentSign = -1;
            }

            i++;
        }

        // Exponent must contain digits
        if (!isdigit(str[i]))
        {
            return -99999.99;
        }

        while (isdigit(str[i]))
        {
            exponentValue =
                exponentValue * 10 +
                (str[i] - '0');

            i++;
        }
    }

    // Check for invalid continuation
    int k = i;

    while (str[k] != '\0')
    {
        // another number later makes input invalid
        if (isdigit(str[k]))
        {
            return -99999.99;
        }

        k++;
    }

    // Begin manual conversion
    int j = start;

    int sign = 1;

    if (str[j] == '-')
    {
        sign = -1;
        j++;
    }
    else if (str[j] == '+')
    {
        j++;
    }

    double value = 0.0;

    // Integer portion
    while (isdigit(str[j]))
    {
        value =
            value * 10 +
            (str[j] - '0');

        j++;
    }

    // Fractional portion
    if (str[j] == '.')
    {
        j++;

        double place = 0.1;

        while (isdigit(str[j]))
        {
            value +=
                (str[j] - '0') * place;

            place *= 0.1;

            j++;
        }
    }

    // Apply exponent
    if (hasExponent)
    {
        int power =
            exponentSign * exponentValue;

        value *= pow(10, power);
    }

    // Apply sign
    value *= sign;

    // Range validation
    if (isOutOfRange(value))
    {
        return -99999.99;
    }

    return value;
}

int main()
{
    char input[256];

    while (1)
    {
        printf("Enter a string (or 'END' to quit): ");

        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = '\0';

        // Exit condition
        if (strcmp(input, "END") == 0)
        {
            printf("Program terminated.\n");
            break;
        }

        double result = extractNumber(input);

        if (result == -99999.99)
        {
            printf("Invalid input: ");
            printf("No valid floating-point number found\n\n");
        }
        else
        {
            printf("Extracted number: %.4f\n\n",
                   result);
        }
    }

    return 0;
}