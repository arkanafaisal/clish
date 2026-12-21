# gcc -Wall -Wextra -Isrc/rod -Isrc/bait -Isrc/biome -Isrc/catch -Isrc/user -Isrc/save -Isrc/calculate -Isrc/inventory -Isrc/sprite -Isrc/render -Isrc/command main.c src/rod/rod.c src/bait/bait.c src/biome/biome.c src/catch/catch.c src/user/user.c src/save/save.c src/calculate/calculate.c src/inventory/inventory.c src/sprite/sprite.c src/render/render.c src/command/command.c -o main.exe

CC = gcc
CFLAGS = -Wall -Wextra -Isrc/rod -Isrc/bait -Isrc/biome -Isrc/catch -Isrc/user -Isrc/save -Isrc/calculate -Isrc/inventory -Isrc/sprite -Isrc/render -Isrc/command
SRC = main.c src/rod/rod.c src/bait/bait.c src/biome/biome.c src/catch/catch.c src/user/user.c src/save/save.c src/calculate/calculate.c src/inventory/inventory.c src/sprite/sprite.c src/render/render.c src/command/command.c
OUT = main.exe

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run: all
	./$(OUT)

clean:
	rm -f $(OUT)

