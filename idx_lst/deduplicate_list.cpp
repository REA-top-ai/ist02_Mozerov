#include "List.h"

#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Использование: deduplicate_list file_with_list [выходной_файл]" << std::endl;
        return 1;
    }

    List list(argv[1]);
    if (!list.loadOk) {
        return 1;
    }
    const int before = list.size();
    std::cout << "Элементов до удаления дубликатов: " << before << std::endl;

    for (List* a = list.head; a != nullptr; a = a->next) {
        List* b = a->next;
        while (b != nullptr) {
            List* nextNode = b->next;
            if (b->value == a->value) {
                list.remove(b);
            }
            b = nextNode;
        }
    }

    std::cout << "Элементов после удаления дубликатов: " << list.size() << std::endl;

    std::cout << "Список без дубликатов:";
    for (List* node = list.head; node != nullptr; node = node->next) {
        std::cout << " " << node->value;
    }
    std::cout << std::endl;

    const char* out = argc > 2 ? argv[2] : argv[1];
    list.serialize(out);
    std::cout << "Сохранено в: " << out << std::endl;
    return 0;
}
