CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic -O2
TARGET = server_task
SOURCES = src/main.cpp src/application.cpp src/server.cpp src/epoll_handler.cpp src/command_handler.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)

install: $(TARGET)
	install -d /usr/local/bin
	install -m 755 $(TARGET) /usr/local/bin/
	install -d /etc/server_task
	install -m 644 server_task.service /etc/systemd/system/
	systemctl daemon-reload

uninstall:
	rm -f /usr/local/bin/$(TARGET)
	rm -f /etc/systemd/system/async-server.service
	systemctl daemon-reload
