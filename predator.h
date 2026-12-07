// predator.h — «хищник» (волк, медведь, лиса — подвиды). Наследник Animal.
#pragma once

#include "animal.h"
#include <memory>
#include <string>

class Predator : public Animal {
public:
    static const int MAX_AGE = 20;      // живёт дольше жертвы
    static const int SPECIES_COUNT = 3; // подвиды: 0 Волк, 1 Медведь, 2 Лиса

    Predator(int x, int y, int d, int k, int species = 0);

    void move(int width, int height) override;           // шаг на 2 клетки
    void eat(int wasEaten) override;                      // сытость += число жертв
    void grow() override;                                 // возраст +1
    std::unique_ptr<Animal> reproduce() override;         // детёныш за каждые 2 жертвы
    bool isDead() const override;                         // возраст дошёл до MAX_AGE
    bool isPredator() const override;                     // true

    int getSpecies() const { return species; }
    std::string speciesName() const;

private:
    int species;   // подвид (доп. задание 3)
};
