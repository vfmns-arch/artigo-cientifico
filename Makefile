CC = gcc
CFLAGS = -Wall -Wextra -O2
LDLIBS = -pthread

TARGET = src
SOURCE = src.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) $(LDLIBS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) results.txt
