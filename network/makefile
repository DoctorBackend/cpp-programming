printers: main.o computer.o network.o printer.o
	g++ -Wall -g main.o computer.o network.o printer.o -o printers

main.o: main.cpp computer.h network.h printer.h
	g++ -Wall -g -c main.cpp -o main.o

computer.o: computer.cpp computer.h network.h printer.h
	g++ -Wall -g -c computer.cpp -o computer.o

network.o: network.cpp network.h computer.h printer.h
	g++ -Wall -g -c network.cpp -o network.o

printer.o: printer.cpp printer.h network.h
	g++ -Wall -g -c printer.cpp -o printer.o

clean:
	rm -f *.o printers
