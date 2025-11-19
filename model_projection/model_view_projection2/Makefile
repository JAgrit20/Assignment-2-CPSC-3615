CC=g++
CFLAGS=-Iinclude -std=c++11 -g
LIBS=-lglut -lGLEW -lGL -lGLU

# Default target executed when no arguments are given to make.
default_target: a3

.PHONY : default_target clean

a3: a3.o InitShader.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

a3.o: a3.cc
	$(CC) $(CFLAGS) -c $^

a1: a1.o InitShader.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

a1.o: a1.cc
	$(CC) $(CFLAGS) -c $^

InitShader.o: common/InitShader.cc
	$(CC) $(CFLAGS) -c $^

clean:
	rm -f a3 a1 *~ *.o
