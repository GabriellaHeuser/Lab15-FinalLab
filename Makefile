CC=gcc
CFLAGS=-c -Wall -g 
LDFLAGS= -pthread
SOURCES= server.c client.c
OBJECTS=$(SOURCES:.c=.o)
SERVER_OBJECTS= server.o
CLIENT_OBJECTS= client.o
EXECUTABLES= server client

all: $(SOURCES) $(EXECUTABLES)

# pull in dependency info for *existing* .o files
-include $(OBJECTS:.o=.d)

server: $(SERVER_OBJECTS)
	$(CC) $(SERVER_OBJECTS) $(LDFLAGS) -o $@

client: $(CLIENT_OBJECTS)
	$(CC) $(CLIENT_OBJECTS) $(LDFLAGS) -o $@

.c.o:
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(EXECUTABLES) *.d