CXX = g++
CXXFLAGS ?= -O2
PREFIX ?= /usr/local
MANDIR ?= $(PREFIX)/share/man

TARGET = lsstats
SRC = src/main.cpp
HEADERS = $(wildcard src/*.hpp)

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++20 -pthread $(SRC) $(LDFLAGS) -o $(TARGET)

install: $(TARGET)
	install -Dm755 $(TARGET) $(DESTDIR)$(PREFIX)/bin/$(TARGET)
	install -Dm644 man/lsstats.1 $(DESTDIR)$(MANDIR)/man1/lsstats.1

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/$(TARGET)
	rm -f $(DESTDIR)$(MANDIR)/man1/lsstats.1

clean:
	rm -f $(TARGET)

.PHONY: all install uninstall clean