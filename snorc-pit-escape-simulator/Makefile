CXX = g++
CXXFLAGS = -std=c++11 -Wall
OBJS = main.o Escape.o Pit.o Position.o Participant.o Hero.o Snorc.o Ninja.o MoveBehaviour.o random.o

a5: $(OBJS)
	$(CXX) $(CXXFLAGS) -o a5 $(OBJS)

main.o: main.cc Escape.h List.h Participant.h Hero.h Pit.h MoveBehaviour.h defs.h
	$(CXX) $(CXXFLAGS) -c main.cc

Escape.o: Escape.cc Escape.h List.h Participant.h Hero.h Pit.h Snorc.h Ninja.h MoveBehaviour.h defs.h
	$(CXX) $(CXXFLAGS) -c Escape.cc

Pit.o: Pit.cc Pit.h Position.h Escape.h List.h Participant.h Hero.h MoveBehaviour.h defs.h
	$(CXX) $(CXXFLAGS) -c Pit.cc

Position.o: Position.cc Position.h defs.h
	$(CXX) $(CXXFLAGS) -c Position.cc

Participant.o: Participant.cc Participant.h Position.h Pit.h MoveBehaviour.h defs.h
	$(CXX) $(CXXFLAGS) -c Participant.cc

Hero.o: Hero.cc Hero.h Participant.h MoveBehaviour.h defs.h
	$(CXX) $(CXXFLAGS) -c Hero.cc

Snorc.o: Snorc.cc Snorc.h Participant.h MoveBehaviour.h
	$(CXX) $(CXXFLAGS) -c Snorc.cc

Ninja.o: Ninja.cc Ninja.h Participant.h Escape.h List.h Hero.h Pit.h MoveBehaviour.h defs.h
	$(CXX) $(CXXFLAGS) -c Ninja.cc

MoveBehaviour.o: MoveBehaviour.cc MoveBehaviour.h Pit.h Position.h defs.h
	$(CXX) $(CXXFLAGS) -c MoveBehaviour.cc

random.o: random.cc
	$(CXX) $(CXXFLAGS) -c random.cc

clean:
	rm -f $(OBJS) a5
