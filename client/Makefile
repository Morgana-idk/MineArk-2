CC = gcc
CFLAGS = -Wall -Wextra -O2 -fsanitize=address,undefined -g -O1
LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 
TARGET = client
OBJECTS = client.c ../sharedLibs/World/world.c ../sharedLibs/Memoria/memoria.c ../sharedLibs/Raycast/raycast.c ../sharedLibs/Ambientocclusion/ambient.c ../sharedLibs/Network/network.c ../sharedLibs/Math/math.c

all:$(TARGET)

$(TARGET) : $(OBJECTS)
	 clear && make clean && $(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET) $(LDLIBS) && ./$(TARGET) && rm -f $(TARGET)

clean:
	rm -f $(TARGET)