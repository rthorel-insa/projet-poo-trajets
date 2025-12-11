#makefile pour test_trajet_compose.cpp
#test : Trajet.o TrajetCompose.o TrajetSimple.o test_trajet_compose.o
#	g++ -o test Trajet.o TrajetCompose.o test_trajet_compose.o TrajetSimple.o

# Default target: build main executable
all: trajets

catalogue : Trajet.o TrajetCompose.o TrajetSimple.o Catalogue.o test_catalogue.o
	g++ -o catalogue TrajetSimple.o Trajet.o TrajetCompose.o test_catalogue.o Catalogue.o -ansi -pedantic -Wall -std=c++11

trajets : Trajet.o TrajetCompose.o TrajetSimple.o main.o Catalogue.o
	g++ -o trajets TrajetSimple.o Trajet.o TrajetCompose.o main.o Catalogue.o -ansi -pedantic -Wall -std=c++11

Trajet.o : Trajet.cpp
	g++ -c Trajet.cpp -ansi -pedantic -Wall -std=c++11

TrajetCompose.o : TrajetCompose.cpp
	g++ -c TrajetCompose.cpp -ansi -pedantic -Wall -std=c++11

TrajetSimple.o : TrajetSimple.cpp
	g++ -c TrajetSimple.cpp -ansi -pedantic -Wall -std=c++11

main.o : main.cpp
	g++ -c main.cpp -ansi -pedantic -Wall -std=c++11

Catalogue.o : Catalogue.cpp
	g++ -c Catalogue.cpp -ansi -pedantic -Wall -std=c++11

test_catalogue.o : test_catalogue.cpp
	g++ -c test_catalogue.cpp -ansi -pedantic -Wall -std=c++11

# Valgrind target for memory leak detection (Linux)
valgrind: trajets
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./trajets

# Clean target (Linux)
clean:
	rm -f *.o trajets catalogue

# Clean target (Windows PowerShell)
clean-win:
	del *.o *.exe trajets catalogue 2>nul || echo Clean complete

.PHONY: all catalogue trajets valgrind clean clean-win