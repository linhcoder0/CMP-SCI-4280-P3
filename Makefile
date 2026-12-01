all:
	g++ -g -std=c++11 -o P3 main.cpp scanner.cpp parser.cpp staticSemantics.cpp

clean:
	rm -f P3 *.o *.preorder *.postorder
