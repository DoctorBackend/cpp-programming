chess: ChessMain.o ChessGame.o pieces.o
	g++ -Wall -g ChessMain.o ChessGame.o pieces.o -o chess

ChessMain.o: ChessMain.cpp ChessGame.h pieces.h
	g++ -Wall -g -c ChessMain.cpp -o ChessMain.o

ChessGame.o: ChessGame.cpp ChessGame.h pieces.h
	g++ -Wall -g -c ChessGame.cpp -o ChessGame.o

pieces.o: pieces.cpp pieces.h
	g++ -Wall -g -c pieces.cpp -o pieces.o

clean:
	rm -f *.o chess