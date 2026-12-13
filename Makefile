CXX = g++
CXXFLAGS ?= -O2
PREFIX ?= /usr/local

TARGET = lsstats
SRC = src/main.cpp
HEADERS = $(wildcard src/*.hpp)

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++20 -pthread $(SRC) $(LDFLAGS) -o $(TARGET)

install: $(TARGET)
	install -Dm755 $(TARGET) $(DESTDIR)$(PREFIX)/bin/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all install uninstall clean