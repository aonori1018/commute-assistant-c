#include <stdio.h>
#include "timetable.h"

#define TIME_PREPARE 60
#define TIME_BETWEEN_HOME_STATION_SUNNY 10
#define TIME_BETWEEN_HOME_STATION_RAINY 20

// oo:oo->00:00のそれぞれの時刻を０時からの分で表現する
TrainSchedule convert(char *p)
{
    TrainSchedule TS;
    int a, b, c, d;
    int count = sscanf(p, "%d:%d -> %d:%d", &a, &b, &c, &d);
    if (count != 4)
    {
        TS.depart_time = 0;
        TS.arrival_time = 0;

        return TS;
    }

    if (a == 0 || a == 1)
    {
        a += 24;
    }
    if (c == 0 || c == 1)
    {
        c += 24;
    }
    TS.depart_time = a * 60 + b;
    TS.arrival_time = c * 60 + d;

    return TS;
}

// リミットに間に合う最後の電車のindex
int determine_last_train(int limit_time, TrainSchedule *timetable, int commute_counter)
{
    if (commute_counter == 0)
    {
        return -1;
    }
    if (limit_time >= timetable[commute_counter - 1].arrival_time)
    {
        return commute_counter - 1;
    }
    int left = 0;
    int right = commute_counter - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;

        if (timetable[mid].arrival_time > limit_time)
        {
            right = mid - 1;
        }
        else if (limit_time < timetable[mid + 1].arrival_time)
        {
            return mid;
        }
        else
        {
            left = mid + 1;
        }
    }
    return -1;
}

// 今から最速で乗れる電車のindex
int determine_first_train(int start_time, TrainSchedule *timetable, int counter)
{
    int left = 0;
    int right = counter - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;

        if (mid == 0)
        {
            if (start_time <= timetable[0].depart_time)
            {
                return 0;
            }
        }

        if (timetable[mid].depart_time < start_time)
        {
            left = mid + 1;
        }
        else if (timetable[mid - 1].depart_time < start_time)
        {
            return mid;
        }
        else
        {
            right = mid - 1;
        }
    }
    return -1;
}

// 0時からの分を24時間表記で出力する
void print_converted_time(int minutes)
{
    printf("%02d:%02d\n", minutes / 60, minutes % 60);
}

// timetableを開く
FILE *open_timetable(char *s_1, char *s_2)
{
    char file_name[50];
    snprintf(file_name, sizeof(file_name), "%s_%s_timetable.txt", s_1, s_2);

    FILE *f = fopen(file_name, "r");
    if (f == NULL)
    {
        printf("Could not open %s\n", file_name);
        return NULL;
    }
    return f;
}

// ダイヤを得て本数を返す
int install_timetable(TrainSchedule *timetable, FILE *f, int size)
{
    char line[20];
    int counter = 0;

    while (fgets(line, sizeof(line), f) != NULL)
    {
        TrainSchedule TS = convert(line);
        if (TS.depart_time == 0 && TS.arrival_time == 0)
        {
            continue;
        }
        if (counter >= size)
        {
            printf("too many trains\n");
            return -1;
        }
        timetable[counter] = TS;
        counter++;
    }

    return counter;
}

// 電車を3本まで表示
void print_123trains(TrainSchedule *timetable, int first_train_index, int counter)
{
    if (first_train_index == counter - 1)
    {
        printf("%d本目 %02d:%02d->%02d:%02d\n", 1, timetable[first_train_index].depart_time / 60, timetable[first_train_index].depart_time % 60, timetable[first_train_index].arrival_time / 60, timetable[first_train_index].arrival_time % 60);
    }
    else if (first_train_index == counter - 2)
    {
        for (int i = 0; i < 2; i++)
        {
            printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, timetable[first_train_index + i].depart_time / 60, timetable[first_train_index + i].depart_time % 60, timetable[first_train_index + i].arrival_time / 60, timetable[first_train_index + i].arrival_time % 60);
        }
    }
    else
    {
        for (int i = 0; i < 3; i++)
        {
            printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, timetable[first_train_index + i].depart_time / 60, timetable[first_train_index + i].depart_time % 60, timetable[first_train_index + i].arrival_time / 60, timetable[first_train_index + i].arrival_time % 60);
        }
    }
}

void print_leave_time(TrainSchedule *timetable, int index_last_train, Class *class_schedule, int index, int day_kind)
{
    // 家を出る時間
    int leave_time_sunny = timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_SUNNY;
    int leave_time_rainy = timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_RAINY;

    // 起床時刻
    int getup_time_sunny = leave_time_sunny - TIME_PREPARE;
    int getup_time_rainy = leave_time_rainy - TIME_PREPARE;

    printf("晴れの日\n");
    printf("起床時刻: ");
    print_converted_time(getup_time_sunny);
    printf("家出る時間: ");
    print_converted_time(leave_time_sunny);
    printf("電車の出発時刻 ");
    print_converted_time(timetable[index_last_train].depart_time);
    printf("電車の到着時刻 ");
    print_converted_time(timetable[index_last_train].arrival_time);
    if (1 <= day_kind && day_kind <= 5)
    {
        printf("授業開始時間 %02d:%02d\n", class_schedule[index].period.start_time / 60, class_schedule[index].period.start_time % 60);
    }

    printf("\n");

    printf("雨の日\n");
    printf("起床時刻: ");
    print_converted_time(getup_time_rainy);
    printf("家出る時間: ");
    print_converted_time(leave_time_rainy);
    printf("電車の出発時刻 ");
    print_converted_time(timetable[index_last_train].depart_time);
    printf("電車の到着時刻 ");
    print_converted_time(timetable[index_last_train].arrival_time);
    if (1 <= day_kind && day_kind <= 5)
    {
        printf("授業開始時間 %02d:%02d\n", class_schedule[index].period.start_time / 60, class_schedule[index].period.start_time % 60);
    }
}

int convert_time(int min)
{
    if (min < 120)
    {
        min += 24 * 60;
    }
    return min;
}

int from_open_to_close(char *s_1, char *s_2, TrainSchedule *timetable)
{
    // ダイヤを取得する
    FILE *f = open_timetable(s_1, s_2);
    if (f == NULL)
    {
        return -1;
    }

    int counter = install_timetable(timetable, f, 500);
    if (counter == -1)
    {
        fclose(f);
        return -1;
    }

    fclose(f);

    return counter;
}

int from_get_first_t_print(int min, TrainSchedule *timetable, int counter)
{
    int first_train_index = determine_first_train(min, timetable, counter);
    if (first_train_index == -1)
    {
        printf("No train exists\n");
        return 1;
    }

    printf("\n");

    print_123trains(timetable, first_train_index, counter);

    return 0;
}
