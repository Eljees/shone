CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address
TARGET = shone
SRC = main.c funcs.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
