CC := cc
TARGET := clox
CPPFLAGS := -Iinclude
CFLAGS := -std=c11 -Wall -Wextra -g

SOURCES := $(wildcard src/*.c)
OBJECTS := $(SOURCES:.c=.o)
DEPS := $(OBJECTS:.o=.d)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

src/%.o: src/%.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

.PHONY: run clean

clean:
	rm -f $(TARGET) $(OBJECTS) $(DEPS)

run: $(TARGET)
	./$(TARGET)
