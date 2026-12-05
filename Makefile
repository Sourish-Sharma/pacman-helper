CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
ALPM_CFLAGS = $(shell pkg-config --cflags libalpm)
ALPM_LIBS = $(shell pkg-config --libs libalpm)
TARGET = pax
SOURCES = main.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(ALPM_CFLAGS) -o $@ $(SOURCES) $(ALPM_LIBS)

clean:
	rm -f $(TARGET)
