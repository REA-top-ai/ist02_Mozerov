#include "List.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Использование: list_builder file_with_list [выходной_файл]" << std::endl;
        return 1;
    }

    std::ifstream in(argv[1]);
    if (!in) {
        std::cout << "Не удалось открыть файл: " << argv[1] << std::endl;
        return 1;
    }

    List list;
    std::string token;
    while (in >> token) {
        list.add(static_cast<int>(std::strtol(token.c_str(), nullptr, 10)));
    }
    if (list.size() == 0) {
        std::cout << "Во входном файле нет чисел" << std::endl;
        return 1;
    }
    std::cout << "Прочитано чисел: " << list.size() << std::endl;

    std::string out = argc > 2 ? argv[2] : std::string(argv[1]) + ".lst";
    list.serialize(out.c_str());
    std::cout << "Список сохранён в: " << out << std::endl;
    return 0;
}
