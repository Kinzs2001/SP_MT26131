CC = gcc
CFLAGS = -O2 -Wall -pthread
TARGET = primecount
SRC = primecount.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) -lm

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean