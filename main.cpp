// main.cpp — ЛР5, вариант 1 «Хищник — жертва».

// Запуск:
//cat example1.txt

//./predprey example1.txt out1.txt

//./predprey example2.txt out2.txt

//./predprey example1.txt out.txt --visual

//./predprey --random 12 8 15 10 5 7
//7 - для генерации случайных чисел

// Формат входа:
//   N M T      — ширина, высота поля и число ходов
//   R W        — число жертв и хищников
//   R строк: x y d k            — жертвы
//   W строк: x y d k [подвид]   — хищники (подвид 0/1/2 — доп. задание 3, по умолчанию 0)
// Направления: 0 — вверх, 1 — вправо, 2 — вниз, 3 — влево.

// printf '5 5 1\n1 3\n1 2 1 10\n0 2 1 10 0\n4 2 3 10 1\n2 0 2 10 2\n' > species.txt
// cat species.txt
// ./predprey species.txt so.txt --visual

#include "animal_factory.h"
#include "world.h"

#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

struct AnimalData { int x, y, d, k, species; };

struct Input {
    int n = 0, m = 0, t = 0;
    std::vector<AnimalData> prey, predators;
};

// Читает входные данные из потока. Возвращает false, если формат неверный.
static bool readInput(std::istream& in, Input& data, std::string& error) {
    int r, w;
    if (!(in >> data.n >> data.m >> data.t >> r >> w)) { error = "не удалось прочитать N M T R W"; return false; }
    if (data.n <= 0 || data.m <= 0 || data.t < 0 || r < 0 || w < 0) { error = "размеры и количества должны быть положительными"; return false; }
    std::string line;
    std::getline(in, line);   // дочитать конец строки с R W
    auto readAnimal = [&](AnimalData& a, bool predator) -> bool {
        do { if (!std::getline(in, line)) return false; } while (line.find_first_not_of(" \t\r") == std::string::npos);
        std::istringstream ls(line);
        a.species = 0;
        if (!(ls >> a.x >> a.y >> a.d >> a.k)) return false;
        if (predator) ls >> a.species;   // необязательное 5-е число
        return a.x >= 0 && a.x < data.n && a.y >= 0 && a.y < data.m
            && a.d >= 0 && a.d <= 3 && a.k > 0 && a.species >= 0 && a.species <= 2;
    };
    for (int i = 0; i < r; ++i) {
        AnimalData a;
        if (!readAnimal(a, false)) { error = "ошибка в строке жертвы №" + std::to_string(i + 1); return false; }
        data.prey.push_back(a);
    }
    for (int i = 0; i < w; ++i) {
        AnimalData a;
        if (!readAnimal(a, true)) { error = "ошибка в строке хищника №" + std::to_string(i + 1); return false; }
        data.predators.push_back(a);
    }
    return true;
}

// Доп. задание 1: случайные звери. Записывает их в файл, чтобы данные были на диске.
static Input generateRandom(int n, int m, int t, int r, int w, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> rx(0, n - 1), ry(0, m - 1), rd(0, 3), rk(1, 10), rs(0, 2);
    Input data; data.n = n; data.m = m; data.t = t;
    for (int i = 0; i < r; ++i) data.prey.push_back({rx(rng), ry(rng), rd(rng), rk(rng), 0});
    for (int i = 0; i < w; ++i) data.predators.push_back({rx(rng), ry(rng), rd(rng), rk(rng), rs(rng)});

    std::ofstream out("random_input.txt");
    out << n << " " << m << " " << t << "\n" << r << " " << w << "\n";
    for (auto& a : data.prey) out << a.x << " " << a.y << " " << a.d << " " << a.k << "\n";
    for (auto& a : data.predators) out << a.x << " " << a.y << " " << a.d << " " << a.k << " " << a.species << "\n";
    std::cout << "Случайные начальные данные сохранены в random_input.txt\n";
    return data;
}

static void usage() {
    std::cout << "Использование:\n"
                 "  ./predprey input.txt [output.txt] [--visual]\n"
                 "  ./predprey --random N M T R W [seed] [--visual]\n";
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);
    bool visual = false;
    for (auto it = args.begin(); it != args.end();)
        if (*it == "--visual") { visual = true; it = args.erase(it); } else ++it;
    if (args.empty()) { usage(); return 1; }

    Input data;
    std::string outFile = "output.txt";
    unsigned seed = 2026;

    if (args[0] == "--random") {
        if (args.size() < 6) { usage(); return 1; }
        int v[5];
        try { for (int i = 0; i < 5; ++i) v[i] = std::stoi(args[i + 1]); }
        catch (...) { std::cerr << "Ошибка: N M T R W должны быть числами\n"; return 1; }
        if (v[0] <= 0 || v[1] <= 0 || v[2] < 0 || v[3] < 0 || v[4] < 0) { std::cerr << "Ошибка: неверные числа\n"; return 1; }
        if (args.size() > 6) seed = static_cast<unsigned>(std::stoul(args[6]));
        data = generateRandom(v[0], v[1], v[2], v[3], v[4], seed);
    } else {
        std::ifstream in(args[0]);
        if (!in) { std::cerr << "Ошибка: не удалось открыть файл " << args[0] << "\n"; return 1; }
        std::string error;
        if (!readInput(in, data, error)) { std::cerr << "Ошибка во входном файле: " << error << "\n"; return 1; }
        if (args.size() > 1) outFile = args[1];
    }

    // Все звери создаются через фабрику и хранятся как указатели на Animal.
    World world(data.n, data.m, seed);
    for (auto& a : data.prey)
        world.addAnimal(AnimalFactory::create(AnimalType::Prey, a.x, a.y, a.d, a.k));
    for (auto& a : data.predators)
        world.addAnimal(AnimalFactory::create(AnimalType::Predator, a.x, a.y, a.d, a.k, a.species));

    std::cout << "Поле " << data.n << "x" << data.m << ", ходов: " << data.t
              << ", жертв: " << data.prey.size() << ", хищников: " << data.predators.size() << "\n";
    world.setVisual(visual);
    if (visual) world.printPicture("начало");
    for (int i = 0; i < data.t; ++i) world.step();

    std::cout << "\nРезультат после " << data.t << " ходов (жертв: " << world.preyCount()
              << ", хищников: " << world.predatorCount() << "):\n";
    std::ofstream out(outFile);
    for (const std::string& line : world.resultLines()) {
        std::cout << line << "\n";
        out << line << "\n";
    }
    std::cout << "Результат записан в " << outFile << "\n";
    return 0;
}
