#include <stdio.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <ctype.h>
#include <stdlib.h>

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
} Priode;

typedef struct
{
    Priode priode;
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

// 各限の情報
Priode first_priode;
Priode frist_earlyhalf_priode;
Priode first_latehalf_priode;
Priode second_priode;
Priode second_earlyhalf_priode;
Priode second_latehalf_priode;
Priode lunch_priode;
Priode third_priode;
Priode third_earlyhalf_priode;
Priode third_latehalf_priode;
Priode fourth_priode;
Priode fourth_earlyhalf_priode;
Priode fourth_latehalf_priode;
Priode fifth_priode;
Priode fifth_earlyhalf_priode;
Priode fifth_latehalf_priode;

TrainSchedule commute_weekday_timetable[500];
TrainSchedule commute_holiday_timetable[500];
TrainSchedule return_weekday_timetable[500];
TrainSchedule return_holiday_timetable[500];
TrainSchedule convert(char *p);
void print_class_schedule(Class class_schedule[6]);
void print_now_next_class_info(Day day);
bool in_n(int n, char s[n]);
float get_priod(void);
int determin_last_train(int limit_time, TrainSchedule *timetable, int commute_counter);
int determin_first_train(int start_time, TrainSchedule *timetable, int return_counter);
int get_limit_time(int time);
void print_converted_time(int minutes);

int main(void)
{
    time_t now = time(NULL);
    struct tm *p = localtime(&now);

#define TIME_PREPARE 90
#define TIME_BETWEEN_HOME_STATION_SUNNY 15
#define TIME_BETWEEN_HOME_STATION_RAINY 35
#define TIME_BRTWEEN_STATION_UNIVERSITY 13

    // 一限 8:50 -> 10:20
    first_priode.number = "一限";
    first_priode.start_time = 530;
    first_priode.end_time = 620;

    // 一限前半 8:50 -> 9:30
    frist_earlyhalf_priode.number = "一限";
    frist_earlyhalf_priode.start_time = 530;
    frist_earlyhalf_priode.end_time = 570;

    // 一限後半 9:40 -> 10:20
    first_latehalf_priode.number = "一限";
    first_latehalf_priode.start_time = 580;
    first_latehalf_priode.end_time = 620;

    // 二限 10:30 -> 12:00
    second_priode.number = "二限";
    second_priode.start_time = 630;
    second_priode.end_time = 720;

    // 二限前半 10:30 -> 11:10
    second_earlyhalf_priode.number = "二限";
    second_earlyhalf_priode.start_time = 630;
    second_earlyhalf_priode.end_time = 670;

    // 二限後半 11:20 -> 12:00
    second_latehalf_priode.number = "二限";
    second_latehalf_priode.start_time = 680;
    second_latehalf_priode.end_time = 720;

    // 昼 12:10 -> 12:50
    lunch_priode.number = "昼休み";
    lunch_priode.start_time = 730;
    lunch_priode.end_time = 770;

    // 三限 13:00 -> 14:30
    third_priode.number = "三限";
    third_priode.start_time = 780;
    third_priode.end_time = 870;

    // 三限前半 13:00 -> 13:40
    third_earlyhalf_priode.number = "三限";
    third_earlyhalf_priode.start_time = 780;
    third_earlyhalf_priode.end_time = 820;

    // 三限後半 13:50 -> 14:30
    third_latehalf_priode.number = "三限";
    third_latehalf_priode.start_time = 830;
    third_latehalf_priode.end_time = 870;

    // 四限 14:40 -> 16:10
    fourth_priode.number = "四限";
    fourth_priode.start_time = 880;
    fourth_priode.end_time = 970;

    // 四限前半 14:40 -> 15:20
    fourth_earlyhalf_priode.number = "四限";
    fourth_earlyhalf_priode.start_time = 880;
    fourth_earlyhalf_priode.end_time = 920;

    // 四限後半 15:30 -> 16:10
    fourth_latehalf_priode.number = "四限";
    fourth_latehalf_priode.start_time = 930;
    fourth_latehalf_priode.end_time = 970;

    // 五限 16:20 -> 17:50
    fifth_priode.number = "五限";
    fifth_priode.start_time = 980;
    fifth_priode.end_time = 1070;

    // 五限前半 16:20 -> 17:00
    fifth_earlyhalf_priode.number = "五限";
    fifth_earlyhalf_priode.start_time = 980;
    fifth_earlyhalf_priode.end_time = 1020;

    // 五限後半 17:10 -> 17:50
    fifth_latehalf_priode.number = "五限";
    fifth_latehalf_priode.start_time = 1030;
    fifth_latehalf_priode.end_time = 1070;

    // 月曜日の時間割を設定する
    Class Monday_class_schedule[6] =
        {
            {.priode = first_priode, "データサイエンス概論", "オンライン"},
            {.priode = second_priode, "なし", "なし"},
            {.priode = lunch_priode, "Active English", "7502"},
            {.priode = third_priode, "関わりの心理学", "K603"},
            {.priode = fourth_priode, "プログラミング基礎", "カナル会館3階"},
            {.priode = fifth_priode, "プログラミング基礎", "カナル会館3階"},
    };

    // 火曜日の時間割を設定する
    Class Tuesday_class_schedule[6] =
        {
            {.priode = first_priode, "計測実験(講義)", "K302"},
            {.priode = second_latehalf_priode, "Active English", "7502"},
            {.priode = lunch_priode, "なし", "なし"},
            {.priode = third_priode, "線形代数(講義)", "K505"},
            {.priode = fourth_priode, "経済政策入門", "K606"},
            {.priode = fifth_priode, "計算機概論", "K504"},
    };

    // 水曜日の時間割を設定する
    Class Wednesday_class_schedule[6] =
        {
            {.priode = first_priode, "解析学(講義)", "K606"},
            {.priode = second_earlyhalf_priode, "Active English", "7502"},
            {.priode = lunch_priode, "なし", "なし"},
            {.priode = third_priode, "なし", "なし"},
            {.priode = fourth_priode, "解析学(演習)", "K406"},
            {.priode = fifth_priode, "なし", "なし"},
    };

    // 木曜日の時間割を設定する
    Class Thursday_class_schedule[6] =
        {
            {.priode = first_priode, "なし", "なし"},
            {.priode = second_priode, "なし", "なし"},
            {.priode = lunch_priode, "Active English", "7502"},
            {.priode = third_priode, "統計的方法", "K505"},
            {.priode = fourth_priode, "なし", "なし"},
            {.priode = fifth_priode, "なし", "なし"},
    };

    // 金曜日の時間割を設定する
    Class Friday_class_schedule[6] =
        {
            {.priode = first_priode, "線形代数(演習)", "K207"},
            {.priode = second_priode, "なし", "なし"},
            {.priode = lunch_priode, "Active English", "7502"},
            {.priode = third_priode, "なし", "なし"},
            {.priode = fourth_priode, "計測実験", "実験室"},
            {.priode = fifth_priode, "計測実験", "実験室"},
    };

    // 休日の時間割を設定する
    Class holiday_class_schedule[6] =
        {
            {.priode = first_priode, "なし", "なし"},
            {.priode = second_priode, "なし", "なし"},
            {.priode = lunch_priode, "なし", "なし"},
            {.priode = third_priode, "なし", "なし"},
            {.priode = fourth_priode, "なし", "なし"},
            {.priode = fifth_priode, "なし", "なし"},
    };

    Day week[7] =
        {
            {"Sunday", holiday_class_schedule, commute_holiday_timetable, return_holiday_timetable},
            {"Monday", Monday_class_schedule, commute_weekday_timetable, return_weekday_timetable},
            {"Tuesday", Tuesday_class_schedule, commute_weekday_timetable, return_weekday_timetable},
            {"Wednesday", Wednesday_class_schedule, commute_weekday_timetable, return_weekday_timetable},
            {"Thursday", Thursday_class_schedule, commute_weekday_timetable, return_weekday_timetable},
            {"Friday", Friday_class_schedule, commute_weekday_timetable, return_weekday_timetable},
            {"Saturday", holiday_class_schedule, commute_holiday_timetable, return_holiday_timetable},
    };

    int day_kind = p->tm_wday;

    // 前日19時以降に翌日の情報を出す
    if (p->tm_hour >= 19)
    {
        while (true)
        {
            printf("明日の予定を確認する y/n\n");
            char c;
            int counter = 0;
            char s;
            do
            {
                scanf("%c", &s);
                counter++;
                if (counter == 1)
                {
                    c = s;
                }
                else if (counter == 3)
                {
                    c = '\n';
                    while (s != '\n')
                    {
                        scanf("%c", &s);
                    }
                }
            } while (s != '\n');

            printf("\n");

            if (c == 'n')
            {
                break;
            }
            else if (tolower(c) == 'y')
            {
                printf("明日の時間割\n");
                print_class_schedule(week[(day_kind + 1) % 7].class_schedule);
                printf("\n");

                if ((day_kind + 1) % 7 == 0 || (day_kind + 1) % 7 == 6)
                {
                    break;
                }

                // ダイヤを取得する
                FILE *f_commute = fopen("commute_weekday_timetable.txt", "r");
                if (f_commute == NULL)
                {
                    printf("Could not open commute_weekday_timetable\n");
                    return 1;
                }

                char line_commute[20];
                int counter_commute = 0;
                while (fgets(line_commute, sizeof(line_commute), f_commute) != NULL)
                {
                    commute_weekday_timetable[counter_commute] = convert(line_commute);
                    counter_commute++;
                }

                fclose(f_commute);

                float n = get_priod();

                // class_schedule[index]がn限を指すようにindexを設定する
                int index;
                if (n < 3)
                {
                    index = (int)ceil(n) - 1;
                }
                else
                {
                    index = (int)n;
                }

                // n限の開始時間
                int limit_time = week[day_kind + 1].class_schedule[index].priode.start_time;

                // 駅に到着するリミット
                int limit_arrival_time = limit_time - TIME_BRTWEEN_STATION_UNIVERSITY;

                // 間に合う最後の電車を確定させる
                int index_last_train = determin_last_train(limit_arrival_time, commute_weekday_timetable, counter_commute);
                if (index_last_train == -1)
                {
                    printf("No train exsist\n");
                    return 1;
                }

                // 家を出る時間
                int leave_time_sunny = week[day_kind + 1].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_SUNNY;
                int leave_time_rainy = week[day_kind + 1].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_RAINY;

                // 起床時刻
                int getup_time_sunny = leave_time_sunny - TIME_PREPARE;
                int getup_time_rainy = leave_time_rainy - TIME_PREPARE;

                printf("晴れの日\n");
                printf("起床時刻: ");
                print_converted_time(getup_time_sunny);
                printf("家出る時間: ");
                print_converted_time(leave_time_sunny);
                printf("電車の出発時刻 ");
                print_converted_time(week[day_kind + 1].commute_timetable[index_last_train].depart_time);
                printf("電車の到着時刻 ");
                print_converted_time(week[day_kind + 1].commute_timetable[index_last_train].arrival_time);
                printf("授業開始時間 %02d:%02d\n", week[day_kind + 1].class_schedule[index].priode.start_time / 60, week[day_kind + 1].class_schedule[index].priode.start_time % 60);

                printf("\n");

                printf("雨の日\n");
                printf("起床時刻: ");
                print_converted_time(getup_time_rainy);
                printf("家出る時間: ");
                print_converted_time(leave_time_rainy);
                printf("電車の出発時刻 ");
                print_converted_time(week[day_kind + 1].commute_timetable[index_last_train].depart_time);
                printf("電車の到着時刻 ");
                print_converted_time(week[day_kind + 1].commute_timetable[index_last_train].arrival_time);
                printf("授業開始時間 %02d:%02d\n", week[day_kind + 1].class_schedule[index].priode.start_time / 60, week[day_kind + 1].class_schedule[index].priode.start_time % 60);

                return 0;
            }
        }
    }
    // 平日
    if (1 <= day_kind && day_kind <= 5)
    {
        // 今日の時間割を表示する
        print_class_schedule(week[day_kind].class_schedule);
        printf("\n");

        // 今の時間、次の時間の授業に関する情報を出す
        print_now_next_class_info(week[day_kind]);

        printf("\n");

        while (true)
        {
            char s[10];
            char sub_s[10];
            // 行きか帰りか選ぶ
            printf("commute or return?\n");
            fgets(sub_s, sizeof(sub_s), stdin);
            strcpy(s, sub_s);

            while (!in_n(10, sub_s))
            {
                fgets(sub_s, sizeof(sub_s), stdin);
            }

            printf("\n");

            if (strcmp(s, "commute\n") == 0)
            {
                // ダイヤを取得する
                FILE *f_commute = fopen("commute_weekday_timetable.txt", "r");
                if (f_commute == NULL)
                {
                    printf("Could not open commute_weekday_timetable\n");
                    return 1;
                }

                char line_commute[20];
                int counter_commute = 0;
                while (fgets(line_commute, sizeof(line_commute), f_commute) != NULL)
                {
                    commute_weekday_timetable[counter_commute] = convert(line_commute);
                    counter_commute++;
                }

                fclose(f_commute);

                float n = get_priod();

                printf("\n");

                // class_schedule[index]がn限を指すようにindexを設定する
                int index;
                if (n < 3)
                {
                    index = (int)ceil(n) - 1;
                }
                else
                {
                    index = (int)n;
                }

                // n限の開始時間
                int limit_time = week[day_kind].class_schedule[index].priode.start_time;

                // 駅に到着するリミット
                int limit_arrival_time = limit_time - TIME_BRTWEEN_STATION_UNIVERSITY;

                // 間に合う最後の電車を確定させる
                int index_last_train = determin_last_train(limit_arrival_time, commute_weekday_timetable, counter_commute);
                if (index_last_train == -1)
                {
                    printf("No train exsist\n");
                    return 1;
                }

                // 家を出る時間
                int leave_time_sunny = week[day_kind].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_SUNNY;
                int leave_time_rainy = week[day_kind].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_RAINY;

                // 起床時刻
                int getup_time_sunny = leave_time_sunny - TIME_PREPARE;
                int getup_time_rainy = leave_time_rainy - TIME_PREPARE;

                printf("晴れの日\n");
                printf("起床時刻: ");
                print_converted_time(getup_time_sunny);
                printf("家出る時間: ");
                print_converted_time(leave_time_sunny);
                printf("電車の出発時刻 ");
                print_converted_time(week[day_kind].commute_timetable[index_last_train].depart_time);
                printf("電車の到着時刻 ");
                print_converted_time(week[day_kind].commute_timetable[index_last_train].arrival_time);
                printf("授業開始時間 %02d:%02d\n", week[day_kind].class_schedule[index].priode.start_time / 60, week[day_kind].class_schedule[index].priode.start_time % 60);

                printf("\n");

                printf("雨の日\n");
                printf("起床時刻: ");
                print_converted_time(getup_time_rainy);
                printf("家出る時間: ");
                print_converted_time(leave_time_rainy);
                printf("電車の出発時刻 ");
                print_converted_time(week[day_kind].commute_timetable[index_last_train].depart_time);
                printf("電車の到着時刻 ");
                print_converted_time(week[day_kind].commute_timetable[index_last_train].arrival_time);
                printf("授業開始時間 %02d:%02d\n", week[day_kind].class_schedule[index].priode.start_time / 60, week[day_kind].class_schedule[index].priode.start_time % 60);

                sleep(30);
                while (true)
                {
                    printf("\033[H\033[J");
                    fflush(stdout);
                    print_now_next_class_info(week[day_kind]);
                    sleep(60);
                }
                break;
            }

            else if (strcmp(s, "return\n") == 0)
            {
                // ダイヤを取得する
                FILE *f_return = fopen("return_weekday_timetable.txt", "r");
                if (f_return == NULL)
                {
                    printf("Could not open return_weekday_timetable\n");
                    return 1;
                }

                char line_return[20];
                int counter_return = 0;
                while (fgets(line_return, sizeof(line_return), f_return) != NULL)
                {
                    return_weekday_timetable[counter_return] = convert(line_return);
                    counter_return++;
                }

                fclose(f_return);

                while (true)
                {
                    char s[3];
                    char sub_s[3];
                    printf("今すぐ -> 1\n");
                    printf("授業後 -> 2\n");
                    fgets(sub_s, sizeof(sub_s), stdin);
                    strcpy(s, sub_s);

                    while (!in_n(3, sub_s))
                    {
                        fgets(sub_s, sizeof(sub_s), stdin);
                    }

                    printf("\n");

                    if (strcmp(s, "1\n") == 0)
                    {
                        int now_minutes = p->tm_hour * 60 + p->tm_min;
                        int first_train_index = determin_first_train(now_minutes, return_weekday_timetable, counter_return);
                        if (first_train_index == -1)
                        {
                            printf("No train exsist\n");
                            return 1;
                        }

                        if (first_train_index == counter_return - 1)
                        {
                            printf("%d本目 %02d:%02d->%02d:%02d\n", 1, week[day_kind].return_timetable[first_train_index].depart_time / 60, week[day_kind].return_timetable[first_train_index].depart_time % 60, week[day_kind].return_timetable[first_train_index].arrival_time / 60, week[day_kind].return_timetable[first_train_index].arrival_time % 60);
                        }
                        else if (first_train_index == counter_return - 2)
                        {
                            for (int i = 0; i < 2; i++)
                            {
                                printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, week[day_kind].return_timetable[first_train_index + i].depart_time / 60, week[day_kind].return_timetable[first_train_index + i].depart_time % 60, week[day_kind].return_timetable[first_train_index + i].arrival_time / 60, week[day_kind].return_timetable[first_train_index + i].arrival_time % 60);
                            }
                        }
                        else
                        {
                            for (int i = 0; i < 3; i++)
                            {
                                printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, week[day_kind].return_timetable[first_train_index + i].depart_time / 60, week[day_kind].return_timetable[first_train_index + i].depart_time % 60, week[day_kind].return_timetable[first_train_index + i].arrival_time / 60, week[day_kind].return_timetable[first_train_index + i].arrival_time % 60);
                            }
                        }
                        break;
                    }
                    else if (strcmp(s, "2\n") == 0)
                    {
                        float priode = get_priod();

                        printf("\n");

                        // class_schedule[index]が指定された限を指すようにindexを設定する
                        int index;
                        if (priode < 3)
                        {
                            index = (int)ceil(priode) - 1;
                        }
                        else
                        {
                            index = (int)priode;
                        }

                        int first_train_index = determin_first_train(week[day_kind].class_schedule[index].priode.end_time, return_weekday_timetable, counter_return);
                        for (int i = 0; i < 3; i++)
                        {
                            printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, week[day_kind].return_timetable[first_train_index + i].depart_time / 60, week[day_kind].return_timetable[first_train_index + i].depart_time % 60, week[day_kind].return_timetable[first_train_index + i].arrival_time / 60, week[day_kind].return_timetable[first_train_index + i].arrival_time % 60);
                        }

                        break;
                    }
                }

                break;
            }
        }
    }

    // 休日
    else
    {
        printf("今日は学校休み\n");
        printf("\n");

        char s[10];
        char sub_s[10];
        while (true)
        {
            printf("commute or return?\n");
            fgets(sub_s, sizeof(sub_s), stdin);
            strcpy(s, sub_s);

            while (!in_n(10, sub_s))
            {
                fgets(sub_s, sizeof(sub_s), stdin);
            }

            if (strcmp(s, "commute\n") == 0)
            {
                // ダイヤを取得する
                FILE *f_commute = fopen("commute_holiday_timetable.txt", "r");
                if (f_commute == NULL)
                {
                    printf("Counld not open commute_holiday_timetable\n");
                    return 1;
                }

                char line_commute[20];
                int commute_counter = 0;
                while (fgets(line_commute, sizeof(line_commute), f_commute) != NULL)
                {
                    commute_holiday_timetable[commute_counter] = convert(line_commute);
                    commute_counter++;
                }

                fclose(f_commute);

                while (true)
                {
                    printf("\n");
                    printf("自分で決める->1\n");
                    printf("今すぐ->2\n");

                    char s[3];
                    char sub_s[3];
                    fgets(sub_s, sizeof(sub_s), stdin);
                    strcpy(s, sub_s);

                    while (!in_n(3, sub_s))
                    {
                        fgets(sub_s, sizeof(sub_s), stdin);
                    }

                    if (strcmp(s, "1\n") == 0)
                    {
                        printf("\n");
                        printf("○○時□□分までにつく\n");

                        printf("○○:\n");
                        int hour = get_limit_time(25);

                        printf("□□:\n");
                        int min = get_limit_time(59);

                        // 入力された時間を0時からの分にする
                        int time = hour * 60 + min;

                        // 間に合う電車や家を出る時間を表示する
                        int limit_arrival_time = time - TIME_BRTWEEN_STATION_UNIVERSITY;

                        int index_last_train = determin_last_train(limit_arrival_time, commute_holiday_timetable, commute_counter);
                        if (index_last_train == -1)
                        {
                            printf("No train exsist\n");
                            return 1;
                        }

                        // 家を出る時間
                        int leave_time_sunny = week[day_kind].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_SUNNY;
                        int leave_time_rainy = week[day_kind].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_RAINY;

                        // 起床時刻
                        int getup_time_sunny = leave_time_sunny - TIME_PREPARE;
                        int getup_time_rainy = leave_time_rainy - TIME_PREPARE;

                        printf("\n");
                        printf("晴れの日\n");
                        printf("起床時刻: ");
                        print_converted_time(getup_time_sunny);
                        printf("家出る時間: ");
                        print_converted_time(leave_time_sunny);
                        printf("電車の出発時刻 ");
                        print_converted_time(week[day_kind].commute_timetable[index_last_train].depart_time);
                        printf("電車の到着時刻 ");
                        print_converted_time(week[day_kind].commute_timetable[index_last_train].arrival_time);

                        printf("\n");

                        printf("雨の日\n");
                        printf("起床時刻: ");
                        print_converted_time(getup_time_rainy);
                        printf("家出る時間: ");
                        print_converted_time(leave_time_rainy);
                        printf("電車の出発時刻 ");
                        print_converted_time(week[day_kind].commute_timetable[index_last_train].depart_time);
                        printf("電車の到着時刻 ");
                        print_converted_time(week[day_kind].commute_timetable[index_last_train].arrival_time);

                        break;
                    }

                    if (strcmp(s, "2\n") == 0)
                    {
                        int now_minutes = p->tm_hour * 60 + p->tm_min;
                        int first_train_index = determin_first_train(now_minutes, commute_holiday_timetable, commute_counter);
                        if (first_train_index == -1)
                        {
                            printf("No train exsist\n");
                            return 1;
                        }

                        printf("\n");

                        if (first_train_index == commute_counter - 1)
                        {
                            printf("%d本目 %02d:%02d->%02d:%02d\n", 1, week[day_kind].commute_timetable[first_train_index].depart_time / 60, week[day_kind].commute_timetable[first_train_index].depart_time % 60, week[day_kind].commute_timetable[first_train_index].arrival_time / 60, week[day_kind].commute_timetable[first_train_index].arrival_time % 60);
                        }
                        else if (first_train_index == commute_counter - 2)
                        {
                            for (int i = 0; i < 2; i++)
                            {
                                printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, week[day_kind].commute_timetable[first_train_index + i].depart_time / 60, week[day_kind].commute_timetable[first_train_index + i].depart_time % 60, week[day_kind].commute_timetable[first_train_index + i].arrival_time / 60, week[day_kind].commute_timetable[first_train_index + i].arrival_time % 60);
                            }
                        }
                        else
                        {
                            for (int i = 0; i < 3; i++)
                            {
                                printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, week[day_kind].commute_timetable[first_train_index + i].depart_time / 60, week[day_kind].commute_timetable[first_train_index + i].depart_time % 60, week[day_kind].commute_timetable[first_train_index + i].arrival_time / 60, week[day_kind].commute_timetable[first_train_index + i].arrival_time % 60);
                            }
                        }

                        break;
                    }
                }

                break;
            }

            else if (strcmp(s, "return\n") == 0)
            {
                FILE *f_return = fopen("return_holiday_timetable.txt", "r");
                if (f_return == NULL)
                {
                    printf("Counld not open return_holiday_timetaable\n");
                    return 1;
                }

                char line_return[20];
                int counter_return = 0;
                while (fgets(line_return, sizeof(line_return), f_return) != NULL)
                {
                    return_holiday_timetable[counter_return] = convert(line_return);
                    counter_return++;
                }

                fclose(f_return);

                int now_minutes = p->tm_hour * 60 + p->tm_min;
                int first_train_index = determin_first_train(now_minutes, return_holiday_timetable, counter_return);
                if (first_train_index == -1)
                {
                    printf("No train exsist\n");
                    return 1;
                }

                printf("\n");

                if (first_train_index == counter_return - 1)
                {
                    printf("%d本目 %02d:%02d->%02d:%02d\n", 1, week[day_kind].return_timetable[first_train_index].depart_time / 60, week[day_kind].return_timetable[first_train_index].depart_time % 60, week[day_kind].return_timetable[first_train_index].arrival_time / 60, week[day_kind].return_timetable[first_train_index].arrival_time % 60);
                }
                else if (first_train_index == counter_return - 2)
                {
                    for (int i = 0; i < 2; i++)
                    {
                        printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, week[day_kind].return_timetable[first_train_index + i].depart_time / 60, week[day_kind].return_timetable[first_train_index + i].depart_time % 60, week[day_kind].return_timetable[first_train_index + i].arrival_time / 60, week[day_kind].return_timetable[first_train_index + i].arrival_time % 60);
                    }
                }
                else
                {
                    for (int i = 0; i < 3; i++)
                    {
                        printf("%d本目 %02d:%02d->%02d:%02d\n", i + 1, week[day_kind].return_timetable[first_train_index + i].depart_time / 60, week[day_kind].return_timetable[first_train_index + i].depart_time % 60, week[day_kind].return_timetable[first_train_index + i].arrival_time / 60, week[day_kind].return_timetable[first_train_index + i].arrival_time % 60);
                    }
                }
                
                break;
            }
        }
    }
}

