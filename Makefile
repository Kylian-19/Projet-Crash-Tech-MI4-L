all: crashTech

main.o : main.c year_data.h age_data.h crash_data.h
	gcc -Wall -Wextra -o main.o -c main.c

year_data.o : year_data.c year_data.h
	gcc -Wall -Wextra -o year_data.o -c year_data.c

age_data.o : age_data.c age_data.h
	gcc -Wall -Wextra -o age_data.o -c age_data.c

crash_data.o : crash_data.c crash_data.h
	gcc -Wall -Wextra -o crash_data.o -c crash_data.c

crashTech : main.o year_data.o age_data.o crash_data.o
	gcc main.o year_data.o age_data.o crash_data.o -o crashTech

clean :
	rm -f crashTech
	rm -f *.o
