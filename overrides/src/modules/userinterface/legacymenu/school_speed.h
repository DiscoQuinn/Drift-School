#pragma once
// Physical speed is in metres per second; include reverse and sideways motion.
inline bool SchoolHelpVisible(double x, double y, double z) {
    const double threshold = 5.0 / 3.6;
    return x*x + y*y + z*z < threshold*threshold;
}
