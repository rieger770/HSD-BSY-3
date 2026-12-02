CC      = gcc
CFLAGS  = -std=c11 -g -Wall -Wextra -pedantic
TARGET  = findfile
OBJS    = main.o findfile.o

# default target: build the program
all: $(TARGET)

# link object files to the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# compile each .c file; rebuild if the header changes
%.o: %.c findfile.h
	$(CC) $(CFLAGS) -c $< -o $@

# build and run the tests, output also saved to testoutput.txt
test: $(TARGET)
	./$(TARGET) 2>&1 | tee testoutput.txt

# remove generated files
clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all test clean
