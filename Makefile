CC = gcc
CFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 

rayCast: main.c
	$(CC) main.c -o $@ $(CFLAGS)
clean:
	rm rayCast 
run:
	$(CC) main.c -o rayCast $(CFLAGS)
	./rayCast
