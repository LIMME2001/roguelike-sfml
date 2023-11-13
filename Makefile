CC=g++
CCFLAGS=-std=c++17 -Wall -Wextra
LDFLAGS=-lsfml-window -lsfml-graphics -lsfml-system
OBJS=

game: $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS)

%.o: %.cc %.h
	$(CC) $(CCFLAGS) -c $<

clean :
	rm *.o
