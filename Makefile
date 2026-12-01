CC = gcc
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lpci
TARGET = alicefetch
PREFIX ?= /usr/local/bin

all: $(TARGET)

$(TARGET): main.c sysinfo.c sysinfo.h
	$(CC) $(CFLAGS) main.c sysinfo.c $(LDFLAGS) -o $(TARGET)

install: $(TARGET)
	mkdir -p $(PREFIX)
	install -m 755 $(TARGET) $(PREFIX)/$(TARGET)

clean:
	rm -f $(TARGET)
