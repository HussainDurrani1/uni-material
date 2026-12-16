CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pthread -O2
TSAN_CFLAGS = -std=c11 -Wall -Wextra -Werror -pthread -g -O1 -fsanitize=thread

SRCS = main.c crawler.c queue.c visited.c persistence.c http_client.c html_parser.c logger.c
TARGET = crawler

.PHONY: all clean tsan

all: $(TARGET)

$(TARGET): $(SRCS) crawler.h queue.h visited.h persistence.h http_client.h html_parser.h logger.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

tsan: $(SRCS) crawler.h queue.h visited.h persistence.h http_client.h html_parser.h logger.h
	$(CC) $(TSAN_CFLAGS) -o $(TARGET)_tsan $(SRCS)

clean:
	rm -f $(TARGET) $(TARGET)_tsan *.o visited.txt queue.txt *.tmp
