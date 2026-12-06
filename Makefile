CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

SRCS = main.c salles.c reservations.c facturation.c statistiques.c utils.c
OBJS = $(SRCS:.c=.o)
TARGET = gestion_reservations

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
