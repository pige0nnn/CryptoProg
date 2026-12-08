CXX = g++

CXXFLAGS = -std=c++17 -O2 -Wall
LDFLAGS = -lcryptopp

all: encrypt decrypt

encrypt: encrypt.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

decrypt: decrypt.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f encrypt decrypt *.o
