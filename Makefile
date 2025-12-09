#makefile pour test_trajet_compose.cpp
#test : Trajet.o TrajetCompose.o TrajetSimple.o test_trajet_compose.o
#	g++ -o test Trajet.o TrajetCompose.o test_trajet_compose.o TrajetSimple.o

catalogue : Trajet.o TrajetCompose.o TrajetSimple.o Catalogue.o test_catalogue.o
	g++ -o catalogue TrajetSimple.o Trajet.o TrajetCompose.o test_catalogue.o Catalogue.o

trajets : Trajet.o TrajetCompose.o TrajetSimple.o main.o Catalogue.o
	g++ -o trajets TrajetSimple.o Trajet.o TrajetCompose.o main.o Catalogue.o

Trajet.o : Trajet.cpp
	g++ -c Trajet.cpp

TrajetCompose.o : TrajetCompose.cpp
	g++ -c TrajetCompose.cpp

TrajetSimple.o : TrajetSimple.cpp
	g++ -c TrajetSimple.cpp

main.o : main.cpp
	g++ -c main.cpp

Catalogue.o : Catalogue.cpp
	g++ -c Catalogue.cpp

test_catalogue.o : test_catalogue.cpp
	g++ -c test_catalogue.cpp