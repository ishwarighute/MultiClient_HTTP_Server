CC = gcc

CFLAGS = -Wall -Wextra -std=c11

LDFLAGS = -lws2_32

TARGET = server.exe

SOURCE = server.c

all:
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	del $(TARGET)