#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <vector>

/**
 * @brief Add two integers
 * @param a First integer
 * @param b Second integer
 * @return Sum of a and b
 */
int add(int a, int b);

/**
 * @brief Calculate the average of a vector of integers
 * @param numbers Vector of integers
 * @return Average as a double, or 0.0 if vector is empty
 */
double calculateAverage(const std::vector<int>& numbers);

#endif  // MATH_UTILS_H
