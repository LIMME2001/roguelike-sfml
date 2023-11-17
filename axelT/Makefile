CC=g++
CCFLAGS=-std=c++17 -Wall -Wextra
LDFLAGS=-lsfml-window -lsfml-graphics -lsfml-system

SRCS := move.cc omegatroll.cc drawtime.cc

outs := $(patsubst %.cc,%,$(SRCS))

all: $(outs)
	
drawtime: drawtime.cc
	$(CC) $(CCFLAGS) $< -o $@ $(LDFLAGS)

move: move.cc
	$(CC) $(CCFLAGS) $< -o $@ $(LDFLAGS)

omegatroll: omegatroll.cc
	$(CC) $(CCFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(outs)

