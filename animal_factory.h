// animal_factory.h — паттерн «Фабрика».
// Весь код, которому нужен новый зверь, просит его у фабрики и получает
// указатель на базовый класс Animal, не зная про Prey и Predator.
#pragma once

#include "animal.h"
#include <memory>

enum class AnimalType { Prey, Predator };

class AnimalFactory {
public:
    // Создаёт зверя нужного типа. species нужен только хищнику (подвид 0..2).
    static std::unique_ptr<Animal> create(AnimalType type, int x, int y, int d, int k, int species = 0);
};
