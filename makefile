CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = chess
SRCS = main.cpp Board.cpp Game.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)