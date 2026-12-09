#include <stdio.h>
#include <time.h>
#include <math.h>

typedef struct 
{
    int depart_time;
    int arrival_time;
}
TrainSchedule;

typedef struct
{
    float number;
    int start_time;
    int end_time;
}
Priode;

typedef struct
{
    Priode priode;
    char *class_name;
    char *place;
}
Class;

typedef struct
{
    char *day_name;
    Class *class_schedule;
    TrainSchedule *commute_timetable;
    TrainSchedule *return_timetable;
}
Day;

void print_class_schedule(Class class_schedule[5]);
int determin_last_train(int limit_time);

int main(void)
{
    time_t now = time(NULL);
    struct tm *p = localtime(&now);

    #define TIME_PREPARE 90
    #define TIME_BETWEEN_HOME_STATION_SUNNY 15
    #define TIME_BETWEEN_HOME_STATION_RAINY 35
    #define TIME_BRTWEEN_STATION_UNIVERSITY 15

// 乗り換えなしの列車。0時からの分。24時を過ぎた時刻は 1440 以上

// 行き（七里 -> 運河）平日ダイヤ
TrainSchedule commute_weekday_timetable[] =
{
};

// 行き（七里 -> 運河）土休日ダイヤ
TrainSchedule commute_holiday_timetable[] =
{
};

// 帰り（運河 -> 七里）平日ダイヤ
TrainSchedule return_weekday_timetable[] =
{
};

// 帰り（運河 -> 七里）土休日ダイヤ
TrainSchedule return_holiday_timetable[] =
{
};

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

    // 一限 8:50 -> 10:20
    first_priode.number = 1;
    first_priode.start_time = 530;
    first_priode.end_time = 620;

    // 一限前半 8:50 -> 9:30
    frist_earlyhalf_priode.number = 1;
    frist_earlyhalf_priode.start_time = 530;
    frist_earlyhalf_priode.end_time = 570;

    // 一限後半 9:40 -> 10:20
    first_latehalf_priode.number = 1;
    first_latehalf_priode.start_time = 580;
    first_latehalf_priode.end_time = 620;

    // 二限 10:30 -> 12:00
    second_priode.number = 2;
    second_priode.start_time = 630;
    second_priode.end_time = 720;

    // 二限前半 10:30 -> 11:10
    second_earlyhalf_priode.number = 2;
    second_earlyhalf_priode.start_time = 630;
    second_earlyhalf_priode.end_time = 670;

    // 二限後半 11:20 -> 12:00
    second_latehalf_priode.number = 2;
    second_latehalf_priode.start_time = 680;
    second_latehalf_priode.end_time = 720;
    
    // 昼 12:10 -> 12:50
    lunch_priode.number = 2.5;
    lunch_priode.start_time = 730;
    lunch_priode.end_time = 770;
    
    // 三限 13:00 -> 14:30
    third_priode.number = 3;
    third_priode.start_time = 780;
    third_priode.end_time = 870;

    // 三限前半 13:00 -> 13:40
    third_earlyhalf_priode.number = 3;
    third_earlyhalf_priode.start_time = 780;
    third_earlyhalf_priode.end_time = 820;

    // 三限後半 13:50 -> 14:30
    third_latehalf_priode.number = 3;
    third_latehalf_priode.start_time = 830;
    third_latehalf_priode.end_time = 870;

    
    // 四限 14:40 -> 16:10
    fourth_priode.number = 4;
    fourth_priode.start_time = 880;
    fourth_priode.end_time = 970;

    // 四限前半 14:40 -> 15:20
    fourth_earlyhalf_priode.number = 4;
    fourth_earlyhalf_priode.start_time = 880;
    fourth_earlyhalf_priode.end_time = 920;

    // 四限後半 15:30 -> 16:10
    fourth_latehalf_priode.number = 4;
    fourth_latehalf_priode.start_time = 930;
    fourth_latehalf_priode.end_time = 970;
    
    // 五限 16:20 -> 17:50
    fifth_priode.number = 5;
    fifth_priode.start_time = 980;
    fifth_priode.end_time = 1070;

    // 五限前半 16:20 -> 17:00
    fifth_earlyhalf_priode.number = 5;
    fifth_earlyhalf_priode.start_time = 980;
    fifth_earlyhalf_priode.end_time = 1020;

    // 五限後半 17:10 -> 17:50
    fifth_latehalf_priode.number = 5;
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
    // 平日
    if (1 <= day_kind && day_kind <= 5)
    {
        // 今日の時間割を表示する
        print_class_schedule(week[day_kind].class_schedule);
        float n;
        printf("何限から: ");
        scanf("%f", &n);

        //class_schedule[index]がn限を指すようにindexを設定する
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
        int index_last_train = determin_last_train(limit_arrival_time);

        // 家を出る時間
        int leave_time_sunny = week[day_kind].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_SUNNY;
        int leave_time_rainy = week[day_kind].commute_timetable[index_last_train].depart_time - TIME_BETWEEN_HOME_STATION_RAINY;

        // 起きる時間
        int getup_time_sunny = leave_time_sunny - TIME_PREPARE;
        int getup_time_rainy = leave_time_rainy - TIME_PREPARE; 
    }
    
    //休日
    else
    {
        int hour;
        int min;
        printf("今日は学校休み\n");
        printf("\n");
        printf("○○時□□分までにつく \n");
        printf("○○: ");
        scanf("%d", &hour);
        printf("□□: ");
        scanf("%d", &min);

        // 入力された時間を0時からの分にする
        int time = hour * 60 + min;

        // 間に合う電車や家を出る時間を表示する
    }
}

void print_class_schedule(Class class_schedule[5])
{
    
}