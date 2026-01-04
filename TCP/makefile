# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g
LDFLAGS = 

# Target executables
SERVER = server
CLIENT = client

# Source files
SERVER_SRC = server.cpp
CLIENT_SRC = client.cpp

# Object files
SERVER_OBJ = $(SERVER_SRC:.cpp=.o)
CLIENT_OBJ = $(CLIENT_SRC:.cpp=.o)

# Default target
all: $(SERVER) $(CLIENT)

# Build server
$(SERVER): $(SERVER_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Build client
$(CLIENT): $(CLIENT_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Build object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(SERVER_OBJ) $(CLIENT_OBJ) $(SERVER) $(CLIENT)

# Install (optional)
install: all
	cp $(SERVER) /usr/local/bin/
	cp $(CLIENT) /usr/local/bin/

# Uninstall (optional)
uninstall:
	rm -f /usr/local/bin/$(SERVER)
	rm -f /usr/local/bin/$(CLIENT)

# Run server
run-server: $(SERVER)
	./$(SERVER)

# Run client
run-client: $(CLIENT)
	./$(CLIENT)

# Debug server
debug-server: $(SERVER)
	gdb ./$(SERVER)

# Debug client
debug-client: $(CLIENT)
	gdb ./$(CLIENT)

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build both server and client (default)"
	@echo "  server       - Build server only"
	@echo "  client       - Build client only"
	@echo "  clean        - Remove build artifacts"
	@echo "  install      - Install executables to /usr/local/bin"
	@echo "  uninstall    - Remove installed executables"
	@echo "  run-server   - Build and run server"
	@echo "  run-client   - Build and run client"
	@echo "  debug-server - Run server with gdb"
	@echo "  debug-client - Run client with gdb"
	@echo "  help         - Show this help message"

# Declare phony targets
.PHONY: all clean install uninstall run-server run-client debug-server debug-client help