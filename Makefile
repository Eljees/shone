CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address
RELEASE_FLAGS = -O3 -DNDEBUG -Wall -Wextra
TARGET = shone
SRC = main.c funcs.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

release: $(SRC)
	$(CC) $(RELEASE_FLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
