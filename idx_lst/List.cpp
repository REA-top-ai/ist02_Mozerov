#include "List.h"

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

List::List() {
    owner = this;
    count = 0;
    head = nullptr;
    tail = nullptr;
    next = nullptr;
    previous = nullptr;
    value = 0;
    loadOk = true;
}

List::List(List* root, int val) {
    owner = root;
    count = 0;
    head = nullptr;
    tail = nullptr;
    next = nullptr;
    previous = nullptr;
    value = val;
    loadOk = true;
}

List::List(const char* path) {
    owner = this;
    count = 0;
    head = nullptr;
    tail = nullptr;
    next = nullptr;
    previous = nullptr;
    value = 0;

    std::ifstream file(path, std::ios::binary);
    loadOk = false;
    if (!file) {
        std::cout << "Не удалось открыть файл: " << path << std::endl;
        return;
    }

    char signature[4];
    file.read(signature, 4);
    if (std::memcmp(signature, "LST1", 4) != 0) {
        std::cout << "Это не файл списка (нет сигнатуры LST1)" << std::endl;
        return;
    }

    int n = readInt(file);
    if (n < 0) {
        std::cout << "Неверное количество элементов" << std::endl;
        return;
    }

    for (int i = 0; i < n; ++i) {
        add(readInt(file));
    }
    loadOk = static_cast<bool>(file) || count == n;
    if (!loadOk) {
        std::cout << "Файл короче, чем заявлено в заголовке" << std::endl;
    }
}

List::~List() {
    if (owner == this) {
        while (head != nullptr) {
            remove(head);
        }
    }
}

void List::add(int val) {

    if (owner != this) {
        owner->add(val);
        return;
    }
    List* node = new List(this, val);
    node->previous = tail;
    if (tail != nullptr) {
        tail->next = node;
    } else {
        head = node;
    }
    tail = node;
    count++;
}

void List::remove(List* node) {
    if (owner != this || node == nullptr) {
        return;
    }
    if (node->previous != nullptr) {
        node->previous->next = node->next;
    } else if (head == node) {
        head = node->next;
    }
    if (node->next != nullptr) {
        node->next->previous = node->previous;
    } else if (tail == node) {
        tail = node->previous;
    }
    count--;
    delete node;
}

int List::size() {
    return owner == this ? count : 1;
}

void List::serialize(const char* path) {
    if (owner != this) {
        owner->serialize(path);
        return;
    }
    std::ofstream file(path, std::ios::binary);
    if (!file) {
        std::cout << "Не удалось создать файл: " << path << std::endl;
        return;
    }
    file.write("LST1", 4);
    writeInt(file, count);
    for (List* node = head; node != nullptr; node = node->next) {
        writeInt(file, node->value);
    }
}
