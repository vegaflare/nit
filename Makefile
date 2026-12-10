
CC = gcc

CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lcrypto

TARGET = out/nit

SOURCES = main.c nit.c nit-idx.c init.c common-funcs.c nit-options/nit-add.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p out
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

rebuild: clean all

.PHONY: all clean rebuild