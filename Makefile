# Сборка: make        Запуск примеров: make run
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRC = main.cpp world.cpp prey.cpp predator.cpp animal_factory.cpp

predprey: $(SRC) *.h
	$(CXX) $(CXXFLAGS) $(SRC) -o predprey

run: predprey
	./predprey example1.txt output1.txt
	./predprey example2.txt output2.txt

clean:
	rm -f predprey output*.txt random_input.txt

