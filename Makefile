CC = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJETS = main.o csv.o annees.o ages.o avl.o crash.o

crashTech: $(OBJETS)
	$(CC) $(CFLAGS) -o crashTech $(OBJETS)

main.o: main.c annees.h ages.h crash.h
	$(CC) $(CFLAGS) -c main.c

csv.o: csv.c csv.h
	$(CC) $(CFLAGS) -c csv.c

annees.o: annees.c annees.h csv.h
	$(CC) $(CFLAGS) -c annees.c

ages.o: ages.c ages.h csv.h
	$(CC) $(CFLAGS) -c ages.c

avl.o: avl.c avl.h csv.h
	$(CC) $(CFLAGS) -c avl.c

crash.o: crash.c crash.h avl.h csv.h
	$(CC) $(CFLAGS) -c crash.c

clean:
	rm -f *.o crashTech
