# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g

# Target executables
SERVER = userver
CLIENT = uclient

# Source files
SERVER_SRC = userver.cpp
CLIENT_SRC = uclient.cpp

# Object files
SERVER_OBJ = $(SERVER_SRC:.cpp=.o)
CLIENT_OBJ = $(CLIENT_SRC:.cpp=.o)

# Default target - build both server and client
all: $(SERVER) $(CLIENT)

# Build server
$(SERVER): $(SERVER_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Build client
$(CLIENT): $(CLIENT_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(SERVER) $(CLIENT) *.o

# Run server
run-server: $(SERVER)
	./$(SERVER)

# Run client
run-client: $(CLIENT)
	./$(CLIENT)

# Install (copy to /usr/local/bin)
install: $(SERVER) $(CLIENT)
	sudo cp $(SERVER) /usr/local/bin/
	sudo cp $(CLIENT) /usr/local/bin/

# Uninstall
uninstall:
	sudo rm -f /usr/local/bin/$(SERVER)
	sudo rm -f /usr/local/bin/$(CLIENT)

# Debug build with more verbose output
debug: CXXFLAGS += -DDEBUG -O0
debug: $(SERVER) $(CLIENT)

# Release build with optimization
release: CXXFLAGS += -O2 -DNDEBUG
release: $(SERVER) $(CLIENT)

# Help
help:
	@echo "Available targets:"
	@echo "  all         - Build both server and client (default)"
	@echo "  userver     - Build server only"
	@echo "  uclient     - Build client only"
	@echo "  clean       - Remove build artifacts"
	@echo "  run-server  - Build and run server"
	@echo "  run-client  - Build and run client"
	@echo "  debug       - Build with debug flags"
	@echo "  release     - Build with optimization"
	@echo "  install     - Install to /usr/local/bin"
	@echo "  uninstall   - Remove from /usr/local/bin"
	@echo "  help        - Show this help message"

# Declare phony targets
.PHONY: all clean run-server run-client install uninstall debug release help