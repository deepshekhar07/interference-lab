#pragma once
#include <string>
#include <vector>

// Writes an intensity map as a false-colour PPM, normalised to its maximum.
void saveIntensityPPM(const std::string &path, const std::vector<double> &I, int N);
