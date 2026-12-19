plsmake is essentially a command that can generate makefiles through simple shell commands

in a cwd, if you write:
plsmake
it generates a template makefile. no questions asked. this is useless though, because you still need to
modify the names of the files in the makefile

so instead you need to write:
```bash
plsmake [args1], [args2],...,[argsN] where N is the number of files
```
let's say your directory is:
repo
|
--main.c
--funcs.c

main.c will be [args1] and funcs.c will be [args2]
if you have more files you add them on

now remember what a Makefile looks like:
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address
TARGET = [TARGET]
SRC = main.c funcs.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

we can set up an "as" delimiter that works like this
plsmake main.c funcs.c as main
then the Makefile will become:
CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address
TARGET = main /* this is the part after as */
SRC = main.c funcs.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
```
now we should modify CFLAGS
here CFLAGS is very cautious. it gives us all the messages so the final command is:
```bash
gcc -Wall -Wextra -g -fsanitize=address main.c funcs.c -o main
```

let's make a FLAG
so let's add a new delimiter called "with"
this is how the command looks if you want to use the cautious default:
plsmake main.c as main
to make:
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address
TARGET = main /* this is the part after as */
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
```
let's say you want a very fast one without flags. you can do:
plsmake main.c funcs.c with fast as main
to get:
```makefile
CC = gcc
CFLAGS = -O2
TARGET = main /* this is the part after as */
SRC = main.c funcs.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
```
which gives:
```bash
gcc -O2 main.c -o main
```
so the full plsmake is:
```bash
plsmake [args1] [args2] with [flag1] [flag2] as [outputfile]
```
edge cases:
if someone doesn't write source files, it raises an error asking for files

if someone doesn't write with, it gives a default -Wall.. compiler command

if someone doesn't write output binary it should auto compile to main

if someone writes as before with or repeats as it should return error

everything after output file should be ignored and the shell should print a warning saying everything after 
outputfile will be ignored before letting the user decide

if someone writes with fast with debug raise a warning saying:
"Warning, cannot pair flags. Use a predefined one. To know predefined flags, use plsmake flagch"

ok finalized flags:
plsmake main.c with **safe** as main
safe: 
```bash 
gcc -Wall -Wextra -g -fsanitize=address
```

fast:
```bash
gcc -O2
```

fastdebug:
```bash
gcc -O2 -g
```

release:
```bash
gcc -O3 -DNDEBUG
```
