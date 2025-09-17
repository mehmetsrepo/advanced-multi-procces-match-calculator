#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void instructions()
{
    printf("welcome to multi procces math calculator!\n");
    printf("'+' to add. '-' to substract, '*' to multiply, '/' to divide, 'f' to take factorial, 'p' to take percent of, 'e' to take exponential.\n");
    printf("enter 'q' to exit the program.\n");
}

void clearbuffer()
{
    int c;
    while((c = getchar()) != '\n' && c != EOF) {}
}

double numbers(char *const prompt)
{
    double x;
    printf("%s", prompt);
    while(scanf("%lf", &x) != 1)
    {
        printf("invalid input! please enter a number: ");
        clearbuffer();
    }
    clearbuffer();
    return x;
}

char operations(char *const prompt)
{
    char c;
    printf("%s", prompt);
    scanf("%c", &c);
    clearbuffer();
    return c;
}

long long facto(long c)
{
    if(c < 0)
    {
        printf("negative numbers dont have factorials!\n");
        return 0;
    }
    if(c < 3 && c > 0)
    {
        return c;
    }

    long ret = 2;
    for(int i = 2; i < c;i++)
    {
        ret *= i + 1;
    }
    return ret;
}

void calc(double *res , char op, double operand)
{
    switch (op)
    {
    case '+':
        *res += operand;
        break;
    case '-':
        *res -= operand;
        break;
    case '*':
        *res *= operand;
        break;
    case '/':
        if(operand == 0)
        {
            printf("no divison by zero!\n");
            return;
        }
        *res /= operand;
        break;
    case 'p':
    {
        double ret = *res * operand;
        *res = ret / 100;
        break;
    }
    case 'e':
    {
        double ret = *res;
        while(operand > 1)
        {
            *res *= ret;
            operand--;
        }
        break;
    }
    case 'f':
        if(*res < 0 || res > 20)
        {
            printf("factorial only supported between 0-20!\n");
            return;
        }
        *res = (double)facto((int)*res);
        break;
    default:
        printf("invalid input! please enter an valid operation.");
        break;
    }
}


int main()
{
    instructions();
    double res = numbers("enter the first number: ");
    while(1)
    {
        printf("current result: %.2lf\n", res);
        char op = operations("enter the operation(+,-,/,*,f,p,e,q): ");
        while(op != '+' && op != '-' && op != '*' && op != '/' && op != 'f' && op != 'e' && op != 'p' && op != 'q')
        {
            op = operations("invalid input! please enter any of the operations(+,-,/,*,f,p,e,q): ");
        }
        if(op == 'q')
        {
            printf("quting the program...\n");
            break;
        }
        if(op == 'f')
        {
            calc(&res,op,0);
            continue;
        }
        double operand = numbers("enter the next number: ");
        calc(&res,op,operand);
    }
    printf("final result: %.2lf", res);
    return 0;
}