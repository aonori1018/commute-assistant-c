#include <assert.h>
#include <stdio.h>
#include "timetable.h"

void test_convert(void)
{
    assert(convert("6:00 -> 06:59").depart_time == 6 * 60);
    assert(convert("6:00 -> 06:59").arrival_time == 6 * 60 + 59);
    assert(convert("00:00 -> 0:59").depart_time == 24 * 60);
    assert(convert("00:00 -> 0:59").arrival_time == 24 * 60 + 59);
    assert(convert("01:00 -> 01:30").depart_time == 25 * 60);
    assert(convert("01:00 -> 01:30").arrival_time == 25 * 60 + 30);
    assert(convert("\n").depart_time == 0);
    assert(convert("\n").arrival_time == 0);
    assert(convert("2:00 -> 2:30").depart_time == 2 * 60);
    assert(convert("2:00 -> 2:30").arrival_time == 2 * 60 + 30);
    assert(convert("23:30 -> 00:30").depart_time == 23 * 60 + 30);
    assert(convert("23:30 -> 00:30").arrival_time == 24 * 60 + 30);
    assert(convert("10:00").depart_time == 0);
    assert(convert("10:00").arrival_time == 0);
    assert(convert("1").depart_time == 0);
    assert(convert("1").arrival_time == 0);
    assert(convert("10:00 -> 12").depart_time == 0);
    assert(convert("10:00 -> 12").arrival_time == 0);
    assert(convert("7 -> 8:00").depart_time == 0);
    assert(convert("7 -> 8:00").arrival_time == 0);
    assert(convert("000012:00030 -> 000013:0000").depart_time == 12 * 60 + 30);
    assert(convert("000012:00030 -> 000013:0000").arrival_time == 13 * 60);
}

int main(void)
{
    test_convert();

    printf("OK\n");
}