// oo:oo->00:00のそれぞれの時刻を０時からの分で表現する
TrainSchedule convert(char *p)
{
    TrainSchedule TS;
    int a, b, c, d;
    sscanf(p, "%d:%d -> %d:%d", &a, &b, &c, &d);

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
        if (day.class_schedule[i].priode.start_time <= now_min && now_min <= day.class_schedule[i].priode.end_time)
        {
            if (i <= 4)
            {
                printf("今: %s %s %s ~%02d:%02d\n", day.class_schedule[i].priode.number, day.class_schedule[i].class_name, day.class_schedule[i].place, day.class_schedule[i].priode.end_time / 60, day.class_schedule[i].priode.end_time % 60);
                printf("次: %s %s %s %02d:%02d~\n", day.class_schedule[i + 1].priode.number, day.class_schedule[i + 1].class_name, day.class_schedule[i + 1].place, day.class_schedule[i + 1].priode.start_time / 60, day.class_schedule[i + 1].priode.start_time % 60);
            }

            else
            {
                printf("今: %s %s %s ~%02d:%02d\n", day.class_schedule[i].priode.number, day.class_schedule[i].class_name, day.class_schedule[i].place, day.class_schedule[i].priode.end_time / 60, day.class_schedule[i].priode.end_time % 60);
                printf("次: 放課後\n");
            }
        }
    }

    for (int i = 0; i < 5; i++)
    {
        if (day.class_schedule[i].priode.end_time < now_min && now_min < day.class_schedule[i + 1].priode.start_time)
        {
            printf("今: %s終わり~%sの休み時間\n", day.class_schedule[i].priode.number, day.class_schedule[i + 1].priode.number);
            printf("次: %s %s %s %02d:%02d~\n", day.class_schedule[i + 1].priode.number, day.class_schedule[i + 1].class_name, day.class_schedule[i + 1].place, day.class_schedule[i + 1].priode.start_time / 60, day.class_schedule[i + 1].priode.start_time % 60);
        }
    }

    if (now_min < day.class_schedule[0].priode.start_time)
    {
        printf("今: 授業前\n");
        printf("次: %s %s %s %02d:%02d~\n", day.class_schedule[0].priode.number, day.class_schedule[0].class_name, day.class_schedule[0].place, day.class_schedule[0].priode.start_time / 60, day.class_schedule[0].priode.start_time % 60);
    }
    else if (now_min > day.class_schedule[5].priode.end_time)
    {
        printf("今: 放課後\n");
    }
}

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
float get_priod(void)
{
    char s[4];
    while (true)
    {
        printf("何限から: ");
        fgets(s, sizeof(s), stdin);
        float n = atof(s);

        while (!(in_n(4, s)))
        {
            fgets(s, sizeof(s), stdin);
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

// リミットに間に合う最後の電車のindex
int determin_last_train(int limit_time, TrainSchedule *timetable, int commute_counter)
{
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
int determin_first_train(int start_time, TrainSchedule *timetable, int counter)
{
    int left = 0;
    int right = counter - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;

        if (mid == 0)
        {
            return 0;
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

// 0~timeまでの整数を受け付ける
int get_limit_time(int time)
{
    while (true)
    {
        char limit_s[4];
        char limit_sub_s[4];
        fgets(limit_sub_s, sizeof(limit_sub_s), stdin);
        strcpy(limit_s, limit_sub_s);

        while (!in_n(4, limit_sub_s))
        {
            fgets(limit_sub_s, sizeof(limit_sub_s), stdin);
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

// 0時からの分を24時間表記で出力する
void print_converted_time(int minutes)
{
    printf("%02d:%02d\n", minutes / 60, minutes % 60);
}