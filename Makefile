CC = gcc
CFLAGS = -fdiagnostics-color=always
LDLIBS = $(shell pkg-config --cflags --libs sdl2)

out: main.c
	$(CC) $(CFLAGS) main.c -o $@ $(LDLIBS)
clean:
	rm out
run:
	$(CC) $(CFLAGS) main.c -o out $(LDLIBS)
	./out
