#Essai de makefile pour test_trajet_compose.cpp

test : Trajet.o TrajetCompose.o TrajetSimple.o test_trajet_compose.o
	g++ -o test Trajet.o TrajetCompose.o test_trajet_compose.o TrajetSimple.o

Trajet.o : Trajet.cpp
	g++ -c Trajet.cpp

TrajetCompose.o : TrajetCompose.cpp
	g++ -c TrajetCompose.cpp

test_trajet_compose.o : test_trajet_compose.cpp
	g++ -c test_trajet_compose.cpp

TrajetSimple.o : TrajetSimple.cpp
	g++ -c TrajetSimple.cpp