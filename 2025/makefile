CC = clang
OBJECTS = test.o


test: main.exe
	main.exe test.txt

run: main.exe
	main.exe input.txt

main.exe: $(OBJECTS)
	$(CC) -o main.exe $(OBJECTS)

test.o: test.cc
	$(CC) -c test.cc
