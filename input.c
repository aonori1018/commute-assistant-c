#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "input.h"

// 配列の中に'\n'があるか判定する
bool in_n(int n, char s[n])
{
    for (int i = 0; i < n; i++)
    {
        if (s[i] == '\n')
        {
            return true;
        }
    }
    return false;
}

// 何限かを得る
float get_period(char *q)
{
    char s[4];
    while (true)
    {
        printf("%s: ", q);
        if (fgets(s, sizeof(s), stdin) == NULL)
        {
            printf("Nothing from stdin\n");
            return -1;
        }
        float n = atof(s);

        while (!(in_n(4, s)))
        {
            if (fgets(s, sizeof(s), stdin) == NULL)
            {
                return -1;
            }
        }

        printf("\n");

        if (n == 1 ||
            n == 2 ||
            n == 3 ||
            n == 4 ||
            n == 5)
        {
            return n;
        }
        else if (2 < n && n < 3)
        {
            return n;
        }
    }
}

// 0~timeまでの整数を受け付ける
int get_limit_time(int time)
{
    while (true)
    {
        char limit_s[4];
        char limit_sub_s[4];
        if (fgets(limit_sub_s, sizeof(limit_sub_s), stdin) == NULL)
        {
            printf("Nothing from stdin\n");
            return -1;
        }
        strcpy(limit_s, limit_sub_s);

        while (!in_n(4, limit_sub_s))
        {
            if (fgets(limit_sub_s, sizeof(limit_sub_s), stdin) == NULL)
            {
                return -1;
            }
        }

        int limit;
        int count = 0;
        if (in_n(4, limit_s))
        {
            count = sscanf(limit_s, "%2d\n", &limit);
        }

        if (count == 1 && 0 <= limit && limit <= time)
        {
            return limit;
        }
    }
}

// commuteかreturnを得る
int get_commute_or_return(char s[10])
{
    char sub_s[10];
    // 行きか帰りか選ぶ
    printf("commute or return?\n");
    if (fgets(sub_s, sizeof(sub_s), stdin) == NULL)
    {
        printf("Nothing from stdin\n");
        return 1;
    }
    strcpy(s, sub_s);

    while (!in_n(10, sub_s))
    {
        if (fgets(sub_s, sizeof(sub_s), stdin) == NULL)
        {
            return 1;
        }
    }

    return 0;
}

// 一文字を得る
int get_one_char(char s[3])
{
    char sub_s[3];
    if (fgets(sub_s, sizeof(sub_s), stdin) == NULL)
    {
        printf("Nothing from stdin\n");
        return 1;
    }
    strcpy(s, sub_s);

    while (!in_n(3, sub_s))
    {
        if (fgets(sub_s, sizeof(sub_s), stdin) == NULL)
        {
            return 1;
        }
    }

    return 0;
}
