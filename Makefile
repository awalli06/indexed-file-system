#compile and link both the C files to create executable named filesystem
all:
	gcc -Wall -Wextra main.c fs_indexed.c -o filesystem

#run the executable
run: all
	./filesystem

#remove the executable
clean:
	rm -f filesystem