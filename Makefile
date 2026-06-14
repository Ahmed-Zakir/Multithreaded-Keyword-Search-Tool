CC = gcc
CFLAGS = -Wall -pthread
TARGET = ksearch

all:
	$(CC) $(CFLAGS) main.c -o $(TARGET)

clean:
	rm -f $(TARGET)
