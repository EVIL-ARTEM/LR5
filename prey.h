// prey.h — «жертва» (например, заяц). Наследник Animal.
#pragma once

#include "animal.h"
#include <memory>

class Prey : public Animal {
public:
    static const int MAX_AGE = 10;   // в этом возрасте жертва умирает

    Prey(int x, int y, int d, int k);

    void move(int width, int height) override;           // шаг на 1 клетку
    void eat(int wasEaten) override;                      // жертва не ест
    void grow() override;                                 // возраст +1
    std::unique_ptr<Animal> reproduce() override;         // детёныш в 5 и 10 лет
    bool isDead() const override;                         // возраст дошёл до MAX_AGE
    bool isPredator() const override;                     // false
};
