#include "Index.h"

#include <cstring>
#include <fstream>
#include <iostream>

static int readInt(std::ifstream& file) {
    unsigned char b[4];
    file.read(reinterpret_cast<char*>(b), 4);
    return b[0] + b[1] * 256 + b[2] * 256 * 256 + b[3] * 256 * 256 * 256;
}

static void writeInt(std::ofstream& file, int v) {
    file.put(static_cast<char>(v & 0xFF));
    file.put(static_cast<char>((v >> 8) & 0xFF));
    file.put(static_cast<char>((v >> 16) & 0xFF));
    file.put(static_cast<char>((v >> 24) & 0xFF));
}

Index::Index() {
    item = nullptr;
    root = nullptr;
    left = nullptr;
    right = nullptr;
    loadOk = true;
}

Index::Index(List* list) {
    item = nullptr;
    root = list;
    left = nullptr;
    right = nullptr;
    loadOk = true;

    if (list == nullptr) {
        std::cout << "Индексу нужен список" << std::endl;
        loadOk = false;
        return;
    }
    for (List* node = list->head; node != nullptr; node = node->next) {
        add(node);
    }
    rebalance();
}

Index::Index(const char* path, List* list) {
    item = nullptr;
    root = list;
    left = nullptr;
    right = nullptr;
    loadOk = false;

    if (list == nullptr) {
        std::cout << "Индексу нужен список" << std::endl;
        return;
    }

    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cout << "Не удалось открыть файл: " << path << std::endl;
        return;
    }
    char signature[4];
    file.read(signature, 4);
    if (std::memcmp(signature, "IDX1", 4) != 0) {
        std::cout << "Это не файл индекса (нет сигнатуры IDX1)" << std::endl;
        return;
    }

    int n = readInt(file);
    if (n < 0 || n != list->size()) {
        std::cout << "Файл индекса не подходит к этому списку" << std::endl;
        return;
    }

    List** sorted = new List*[n];
    for (int i = 0; i < n; ++i) {
        int position = readInt(file);
        List* node = list->head;
        for (int p = 0; p < position && node != nullptr; ++p) {
            node = node->next;
        }
        if (node == nullptr) {
            std::cout << "В индексе есть номер за пределами списка" << std::endl;
            delete[] sorted;
            return;
        }
        sorted[i] = node;
    }
    build(sorted, 0, n);
    delete[] sorted;
    loadOk = static_cast<bool>(file) || right != nullptr || item != nullptr || n == 0;
}

Index::~Index() {
    delete left;
    delete right;
}

void Index::add(List* node) {
    if (node == nullptr) {
        return;
    }
    if (item == nullptr) {
        item = node;
        return;
    }
    if (node->value < item->value) {
        if (left == nullptr) {
            left = new Index();
        }
        left->add(node);
    } else {
        if (right == nullptr) {
            right = new Index();
        }
        right->add(node);
    }
}

SearchResult* Index::search(int target) {
    SearchResult* result = new SearchResult();
    result->exact = nullptr;
    result->lower = nullptr;
    result->upper = nullptr;

    Index* current = this;
    while (current != nullptr && current->item != nullptr) {
        if (target == current->item->value) {
            result->exact = current->item;
            return result;
        }
        if (target < current->item->value) {
            result->upper = current->item;
            current = current->left;
        } else {
            result->lower = current->item;
            current = current->right;
        }
    }
    return result;
}

void Index::rebalance() {
    if (root == nullptr) {
        return;
    }
    int n = root->size();
    if (n == 0) {
        return;
    }

    List** sorted = new List*[n];
    int filled = 0;
    collect(root, sorted, filled);

    sort(sorted, filled);

    delete left;
    delete right;
    left = nullptr;
    right = nullptr;
    item = nullptr;
    build(sorted, 0, filled);
    delete[] sorted;
}

void Index::collect(List* list, List** array, int& n) const {
    for (List* node = list->head; node != nullptr; node = node->next) {
        array[n++] = node;
    }
}

void Index::sort(List** array, int n) const {
    for (int i = 1; i < n; ++i) {
        List* key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j]->value > key->value) {
            array[j + 1] = array[j];
            --j;
        }
        array[j + 1] = key;
    }
}

void Index::build(List** sorted, int begin, int end) {
    if (begin >= end) {
        return;
    }
    int mid = begin + (end - begin) / 2;
    item = sorted[mid];
    if (begin < mid) {
        left = new Index();
        left->build(sorted, begin, mid);
    }
    if (mid + 1 < end) {
        right = new Index();
        right->build(sorted, mid + 1, end);
    }
}

void Index::serialize(const char* path) {
    if (root == nullptr) {
        std::cout << "Индекс не привязан к списку — сохранять нечего" << std::endl;
        return;
    }
    int n = root->size();
    if (n == 0) {
        std::cout << "Список пуст — индекс пуст" << std::endl;
        return;
    }

    List** sorted = new List*[n];
    int filled = 0;
    collect(root, sorted, filled);
    sort(sorted, filled);

    std::ofstream file(path, std::ios::binary);
    if (!file) {
        std::cout << "Не удалось создать файл: " << path << std::endl;
        delete[] sorted;
        return;
    }
    file.write("IDX1", 4);
    writeInt(file, n);
    for (int i = 0; i < filled; ++i) {

        int position = 0;
        for (List* node = root->head; node != nullptr && node != sorted[i]; node = node->next) {
            ++position;
        }
        writeInt(file, position);
    }
    delete[] sorted;
}
