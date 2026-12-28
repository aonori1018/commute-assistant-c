#ifndef ASSISTANT_H
#define ASSISTANT_H

typedef struct
{
    int depart_time;
    int arrival_time;
} TrainSchedule;

typedef struct
{
    char *number;
    int start_time;
    int end_time;
} Period;

typedef struct
{
    Period period;
    char *class_name;
    char *place;
} Class;

typedef struct
{
    char *day_name;
    Class *class_schedule;
    TrainSchedule *commute_timetable;
    TrainSchedule *return_timetable;
} Day;

#endif