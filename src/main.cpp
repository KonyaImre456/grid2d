#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "grid2d.h"
#include <iostream>
#include <cmath>

void writePNG(Grid2D<double>& g, const std::string& filename) {
    double lo = *std::min_element(g.data.begin(), g.data.end());
    double hi = *std::max_element(g.data.begin(), g.data.end());
    double range = (hi - lo) > 1e-12 ? (hi - lo) : 1.0;

    std::vector<uint8_t> pixels(g.rows * g.cols * 3);
    for (size_t i = 0; i < g.rows; i++)
        for (size_t j = 0; j < g.cols; j++) {
            double t = (g(i, j) - lo) / range;
            size_t idx = (i * g.cols + j) * 3;
            pixels[idx + 0] = static_cast<uint8_t>(255 * t);
            pixels[idx + 1] = 0;
            pixels[idx + 2] = static_cast<uint8_t>(255 * (1.0 - t));
        }
    stbi_write_png(filename.c_str(), g.cols, g.rows, 3, pixels.data(), g.cols * 3);
}

int main() {
    Grid2D<double> grid(1000, 1000);
    grid.fillFromFunction(
        [](double x, double y) { 
            double d1 = std::sqrt((x-1.5)*(x-1.5) + y*y);
            double d2 = std::sqrt(((x+1.5)*(x+1.5))/((x-1.5)*(x-1.5)) + y*y);
            return std::sin(d1*5) + std::sin(d2*y); },
        -6.28, 6.28, -6.28, 6.28);

    writePNG(grid, "field.png");
    std::cout << "wrote field.png\n";
}