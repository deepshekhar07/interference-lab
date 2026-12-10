#include "image_io.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

namespace
{
// black -> red -> yellow -> white
void heat(double t, unsigned char rgb[3])
{
    t = std::clamp(t, 0.0, 1.0);
    rgb[0] = static_cast<unsigned char>(255 * std::clamp(3 * t, 0.0, 1.0));
    rgb[1] = static_cast<unsigned char>(255 * std::clamp(3 * t - 1, 0.0, 1.0));
    rgb[2] = static_cast<unsigned char>(255 * std::clamp(3 * t - 2, 0.0, 1.0));
}
}

void saveIntensityPPM(const std::string &path, const std::vector<double> &I, int N)
{
    std::ofstream out(path, std::ios::binary);
    if (!out)
        throw std::runtime_error("Cannot open " + path);
    double maxI = *std::max_element(I.begin(), I.end());
    if (maxI <= 0) maxI = 1;

    out << "P6\n" << N << " " << N << "\n255\n";
    unsigned char rgb[3];
    for (double v : I)
    {
        heat(v / maxI, rgb);
        out.write(reinterpret_cast<char *>(rgb), 3);
    }
}
