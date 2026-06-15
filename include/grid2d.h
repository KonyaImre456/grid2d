#pragma once
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>
#include <cstddef>
#include <cmath>
#include <functional>
#include <algorithm>
#include <cstdint>
#include <string>

template <typename T>
struct Grid2D{

    size_t rows, cols;
    std::vector<T> data;

    Grid2D(size_t rows, size_t cols, T initial = T())
        : rows(rows), cols(cols), data(rows*cols, initial) {}

    T& operator()(size_t i, size_t j) {return data[i*cols +j];}
    const T& operator()(size_t i, size_t j) const {return data[i*cols +j];}

    T sum() const {
        return std::accumulate(data.begin(), data.end(), T());
    }

    T maxValue() const {
        return *std::max_element(data.begin(), data.end());
    }

    void fill(T value) {
        std::fill(data.begin(), data.end(), value);
    }

    void apply(std::function<T(T)> f) {
        std::transform(data.begin(), data.end(), data.begin(), f);
    }

    void fillFromFunction(std::function<T(double, double)> f, 
                         double xmin, double xmax,
                         double ymin, double ymax) {
        for (size_t i = 0; i < rows; i++){
            for (size_t j = 0; j < cols; j++){

                double x = xmin + (xmax - xmin) * j / (cols - 1);
                double y = ymin + (ymax - ymin) * i / (rows - 1);
                (*this)(i, j) = f(x, y);
            }
        }
                         }

};

