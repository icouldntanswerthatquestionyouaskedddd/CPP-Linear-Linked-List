CC = gcc
CPPFLAGS = -std=c++11 -Wall -g

app: app.o EngineerList.o Engineer.o
	g++ -o app app.o EngineerList.o Engineer.o

app.o: EngineerList.h Engineer.h

EngineerList.o: EngineerList.h Engineer.h

Engineer.o: Engineer.h EngineerList.h

.PHONY: clean

clean:
	rm -f *.o
	rm -f app
