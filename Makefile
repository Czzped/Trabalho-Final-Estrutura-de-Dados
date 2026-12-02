CC = gcc
CFLAGS = -Wall -Wextra -g

TARGET = campeonato
SRCS = main.c team.c teamlist.c match.c matchlist.c
OBJS = $(SRCS:.c=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c team.h teamlist.h match.h matchlist.h
team.o: team.c team.h
teamlist.o: teamlist.c teamlist.h team.h
match.o: match.c match.h
matchlist.o: matchlist.c matchlist.h match.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) classificacao.csv
