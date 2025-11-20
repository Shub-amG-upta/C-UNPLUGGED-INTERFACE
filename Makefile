CC = gcc
CFLAGS = -Wall -Wextra -g

OBJS = main.o songs.o linklist.o album.o playlist.o logger.o

run: $(OBJS)
	$(CC) $(CFLAGS) -o run $(OBJS)

main.o: main.c songs.h linklist.h album.h playlist.h logger.h
songs.o: songs.c songs.h
linklist.o: linklist.c linklist.h songs.h
album.o: album.c album.h linklist.h songs.h
playlist.o: playlist.c playlist.h linklist.h songs.h album.h
logger.o: logger.c logger.h

clean:
	rm -f *.o run
