CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
LDFLAGS = -lcryptopp

TARGET = cipher
SRCS = cipher.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o *.bin *.hex 
