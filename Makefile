CC = gcc

TARGET = main

CFLAGS = -Wall -Wextra -O2 -I./raylib/include
LDFLAGS = -L./raylib/lib -Wl,-rpath,'$$ORIGIN/raylib/lib'
LDLIBS = -lraylib -lm

SOURCES = main.c clay_renderer_raylib.c tinyfiledialogs/tinyfiledialogs.c pdi/pdi.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean debug

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += -g -O0
debug: clean $(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: run

run: $(TARGET)
	./$(TARGET)
