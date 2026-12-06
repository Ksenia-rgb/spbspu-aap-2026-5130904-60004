#ifndef ARRAY_UTILS_HPP
#define ARRAY_UTILS_HPP

#include <fstream>

namespace dorofeev {

int *readMatrix(std::ifstream &in, int &rows, int &cols);

void writeMatrix(std::ofstream &out, int *m, int rows, int cols);

void freeMatrix(int *m);

} // namespace dorofeev

#endif
