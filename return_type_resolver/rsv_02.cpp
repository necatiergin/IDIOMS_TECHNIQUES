#include <cstdio>

int foo(int)
{
    return printf("int foo(int)\n");
}

double foo(double)
{
    return printf("double foo(double)\n");
}

int foo(int, int)
{
    return printf("int foo(int, int)\n");
}

int main()
{
    int (*fp1)(int) = foo;
    double (*fp2)(double) = foo;
    int (*fp3)(int) = foo;

    static_cast<double(*)(double)>(foo)(12);
}

