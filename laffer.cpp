#include "laffer.h"
#include <cmath>

double calculateRevenue(double B, double t, double k)
{
    return B * t * std::pow(1.0 - t, k);
}

double calculateOptimalRate(double k)
{
    return 1.0 / (k + 1.0);
}

double calculateMaxRevenue(double B, double k)
{
    double t = calculateOptimalRate(k);
    return calculateRevenue(B, t, k);
}