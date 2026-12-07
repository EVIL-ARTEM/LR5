#include "animal_factory.h"
#include "predator.h"
#include "prey.h"

std::unique_ptr<Animal> AnimalFactory::create(AnimalType type, int x, int y, int d, int k, int species) {
    switch (type) {
        case AnimalType::Prey:     return std::make_unique<Prey>(x, y, d, k);
        case AnimalType::Predator: return std::make_unique<Predator>(x, y, d, k, species);
    }
    return nullptr;
}
