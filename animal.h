#pragma once

#include <memory>

class Animal {
protected:
    int x;
    int y;
    int direction; //направление
    int k = 0; //раз в сколько ходов зверь поворачивает
    int eatCounter = 0; //сытость
    size_t stepsCounter = 0;
    size_t age = 0;
public:
    Animal(int dx, int dy, int d, int dk) : x(dx), y(dy), direction(d), k(dk) {};
    virtual void move(int width, int height)= 0;
    virtual void eat(int wasEaten)= 0;
    virtual void grow()= 0;
    virtual std::unique_ptr<Animal> reproduce()= 0;
    virtual bool isDead() const= 0;
    virtual bool isPredator() const= 0;
    
    virtual ~Animal() = default;

    int getX() const { return x; }
    int getY() const { return y; }
    int getDirection() const { return direction; }
    int getK() const { return k; }
    int getEatCounter() const{ return eatCounter; }
    int getStepsCounter() const { return stepsCounter; }
    int getAge() const{ return age; }
};
