assistant: commute_assistant.c assistant.h input.c input.h class_schedule.c class_schedule.h timetable.c timetable.h
	gcc -Wall -Wextra commute_assistant.c input.c class_schedule.c timetable.c -o assistant -lm
