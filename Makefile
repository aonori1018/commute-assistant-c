assistant: commute_assistant.c assistant.h input.c input.h class_schedule.c class_schedule.h timetable.c timetable.h
	gcc -Wall -Wextra -Werror commute_assistant.c input.c class_schedule.c timetable.c -o assistant -lm

.PHONY: test
test: test_class_schedule test_timetable
	./test_class_schedule && ./test_timetable

test_class_schedule: test_class_schedule.c assistant.h class_schedule.c class_schedule.h
	gcc -Wall -Wextra test_class_schedule.c class_schedule.c -o test_class_schedule -lm

test_timetable: test_timetable.c assistant.h timetable.c timetable.h
	gcc -g -fsanitize=address -Wall -Wextra test_timetable.c timetable.c -o test_timetable -lm