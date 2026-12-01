all:
	g++ -g -std=c++11 -o P2 main.cpp scanner.cpp parser.cpp

clean:
	rm -f P2 *.o *.preorder *.postorder
