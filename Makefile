CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET  = students
SRCS    = main.cpp Student.cpp FileManager.cpp
OBJS    = $(SRCS:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) students.txt
