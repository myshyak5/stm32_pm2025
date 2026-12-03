#include <stdint.h>
#include "stm32f10x.h"
#include "uart.h"

void WriteString(const char *str)
{
    while (*str != '\0')
    {
        UART_Write(*str);
        str++;
    }
}

void WriteNumber(int32_t number)
{
    char buffer[10];
    int i = 0;
    uint32_t value = (uint32_t)number;

    if (number < 0)
    {
        UART_Write('-');
        value = 0u - value;
    }

    do
    {
        buffer[i++] = '0' + value % 10;
        value /= 10;
    }
    while (value != 0);

    while (i > 0)
    {
        UART_Write(buffer[--i]);
    }
}

int32_t ReadNumber(char *str, int *i)
{
    int32_t number = 0;
    int sign = 1;

    if (str[*i] == '-')
    {
        sign = -1;
        (*i)++;
    }

    while (str[*i] >= '0' && str[*i] <= '9')
    {
        number = number * 10 + str[*i] - '0';
        (*i)++;
    }

    return number * sign;
}

int main(void)
{
    SystemInit();
    UART_Init();

    char str[64];
    uint8_t ch;
    int32_t a, b, result;
    char operation;

    while (1)
    {
        WriteString("Enter expression: ");

        int i = 0;
        int overflow = 0;

        while (1)
        {
            ch = UART_Read();

            if (ch == '\r' || ch == '\n')
            {
                if (i == 0)
                    continue;

                break;
            }

            if (i < 63)
            {
                str[i++] = ch;
                UART_Write(ch);
            }
            else
            {
                overflow = 1;
            }
        }

        str[i] = '\0';
        WriteString("\r\n");

        if (overflow)
        {
            WriteString("Error\r\n");
            continue;
        }

        i = 0;
        a = ReadNumber(str, &i);
        operation = str[i];

        if (operation != '+' && operation != '-' &&
            operation != '*' && operation != '/')
        {
            WriteString("Error\r\n");
            continue;
        }

        i++;
        b = ReadNumber(str, &i);

        switch (operation)
        {
            case '+':
                result = a + b;
                break;

            case '-':
                result = a - b;
                break;

            case '*':
                result = a * b;
                break;

            case '/':
                if (b == 0)
                {
                    WriteString("Division by zero\r\n");
                    continue;
                }

                result = a / b;
                break;
        }

        WriteString("Result: ");
        WriteNumber(result);
        WriteString("\r\n");
    }
}