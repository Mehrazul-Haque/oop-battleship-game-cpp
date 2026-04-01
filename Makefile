CXX = g++
CXXFLAGS = -Wall -g -std=c++11

TARGET = battleship
SOURCES = src/main.cpp src/battleship.cpp
HEADERS = src/battleship.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)