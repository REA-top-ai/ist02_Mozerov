#include "Index.h"
#include "List.h"

#include <cstdlib>
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cout << "Использование: index_search file_with_list file_with_index ЧИСЛО" << std::endl;
        return 1;
    }

    List list(argv[1]);
    if (!list.loadOk) {
        return 1;
    }
    Index index(argv[2], &list);
    if (!index.loadOk) {
        return 1;
    }

    const int target = static_cast<int>(std::strtol(argv[3], nullptr, 10));

    SearchResult* result = index.search(target);
    if (result->exact != nullptr) {
        std::cout << "Точное совпадение: " << result->exact->value << std::endl;
    } else {
        std::cout << "Точного совпадения нет. Два ближайших числа:";
        if (result->lower != nullptr) {
            std::cout << " " << result->lower->value;
        }
        if (result->upper != nullptr) {
            std::cout << " " << result->upper->value;
        }
        std::cout << std::endl;
    }
    delete result;
    return 0;
}
