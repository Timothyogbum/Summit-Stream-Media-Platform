testobjects = test.o View.o TestControl.o Tester.o SummitStream.o Talk.o Player.o Search.o

all: final


final: $(testobjects)
	g++ -o final $(testobjects)

test.o: test.cc 
	g++ -c test.cc

Tester.o: Tester.cc Tester.h
	g++ -c Tester.cc

TestControl.o: TestControl.cc TestControl.h
	g++ -c TestControl.cc

View.o: View.h View.cc List.h
	g++ -c View.cc

Controller.o: Controller.h Controller.cc List.h
	g++ -c Controller.cc


SummitStream.o: SummitStream.h SummitStream.cc List.h
	g++ -c SummitStream.cc

Talk.o: Talk.cc Talk.h
	g++ -c Talk.cc
	
Player.o: Player.cc Player.h
	g++ -c Player.cc


Search.o: Search.cc Search.h
	g++ -c Search.cc

clean:
	rm -f final *.o	