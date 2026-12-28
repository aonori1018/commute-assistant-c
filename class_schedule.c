#include <stdio.h>
#include <time.h>
#include <math.h>
#include "class_schedule.h"

// 時間割を表示する
void print_class_schedule(Class class_schedule[6])
{
    int time = 1;
    for (int i = 0; i < 6; i++)
    {
        // 昼休みを除く
        if (i == 2)
        {
            printf("昼休み: %s\n", class_schedule[i].class_name);
        }
        else
        {
            printf("%d限: %s\n", time, class_schedule[i].class_name);
            time++;
        }
    }
}

// 今と次の授業の情報を出す
void print_now_next_class_info(Day day)
{
    time_t now = time(NULL);
    struct tm *p = localtime(&now);

    int now_min = p->tm_hour * 60 + p->tm_min;

    for (int i = 0; i < 6; i++)
    {
        if (day.class_schedule[i].period.start_time <= now_min && now_min <= day.class_schedule[i].period.end_time)
        {
            if (i <= 4)
            {
                printf("今: %s %s %s ~%02d:%02d\n", day.class_schedule[i].period.number, day.class_schedule[i].class_name, day.class_schedule[i].place, day.class_schedule[i].period.end_time / 60, day.class_schedule[i].period.end_time % 60);
                printf("次: %s %s %s %02d:%02d~\n", day.class_schedule[i + 1].period.number, day.class_schedule[i + 1].class_name, day.class_schedule[i + 1].place, day.class_schedule[i + 1].period.start_time / 60, day.class_schedule[i + 1].period.start_time % 60);
            }

            else
            {
                printf("今: %s %s %s ~%02d:%02d\n", day.class_schedule[i].period.number, day.class_schedule[i].class_name, day.class_schedule[i].place, day.class_schedule[i].period.end_time / 60, day.class_schedule[i].period.end_time % 60);
                printf("次: 放課後\n");
            }
        }
    }

    for (int i = 0; i < 5; i++)
    {
        if (day.class_schedule[i].period.end_time < now_min && now_min < day.class_schedule[i + 1].period.start_time)
        {
            printf("今: %s終わり~%sの休み時間\n", day.class_schedule[i].period.number, day.class_schedule[i + 1].period.number);
            printf("次: %s %s %s %02d:%02d~\n", day.class_schedule[i + 1].period.number, day.class_schedule[i + 1].class_name, day.class_schedule[i + 1].place, day.class_schedule[i + 1].period.start_time / 60, day.class_schedule[i + 1].period.start_time % 60);
        }
    }

    if (now_min < day.class_schedule[0].period.start_time)
    {
        printf("今: 授業前\n");
        printf("次: %s %s %s %02d:%02d~\n", day.class_schedule[0].period.number, day.class_schedule[0].class_name, day.class_schedule[0].place, day.class_schedule[0].period.start_time / 60, day.class_schedule[0].period.start_time % 60);
    }
    else if (now_min > day.class_schedule[5].period.end_time)
    {
        printf("今: 放課後\n");
    }
}

// class_schedule[index]がn限を指すようにする
int get_index(float n)
{
    int index;
    if (n < 3)
    {
        index = (int)ceil(n) - 1;
    }
    else
    {
        index = (int)n;
    }

    return index;
}
