#include <assert.h>
#include <stdio.h>
#include "timetable.h"

void test_convert(void);
void test_determine_last_train(void);
void test_determine_first_train(void);
void test_convert_time(void);
void test_install_timetable(void);

int main(void)
{
    test_convert();
    test_determine_last_train();
    test_determine_first_train();
    test_convert_time();
    test_install_timetable();

    printf("OK\n");
}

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

void test_determine_last_train(void)
{
    TrainSchedule timetable[5] =
    {
        {7 * 60, 8 * 60},
        {8 * 60, 9 * 60},
        {9 * 60, 10 * 60},
        {10 * 60, 11 * 60},
        {11 * 60, 12 * 60}
    };
    TrainSchedule TS[1];

    assert(determine_last_train(7 * 60 + 30, timetable, 5) == -1);
    assert(determine_last_train(7 * 60 + 59, timetable, 5) == -1);
    assert(determine_last_train(8 * 60, timetable, 5) == 0);
    assert(determine_last_train(8 * 60 + 30, timetable, 5) == 0);
    assert(determine_last_train(8 * 60 + 59, timetable, 5) == 0);
    assert(determine_last_train(9 * 60, timetable, 5) == 1);
    assert(determine_last_train(9 * 60 + 30, timetable, 5) == 1);
    assert(determine_last_train(9 * 60 + 59, timetable, 5) == 1);
    assert(determine_last_train(10 * 60, timetable, 5) == 2);
    assert(determine_last_train(10 * 60 + 30, timetable, 5) == 2);
    assert(determine_last_train(10 * 60 + 59, timetable, 5) == 2);
    assert(determine_last_train(11 * 60, timetable, 5) == 3);
    assert(determine_last_train(11 * 60 + 59, timetable, 5) == 3);
    assert(determine_last_train(12 * 60, timetable, 5) == 4);
    assert(determine_last_train(12 * 60 + 30, timetable, 5) == 4);
    assert(determine_last_train(12 * 60, TS, 0) == -1);
}

void test_determine_first_train(void)
{
    TrainSchedule timetable[5] =
    {
        {7 * 60, 8 * 60},
        {8 * 60, 9 * 60},
        {9 * 60, 10 * 60},
        {10 * 60, 11 * 60},
        {11 * 60, 12 * 60}
    };
    TrainSchedule TS_0[1];   
    TrainSchedule TS_1[1] = {{10 * 60, 11 * 60}};

    assert(determine_first_train(6 * 60 + 30, timetable, 5) == 0);
    assert(determine_first_train(7 * 60, timetable, 5) == 0);
    assert(determine_first_train(7 * 60 + 1, timetable, 5) == 1);
    assert(determine_first_train(7 * 60 + 30, timetable, 5) == 1);
    assert(determine_first_train(8 * 60, timetable, 5) == 1);
    assert(determine_first_train(8 * 60 + 1, timetable, 5) == 2);
    assert(determine_first_train(8 * 60 + 30, timetable, 5) == 2);
    assert(determine_first_train(9 * 60, timetable, 5) == 2);
    assert(determine_first_train(9 * 60 + 1, timetable, 5) == 3);
    assert(determine_first_train(9 * 60 + 30, timetable, 5) == 3);
    assert(determine_first_train(10 * 60, timetable, 5) == 3);
    assert(determine_first_train(10 * 60 + 1, timetable, 5) == 4);
    assert(determine_first_train(10 * 60 + 30, timetable, 5) == 4);
    assert(determine_first_train(11 * 60, timetable, 5) == 4);
    assert(determine_first_train(11 * 60 + 1, timetable, 5) == -1);
    assert(determine_first_train(12 * 60, timetable, 5) == -1);
    assert(determine_first_train(12 * 60, TS_0, 0) == -1);
    assert(determine_first_train(9 * 60 + 30, TS_1, 1) == 0);
    assert(determine_first_train(10 * 60, TS_1, 1) == 0);
    assert(determine_first_train(10 * 60 + 1, TS_1, 1) == -1);
    assert(determine_first_train(10 * 60 + 30, TS_1, 1) == -1);
}

void test_convert_time(void)
{
    assert(convert_time(119) == 119 + 24 * 60);
    assert(convert_time(120) == 120);
}

void test_install_timetable(void)
{
    FILE *f = fopen("test_timetable.txt", "r");
    assert(f != NULL);

    TrainSchedule timetable[50];
    assert(install_timetable(timetable, f, 50) == 4);
    assert(timetable[3].depart_time == 19 * 60 + 45);
    assert(timetable[3].arrival_time == 20 * 60 + 11);

    FILE *f_small = fopen("test_timetable.txt", "r");
    assert(f_small != NULL);

    TrainSchedule small_timetable[2];
    assert(install_timetable(small_timetable, f_small, 2) == -1);
    
    FILE *f_just = fopen("test_timetable.txt", "r");
    assert(f_just != NULL);

    TrainSchedule just_timetable[4];
    assert(install_timetable(just_timetable, f_just, 4) == 4);

    fclose(f);
    fclose(f_small);
    fclose(f_just);
}