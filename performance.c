#include "src/magic.h"
#include <stdio.h>
#include <assert.h>
#include <time.h>
#include <stdlib.h>

// S2409280 – Renan Mendes 

void n_operations(MAGIC m, int n)
{
    srand(time(NULL));
    int lb = 0;
    int pos;
    int length;
    for (int i = 0; i < n; i++)
    {
        pos = 1 + (rand() % (2147483647 - 1));
        length = 1 + (rand() % pos);
        if (lb)
            MAGICadd(m, pos, length);
        else
            MAGICremove(m, pos, length);
        lb = !lb;
    }
}

int main(int argc, char **argv)
{
    printf("\nN random operations\n");
    int n = 1;
    int test_pos = 0;
    while (n <= 100000000)
    {
        MAGIC m = MAGICinit();
        n_operations(m, n);
        clock_t begin = clock();
        assert(MAGICmap(m, STREAM_IN_OUT, test_pos) == 0);
        clock_t end = clock();
        double time_spent = (double)(end - begin) / (CLOCKS_PER_SEC / 1000);
        printf("n = %9.d - search  time = %6.2f miliseconds\n", n, time_spent);
        begin = clock();
        MAGICdestroy(m);
        end = clock();
        time_spent = (double)(end - begin) / (CLOCKS_PER_SEC / 1000);
        printf("n = %9.d - destroy time = %6.2f miliseconds\n\n", n, time_spent);
        n = n * 10;
    }
    printf("PASS\n");

    printf("\n===== ALL TESTS PASSED =====\n");
    return 0;
}
