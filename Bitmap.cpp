#include "Bitmap.h"

#include <iostream>
#include <fstream>

static int read2(const unsigned char* p) {
    return p[0] + p[1] * 256;
}

static int read4(const unsigned char* p) {
    return p[0] + p[1] * 256 + p[2] * 256 * 256 + p[3] * 256 * 256 * 256;
}

static void write2(unsigned char* p, int v) {
    p[0] = (unsigned char)(v & 0xFF);
    p[1] = (unsigned char)((v >> 8) & 0xFF);
}

static void write4(unsigned char* p, int v) {
    p[0] = (unsigned char)(v & 0xFF);
    p[1] = (unsigned char)((v >> 8) & 0xFF);
    p[2] = (unsigned char)((v >> 16) & 0xFF);
    p[3] = (unsigned char)((v >> 24) & 0xFF);
}

Bitmap::Bitmap() = default;

Bitmap::Bitmap(int w, int h) {
    width = w;
    height = h;
    bitsPerPixel = 24;
    rowSize = ((bitsPerPixel * width + 31) / 32) * 4;
    dataOffset = 54;
    fileSize = dataOffset + rowSize * height;
    pixels.assign(width * height, Pixel());
}

int Bitmap::GetWidth() const {
    return width;
}

int Bitmap::GetHeight() const {
    return height;
}

int Bitmap::index(int x, int y) const {
    return y * width + x;
}

void Bitmap::SetPixel(int x, int y, Pixel p) {
    pixels[index(x, y)] = p;
}

Pixel Bitmap::GetPixel(int x, int y) const {
    return pixels[index(x, y)];
}

bool Bitmap::readHeader(std::ifstream& file) {
    unsigned char header[54];
    file.read(reinterpret_cast<char*>(header), 54);
    if (!file) {
        std::cout << "Файл короче 54 байт" << std::endl;
        return false;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        std::cout << "Это не BMP-файл: нет сигнатуры BM" << std::endl;
        return false;
    }

    fileSize = read4(header + 2);
    dataOffset = read4(header + 10);
    width = read4(header + 18);
    height = read4(header + 22);
    bitsPerPixel = read2(header + 28);

    if (bitsPerPixel != 24) {
        std::cout << "Пока поддерживается только 24 бита на пиксель" << std::endl;
        return false;
    }

    rowSize = ((bitsPerPixel * width + 31) / 32) * 4;
    return true;
}

bool Bitmap::LoadFromFile(const char* path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cout << "Не удалось открыть файл: " << path << std::endl;
        return false;
    }

    if (!readHeader(file)) {
        return false;
    }

    std::vector<unsigned char> data(fileSize);
    file.clear();
    file.seekg(0);
    file.read(reinterpret_cast<char*>(data.data()), fileSize);
    if (!file) {
        std::cout << "Не удалось прочитать весь файл" << std::endl;
        return false;
    }

    pixels.assign(width * height, Pixel());

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int pos = dataOffset + (height - 1 - y) * rowSize + x * 3;
            unsigned char b = data[pos];
            unsigned char g = data[pos + 1];
            unsigned char r = data[pos + 2];
            pixels[index(x, y)] = Pixel(r, g, b);
        }
    }
    return true;
}

bool Bitmap::SaveToFile(const char* path) const {
    std::ofstream file(path, std::ios::binary);
    if (!file) {
        std::cout << "Не удалось создать файл: " << path << std::endl;
        return false;
    }

    unsigned char header[54] = {0};

    header[0] = 'B';
    header[1] = 'M';
    write4(header + 2, fileSize);
    write4(header + 10, dataOffset);
    write4(header + 14, 40);

    write4(header + 18, width);
    write4(header + 22, height);
    write2(header + 26, 1);
    write2(header + 28, bitsPerPixel);
    write4(header + 34, rowSize * height);

    file.write(reinterpret_cast<char*>(header), 54);

    unsigned char pad[3] = {0, 0, 0};
    int padding = rowSize - width * 3;
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            Pixel p = pixels[index(x, y)];
            unsigned char bgr[3] = {p.B, p.G, p.R};
            file.write(reinterpret_cast<char*>(bgr), 3);
        }
        if (padding > 0) {
            file.write(reinterpret_cast<char*>(pad), padding);
        }
    }

    return static_cast<bool>(file);
}

void Bitmap::PrintHeader() const {
    std::cout << "Сигнатура: BM" << std::endl;
    std::cout << "Размер файла: " << fileSize << std::endl;
    std::cout << "Смещение пикселей: " << dataOffset << std::endl;
    std::cout << "Ширина изображения: " << width << std::endl;
    std::cout << "Высота изображения: " << height << std::endl;
    std::cout << "Бит на пиксель: " << bitsPerPixel << std::endl;
    std::cout << "Длина строки с выравниванием: " << rowSize << std::endl;
}

void Bitmap::PrintCorners() const {
    Pixel p = GetPixel(0, 0);
    std::cout << "Левый верхний:  R: " << (int)p.R << " G: " << (int)p.G << " B: " << (int)p.B << std::endl;
    p = GetPixel(width - 1, 0);
    std::cout << "Правый верхний: R: " << (int)p.R << " G: " << (int)p.G << " B: " << (int)p.B << std::endl;
    p = GetPixel(0, height - 1);
    std::cout << "Левый нижний:   R: " << (int)p.R << " G: " << (int)p.G << " B: " << (int)p.B << std::endl;
    p = GetPixel(width - 1, height - 1);
    std::cout << "Правый нижний:  R: " << (int)p.R << " G: " << (int)p.G << " B: " << (int)p.B << std::endl;
}
