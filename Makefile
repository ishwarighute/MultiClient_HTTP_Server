CC = gcc

CFLAGS = -Wall -Wextra -std=c11

LDFLAGS = -lws2_32

TARGET = server.exe

SOURCE = server.c

all:
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

ifeq ($(OS),Windows_NT)
clean:
	if exist "$(TARGET)" del /Q "$(TARGET)"
else
clean:
	rm -f "$(TARGET)"
endif