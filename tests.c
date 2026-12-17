#include "src/magic.h"
#include <stdio.h>
#include <assert.h>
#include <time.h>
#include <stdlib.h>

// S2409280 – Renan Mendes 

int main(int argc, char **argv)
{
    printf("\nTest 1: Mixed Operations\n");
    MAGIC m = MAGICinit();
    /*  Before:  [0][1][2][3][4][5][6][7][8][9]
        After:   [0][1][4][5][6][X][Y][7][8][9]  */
    MAGICremove(m, 2, 2);
    MAGICadd(m, 5, 3);
    MAGICremove(m, 7, 1);
    assert(MAGICmap(m, STREAM_IN_OUT, 0) == 0);
    assert(MAGICmap(m, STREAM_IN_OUT, 1) == 1);
    assert(MAGICmap(m, STREAM_IN_OUT, 2) == -1);
    assert(MAGICmap(m, STREAM_IN_OUT, 3) == -1);
    assert(MAGICmap(m, STREAM_IN_OUT, 4) == 2);
    assert(MAGICmap(m, STREAM_IN_OUT, 5) == 3);
    assert(MAGICmap(m, STREAM_IN_OUT, 6) == 4);
    assert(MAGICmap(m, STREAM_IN_OUT, 7) == 7);
    assert(MAGICmap(m, STREAM_OUT_IN, 8) == 8);
    assert(MAGICmap(m, STREAM_OUT_IN, 9) == 9);
    assert(MAGICmap(m, STREAM_OUT_IN, 5) == -1);
    assert(MAGICmap(m, STREAM_OUT_IN, 6) == -1);
    MAGICdestroy(m);
    printf("PASS\n");

    printf("\nTest 2: Invalid Input\n");
    m = MAGICinit();
    assert(MAGICmap(NULL, STREAM_IN_OUT, 0) == -1);
    assert(MAGICmap(m, STREAM_IN_OUT, -1) == -1);
    MAGICdestroy(m);
    printf("PASS\n");
    
    printf("\nTest 3: Empty Stream\n");
    m = MAGICinit();
    assert(MAGICmap(m, STREAM_IN_OUT, 0) == 0);
    assert(MAGICmap(m, STREAM_OUT_IN, 0) == 0);
    assert(MAGICmap(m, STREAM_IN_OUT, 100) == 100);
    MAGICdestroy(m);
    printf("PASS\n\n");

}
