TARGET = lab3o
TEST = tests/benchmark
.PHONY:	all run 

all: $(TARGET)

main.o: main.c 
	gcc -c -o main.o main.c

queue.o: queue.c 
	gcc -c -o queue.o queue.c

sort.o: sort.c
	gcc -c -o sort.o sort.c

inout.o: inout.c
	gcc -c -o inout.o inout.c

$(TARGET): main.o sort.o queue.o inout.o
	gcc -o $(TARGET) main.o sort.o queue.o inout.o

run: $(TARGET)
	./$(TARGET)


















