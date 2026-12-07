#include "world.h"
#include "predator.h"
#include <iomanip>
#include <iostream>
#include <map>
#include <utility>

World::World(int w, int h, unsigned seed) : width(w), height(h), rng(seed) {}

void World::addAnimal(std::unique_ptr<Animal> animal) { animals.push_back(std::move(animal)); }

void World::step() {
    ++turnNo;
    stageMove();      if (visual) printPicture("ход " + std::to_string(turnNo) + ", этап 1: движение");
    stageEat();       if (visual) printPicture("ход " + std::to_string(turnNo) + ", этап 2: питание");
    stageAge();       if (visual) printPicture("ход " + std::to_string(turnNo) + ", этап 3: старение");
    stageReproduce(); if (visual) printPicture("ход " + std::to_string(turnNo) + ", этап 4: размножение");
    stageDie();       if (visual) printPicture("ход " + std::to_string(turnNo) + ", этап 5: вымирание");
}

// 1) Каждый зверь сам знает, как ходить: хищник на 2 клетки, жертва на 1.
//    Здесь работает полиморфизм: вызываем move() у указателя на Animal.
void World::stageMove() {
    for (auto& a : animals) a->move(width, height);
}

// Удаляет зверей, отмеченных в dead (dead[i] соответствует animals[i]).
void World::removeDead(std::vector<bool>& dead) {
    std::vector<std::unique_ptr<Animal>> alive;
    for (size_t i = 0; i < animals.size(); ++i)
        if (!dead[i]) alive.push_back(std::move(animals[i]));
    animals = std::move(alive);
}

// 2) Питание. Группируем зверей по клеткам. В клетке, где есть хищник и жертвы,
//    первый живой хищник съедает всех жертв. Перед этим хищники разных подвидов
//    дерутся: каждый с вероятностью 50% убивает чужака и при этом не насыщается.
void World::stageEat() {
    std::map<std::pair<int, int>, std::vector<size_t>> cells;   // клетка -> номера зверей
    for (size_t i = 0; i < animals.size(); ++i)
        cells[{animals[i]->getX(), animals[i]->getY()}].push_back(i);

    std::vector<bool> dead(animals.size(), false);
    std::bernoulli_distribution coin(0.5);

    for (auto& [cell, ids] : cells) {
        // драки подвидов (доп. задание 3)
        for (size_t a : ids) {
            auto* hunter = dynamic_cast<Predator*>(animals[a].get());
            if (!hunter || dead[a]) continue;
            for (size_t b : ids) {
                auto* other = dynamic_cast<Predator*>(animals[b].get());
                if (!other || dead[b] || a == b) continue;
                if (other->getSpecies() != hunter->getSpecies() && coin(rng))
                    dead[b] = true;
            }
        }
        // первый живой хищник в клетке съедает всех жертв
        size_t eater = SIZE_MAX;
        int preyHere = 0;
        for (size_t i : ids) {
            if (dead[i]) continue;
            if (animals[i]->isPredator()) { if (eater == SIZE_MAX) eater = i; }
            else ++preyHere;
        }
        if (eater == SIZE_MAX || preyHere == 0) continue;
        animals[eater]->eat(preyHere);
        for (size_t i : ids)
            if (!animals[i]->isPredator()) dead[i] = true;
    }
    removeDead(dead);
}

// 3) Старение: возраст каждого живого зверя +1.
void World::stageAge() {
    for (auto& a : animals) a->grow();
}

// 4) Размножение: каждый зверь сам решает, родить ли детёныша (reproduce()
//    возвращает нового зверя или nullptr). Детёныши добавляются в конец массива.
void World::stageReproduce() {
    std::vector<std::unique_ptr<Animal>> babies;
    for (auto& a : animals)
        if (auto baby = a->reproduce()) babies.push_back(std::move(baby));
    for (auto& b : babies) animals.push_back(std::move(b));
}

// 5) Вымирание: удаляем тех, кто достиг максимального возраста.
void World::stageDie() {
    std::vector<bool> dead(animals.size());
    for (size_t i = 0; i < animals.size(); ++i) dead[i] = animals[i]->isDead();
    removeDead(dead);
}

int World::preyCount() const {
    int n = 0;
    for (auto& a : animals) if (!a->isPredator()) ++n;
    return n;
}
int World::predatorCount() const { return static_cast<int>(animals.size()) - preyCount(); }

std::vector<std::string> World::resultLines() const {
    std::vector<std::vector<int>> prey(height, std::vector<int>(width, 0));
    std::vector<std::vector<int>> pred(height, std::vector<int>(width, 0));
    for (auto& a : animals)
        (a->isPredator() ? pred : prey)[a->getY()][a->getX()]++;

    std::vector<std::string> lines;
    for (int y = 0; y < height; ++y) {
        std::string line;
        for (int x = 0; x < width; ++x) {
            if (prey[y][x] == 0 && pred[y][x] == 0) { line += '*'; continue; }
            if (prey[y][x] > 0) line += std::to_string(prey[y][x]);
            if (pred[y][x] > 0) line += "-" + std::to_string(pred[y][x]);
        }
        lines.push_back(line);
    }
    return lines;
}

// Псевдографика: каждая клетка 3 символа. " . " — пусто, "o3" — 3 жертвы,
// "W1"/"B1"/"F1" — хищники подвида Волк/Медведь/Лиса.
void World::printPicture(const std::string& title) const {
    static const char SPECIES[] = {'W', 'B', 'F'};
    std::vector<std::vector<std::string>> grid(height, std::vector<std::string>(width, " . "));
    std::map<std::pair<int, int>, std::map<char, int>> count;
    for (auto& a : animals) {
        char c = 'o';
        if (auto* p = dynamic_cast<const Predator*>(a.get())) c = SPECIES[p->getSpecies() % 3];
        count[{a->getX(), a->getY()}][c]++;
    }
    for (auto& [cell, m] : count) {
        // если в клетке несколько видов, показываем самый многочисленный
        // (буква + сколько их), а третьим символом '+' — «тут есть ещё кто-то»
        char best = 0; int bestN = 0;
        for (auto& [c, n] : m) if (n > bestN) { best = c; bestN = n; }
        std::string s(1, best);
        s += (bestN > 9) ? "+" : std::to_string(bestN);
        s += (m.size() > 1) ? '+' : ' ';
        grid[cell.second][cell.first] = s;
    }
    std::cout << "\n[" << title << "]  жертв: " << preyCount()
              << ", хищников: " << predatorCount() << "\n";
    std::cout << "+" << std::string(width * 3, '-') << "+\n";
    for (auto& row : grid) {
        std::cout << "|";
        for (auto& c : row) std::cout << c;
        std::cout << "|\n";
    }
    std::cout << "+" << std::string(width * 3, '-') << "+\n";
}
