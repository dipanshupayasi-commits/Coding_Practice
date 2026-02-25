#include<stdio.h>
#include <stdlib.h>
#include <limits.h>
#include<stdint.h>
#include <stdbool.h>

int divide(int dividend, int divisor) {

    unsigned long i  = 0;
    bool sign = (dividend < 0) ^ (divisor < 0) ? true: false;
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;
    
    unsigned long divd = dividend < 0 ? (~(unsigned long)dividend + 1) : dividend;
    unsigned long divs = divisor < 0 ? (~(unsigned long)divisor + 1) : divisor; 
    
    printf("%llu / %llu\n", divd, divs);
    while(divd >= divs)
    {
        
        divd -= divs;
        printf("divd = %llu / divs %llu i = %llu\n", divd, divs, i);
        i++;
    }

    printf("i = %llu sign %d\n", i, sign);
    if (sign == true)
    {
        i = ~i + 1;
    }
    if ((int)i < (int)INT_MIN)
    {
        return INT_MIN;
    } 
    else if ((int)i > (int)INT_MAX)
    {
         return INT_MAX;
    }
    else
    {
        return i;
    }
    
}
int gpt_divide(int dividend, int divisor) {
    // Handle special cases
    if (divisor == 0) return INT_MAX; // Avoid division by zero
    if (dividend == INT_MIN && divisor == -1) return INT_MAX; // Overflow case

    // Convert both dividend and divisor to positive to handle negative numbers
    int sign = (dividend < 0) ^ (divisor < 0) ? -1 : 1;
    long long abs_dividend = labs((long long)dividend);
    long long abs_divisor = labs((long long)divisor);

    // Perform integer division using bitwise operations
    long long quotient = 0;
    while (abs_dividend >= abs_divisor) {
        long long temp = abs_divisor, multiple = 1;
        while (abs_dividend >= (temp << 1)) {
            temp <<= 1;
            multiple <<= 1;
        }
        abs_dividend -= temp;
        quotient += multiple;
    }

    // Apply sign
    quotient *= sign;

    // Handle overflow
    if (quotient > INT_MAX) return INT_MAX;
    if (quotient < INT_MIN) return INT_MIN;

    return (int)quotient;
}

int main()
{
    int divident = 100002;
    int divisor = 23;
    int quest = divide(divident, divisor);

    printf("Result %d", quest);

}

#if 0
int divide(int dividend, int divisor) {

    uint64_t i  = 0;
    bool sign = (dividend < 0) ^ (divisor < 0) ? true: false;
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;
    
    uint64_t divd = dividend < 0 ? (~(uint64_t)dividend + 1) : dividend;
    uint64_t divs = divisor < 0 ? (~(uint64_t)divisor + 1) : divisor; 
    
    if (divs == 1) 
    {
        i = divd;
        goto exit;
    }
    while(divd >= divs)
    {
        divd -= divs;
        i++;
    }
exit:
    if (sign == true)
    {
        i = ~i + 1;
    }
    if ((int)i < (int)INT_MIN)
    {
        return INT_MIN;
    } 
    else if ((int)i > (int)INT_MAX)
    {
         return INT_MAX;
    }
    else
    {
        return i;
    }
    
}

#endif