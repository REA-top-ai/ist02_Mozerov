#include <iostream>
#include "Bitmap.h"

int main(const int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : "image.bmp";

    Bitmap image;

    if (!image.LoadFromFile(path)) {
        return 1;
    }

    image.PrintHeader();

    std::cout << std::endl;
    std::cout << "Цвета углов:" << std::endl;
    image.PrintCorners();

    Pixel corner = image.GetPixel(0, 0);
    std::cout << std::endl;
    std::cout << "Яркость левого верхнего пикселя: " << corner.Y << std::endl;

    if (image.SaveToFile("copy.bmp")) {
        std::cout << "Копия изображения сохранена в copy.bmp" << std::endl;
    }

    return 0;
}
