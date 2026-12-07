#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "../src/power_levels.h"
int main(void)
{
    assert(pl_band(13600000) == 0 && pl_band(17400000) == 0 && pl_band(19000000) == 0);
    assert(pl_band(22000000) == 1 && pl_band(26000000) == 1 && pl_band(30000000) == 1);
    assert(pl_band(40000000) == 2 && pl_band(44999999) == 2);
    assert(pl_band(45000000) == 3 && pl_band(46267500) == 3 && pl_band(52000000) == 3);
    assert(pl_from_old(0) == 2 && pl_from_old(1) == 3 && pl_from_old(2) == 4 && pl_from_old(3) == 2);
    assert(pl_cap(0) == 0 && pl_cap(1) == 1 && pl_cap(2) == 2 && pl_cap(5) == 2);
    assert(pl_word_level(1, 2) == 0 && pl_word_level(6, 0) == 5);
    assert(pl_word_level(0, 1) == 3 && pl_word_level(7, 2) == 4 && pl_word_level(0xFFFF, 0) == 2);
    assert(pl_reg(99, 46267500) == pl_tab[3][PL_1W]);
    assert(pl_reg(4, 14400000) == pl_tab[0][4] && pl_reg(0, 43300000) == pl_tab[2][0]);
    assert(!strcmp(pl_name[0], "0.1W") && !strcmp(pl_name[3], "2.5W") && !strcmp(pl_name[5], "10W"));
    printf("power_levels OK\n");
    return 0;
}
