#include "Index.h"
#include "List.h"

#include <iostream>

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cout << "Использование: index_builder file_with_list file_with_index" << std::endl;
        return 1;
    }

    List list(argv[1]);
    if (!list.loadOk) {
        return 1;
    }
    std::cout << "Элементов в списке: " << list.size() << std::endl;

    Index index(&list);
    index.serialize(argv[2]);
    std::cout << "Индекс сохранён в: " << argv[2] << std::endl;
    return 0;
}
