CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -pthread

SRC = src/main.c src/integral.c
TARGET = integral

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
