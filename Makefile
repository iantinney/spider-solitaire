# Makefile for PA5 (Spider game)
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2

OBJS = Card.o Deck.o Pile.o Board.o tools.o Spider.o main.o

# Default target
all: spider

spider: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

Card.o: Card.cpp Card.hpp tools.hpp
	$(CXX) $(CXXFLAGS) -c Card.cpp

Deck.o: Deck.cpp Deck.hpp Card.hpp tools.hpp
	$(CXX) $(CXXFLAGS) -c Deck.cpp

Pile.o: Pile.cpp Pile.hpp Card.hpp tools.hpp
	$(CXX) $(CXXFLAGS) -c Pile.cpp

Board.o: Board.cpp Board.hpp Pile.hpp Deck.hpp Card.hpp tools.hpp
	$(CXX) $(CXXFLAGS) -c Board.cpp

tools.o: tools.cpp tools.hpp
	$(CXX) $(CXXFLAGS) -c tools.cpp

Spider.o: Spider.cpp Spider.hpp Board.hpp Deck.hpp Pile.hpp Card.hpp tools.hpp
	$(CXX) $(CXXFLAGS) -c Spider.cpp

main.o: main.cpp Spider.hpp Board.hpp Deck.hpp Pile.hpp Card.hpp tools.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f *.o spider

.PHONY: all clean
