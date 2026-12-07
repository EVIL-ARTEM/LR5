// world.h — поле и правила одного хода (5 этапов).
// Все звери лежат в одном массиве указателей на базовый класс Animal.
#pragma once
#include "animal.h"
#include <memory>
#include <random>
#include <string>
#include <vector>

class World {
public:
    World(int width, int height, unsigned seed = 0);

    void addAnimal(std::unique_ptr<Animal> animal);   // добавить зверя на поле
    void step();                                      // один полный ход: этапы 1–5
    void setVisual(bool on) { visual = on; }          // печатать поле после каждого этапа

    // Итоговое поле в формате задания: M строк, '*' — пусто,
    // число — сколько жертв, "-k" — сколько хищников.
    std::vector<std::string> resultLines() const;
    void printPicture(const std::string& title) const; // псевдографика (доп. задание 2)

    int preyCount() const;
    int predatorCount() const;
    int turn() const { return turnNo; }

private:
    void stageMove();        // 1) движение
    void stageEat();         // 2) питание (+ драки подвидов, доп. задание 3)
    void stageAge();         // 3) старение
    void stageReproduce();   // 4) размножение
    void stageDie();         // 5) вымирание
    void removeDead(std::vector<bool>& dead);

    int width, height;
    std::vector<std::unique_ptr<Animal>> animals;
    std::mt19937 rng;
    bool visual = false;
    int turnNo = 0;
};
