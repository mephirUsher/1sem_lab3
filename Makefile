TARGET = lab3
PREFIX = /usr/local/bin
TEST = tests/test
.PHONY:	all clean install uninstall run test

all: $(TARGET)

clean:
	rm -f $(TARGET) $(TEST) *.o

main.o: main.c queue.h sort.h inout.h
	gcc -c -o main.o main.c

queue.o: queue.c queue.h
	gcc -c -o queue.o queue.c

sort.o: sort.c sort.h queue.h
	gcc -c -o sort.o sort.c

inout.o: inout.c inout.h queue.h
	gcc -c -o inout.o inout.c

$(TARGET): main.o sort.o queue.o inout.o
	gcc -o $(TARGET) main.o sort.o queue.o inout.o

run: $(TARGET)
	./$(TARGET)

test.o: $(TEST).c queue.h sort.h inout.h
	gcc -I. -c -o test.o $(TEST).c

$(TEST): test.o queue.o sort.o inout.o
	gcc -o $(TEST) test.o queue.o sort.o inout.o

test: $(TEST)
	./$(TEST) 
	python3 tests/graph.py

install: $(TARGET)
	install $(TARGET) $(PREFIX)

uninstall:
	rm -f $(PREFIX)/$(TARGET)












