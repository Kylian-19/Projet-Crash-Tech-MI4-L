all: crashTech

main.o : Code/main.c Code/YEAR_DATA/year_data.h Code/AGE_DATA/age_data.h Code/CRASH_DATA/crash_data.h
	gcc -Wall -Wextra -I Code/YEAR_DATA -I Code/AGE_DATA -I Code/CRASH_DATA -o main.o -c Code/main.c

year_data.o : Code/YEAR_DATA/year_data.c Code/YEAR_DATA/year_data.h
	gcc -Wall -Wextra -o year_data.o -c Code/YEAR_DATA/year_data.c

age_data.o : Code/AGE_DATA/age_data.c Code/AGE_DATA/age_data.h
	gcc -Wall -Wextra -o age_data.o -c Code/AGE_DATA/age_data.c

crash_data.o : Code/CRASH_DATA/crash_data.c Code/CRASH_DATA/crash_data.h
	gcc -Wall -Wextra -o crash_data.o -c Code/CRASH_DATA/crash_data.c

crashTech : main.o year_data.o age_data.o crash_data.o
	gcc main.o year_data.o age_data.o crash_data.o -o crashTech

clean :
	rm -f crashTech
	rm -f *.o
