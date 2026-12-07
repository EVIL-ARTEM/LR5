#include "predator.h"
#include "directions.h"

Predator::Predator(int x, int y, int d, int k, int sp) : Animal(x, y, d, k), species(sp) {}

// Шаг на 2 клетки. Сдвиг может быть -2, поэтому сначала % (результат от -(w-1) до w-1),
// потом + width и снова % — так координата всегда попадает в 0..width-1.
void Predator::move(int width, int height) {
    x = ((x + 2 * DX[direction]) % width + width) % width;
    y = ((y + 2 * DY[direction]) % height + height) % height;
    ++stepsCounter;
    if (stepsCounter % k == 0)
        direction = (direction + 1) % 4;
}

// Хищник съел wasEaten жертв — сытость растёт.
void Predator::eat(int wasEaten) { eatCounter += wasEaten; }

void Predator::grow() { ++age; }

// «Хищник, съевший 2 жертвы, размножается»: за каждые 2 съеденные жертвы один детёныш.
// Две жертвы «тратятся», чтобы следующий детёныш потребовал ещё двух.
std::unique_ptr<Animal> Predator::reproduce() {
    if (eatCounter >= 2) {
        eatCounter -= 2;
        return std::make_unique<Predator>(x, y, direction, k, species);
    }
    return nullptr;
}

bool Predator::isDead() const { return age >= MAX_AGE; }

bool Predator::isPredator() const { return true; }

std::string Predator::speciesName() const {
    static const char* NAMES[SPECIES_COUNT] = { "Волк", "Медведь", "Лиса" };
    return NAMES[species % SPECIES_COUNT];
}
