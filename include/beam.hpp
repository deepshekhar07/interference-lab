#pragma once
#include "field.hpp"

// Gaussian beam at its waist. polAngle is measured from the x-axis.
void makeGaussianBeam(Field &field, double w0, double polAngle = 0.0, double power = 1.0);

double gaussianRadiusAt(double w0, double wavelength, double z);
