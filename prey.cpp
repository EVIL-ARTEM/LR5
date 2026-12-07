#include "prey.h"
#include "directions.h"

Prey::Prey(int x, int y, int d, int k) : Animal(x, y, d, k) {}

// Шаг на 1 клетку в направлении direction. Край поля «склеен»:
// (x + шаг + width) % width возвращает координату в диапазон 0..width-1.
// После шага: раз в k ходов поворот по часовой стрелке (0→1→2→3→0).
void Prey::move(int width, int height) {
    x = (x + DX[direction] + width) % width;
    y = (y + DY[direction] + height) % height;
    ++stepsCounter;
    if (stepsCounter % k == 0)
        direction = (direction + 1) % 4;
}

// Жертва никого не ест. Метод обязан быть, потому что в Animal он чисто виртуальный.
void Prey::eat(int) {}

void Prey::grow() { ++age; }

// Жертва размножается дважды за жизнь: в 5 и в 10 лет.
// Детёныш появляется в той же клетке, с тем же направлением и k, возраст 0.
std::unique_ptr<Animal> Prey::reproduce() {
    if (age == 5 || age == 10)
        return std::make_unique<Prey>(x, y, direction, k);
    return nullptr;
}

bool Prey::isDead() const { return age >= MAX_AGE; }

bool Prey::isPredator() const { return false; }
