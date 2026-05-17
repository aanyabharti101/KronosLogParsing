CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -pedantic
LIBS = -lboost_date_time

all: ps7

ps7: ps7.cpp
	$(CXX) $(CXXFLAGS) ps7.cpp -o ps7 $(LIBS)

lint:
	cpplint ps7.cpp

clean:
	rm -f ps7 *.o *.rpt
		