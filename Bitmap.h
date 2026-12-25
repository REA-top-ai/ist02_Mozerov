#pragma once

#include <vector>
#include <fstream>
#include "Pixel.h"

class Bitmap {
public:
    Bitmap();
    Bitmap(int w, int h);

    int GetWidth() const;
    int GetHeight() const;

    void SetPixel(int x, int y, Pixel p);
    Pixel GetPixel(int x, int y) const;

    bool LoadFromFile(const char* path);

    bool SaveToFile(const char* path) const;

    void PrintHeader() const;
    void PrintCorners() const;

private:

    int width = 0;
    int height = 0;
    int fileSize = 0;
    int dataOffset = 0;
    int bitsPerPixel = 24;
    int rowSize = 0;

    std::vector<Pixel> pixels;

    bool readHeader(std::ifstream& file);
    int index(int x, int y) const;
};
