#include <assert.h>
#include <stdio.h>
#include "class_schedule.h"

void test_get_index(void)
{
    assert(get_index(1) == 0);
    assert(get_index(2) == 1);
    assert(get_index(2.4) == 2);
    assert(get_index(2.5) == 2);
    assert(get_index(3) == 3);
    assert(get_index(4) == 4);
    assert(get_index(5) == 5);
}

int main(void)
{
    test_get_index();
    
    printf("OK\n");
}