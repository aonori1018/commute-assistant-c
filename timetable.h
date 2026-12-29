#ifndef TIMETABLE_H
#define TIMETABLE_H
#include "assistant.h"
#include <stdio.h>

TrainSchedule convert(char *p);
int determine_last_train(int limit_time, TrainSchedule *timetable, int commute_counter);
int determine_first_train(int start_time, TrainSchedule *timetable, int return_counter);
void print_converted_time(int minutes);
FILE *open_timetable(char *s_1, char *s_2);
int install_timetable(TrainSchedule *timetable, FILE *f, int size);
void print_123trains(TrainSchedule *timetable, int first_train_index, int counter);
void print_leave_time(TrainSchedule *timetable, int index_last_train, Class *class_schedule, int index, int day_kind);
int convert_time(int min);
int from_open_to_close(char *s_1, char *s_2, TrainSchedule *timetable);
int from_get_first_t_print(int min, TrainSchedule *timetable, int counter);

#endif