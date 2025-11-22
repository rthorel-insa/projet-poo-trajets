#makefile pour test_trajet_compose.cpp
#test : Trajet.o TrajetCompose.o TrajetSimple.o test_trajet_compose.o
#	g++ -o test Trajet.o TrajetCompose.o test_trajet_compose.o TrajetSimple.o

test : Trajet.o TrajetCompose.o TrajetSimple.o test_catalogue.o Catalogue.o
	g++ -o test TrajetSimple.o Trajet.o TrajetCompose.o test_catalogue.o Catalogue.o

Trajet.o : Trajet.cpp
	g++ -c Trajet.cpp

TrajetCompose.o : TrajetCompose.cpp
	g++ -c TrajetCompose.cpp

TrajetSimple.o : TrajetSimple.cpp
	g++ -c TrajetSimple.cpp

test_catalogue.o : test_catalogue.cpp
	g++ -c test_catalogue.cpp

Catalogue.o : Catalogue.cpp
	g++ -c Catalogue.cpp