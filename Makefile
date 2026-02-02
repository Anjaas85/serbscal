izvrsni: parser.tab.o lex.yy.o izrazi.o naredba.o
	g++ -Wall -o $@ $^
lex.yy.o: lex.yy.c parser.tab.hpp izrazi.hpp naredba.hpp
	g++ -Wall -c $<
lex.yy.c: lexer.lex
	flex $<
parser.tab.o: parser.tab.cpp parser.tab.hpp izrazi.hpp naredba.hpp
	g++ -Wall -c $<
parser.tab.cpp parser.tab.hpp: parser.ypp
	bison -dv $<
izrazi.o: izrazi.cpp izrazi.hpp
	g++ -Wall -c $<
naredba.o: naredba.cpp naredba.hpp izrazi.hpp
	g++ -Wall -c $<
.PHONY: clean

clean: 
	rm -f *.o parser.tab* parser.output izvrsni lex.yy*
