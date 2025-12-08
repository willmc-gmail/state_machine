#include <stdio.h>
#include <math.h>

#define cbrt(X) \
    _Generic((X), \
             long double: cbrtl, \
             default: cbrt,  \
             const float: cbrtf, \
             float: cbrtf  \
    )(X)

int main(void)
{
    // double x = 8.0;
    // const float y = 3.375;
    // printf("cbrt(8.0) = %f\n", cbrt(x));
    // printf("cbrtf(3.375) = %f\n", cbrt(y));

    double x;
    float y;

    printf("Please enter a double value (e.g., 8.0): ");
    scanf("%lf", &x);

    printf("Please enter a float value (e.g., 3.375): ");
    scanf("%f", &y);

    printf("cbrt(%lf) = %f\n", x, cbrt(x));
    printf("cbrtf(%f) = %f\n", y, cbrt(y));

    return 0;
}


/**
Part 5
1. 
2. 
3. 
4. 
5. 
6. 

Part 6
1. 
2. 
3. 
4. 
5. 
6. 

Part 7
1. 
2. 
3. 
4. 
5. 
6. 



1388*36/40=1249
1388*36/39=1281

 */

