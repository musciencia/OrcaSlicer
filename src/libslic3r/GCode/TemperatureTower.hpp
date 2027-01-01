#pragma once

#include <algorithm>
#include <cmath>

namespace Slic3r {

// Match the 10 mm block containing the sliced geometry. The printed layer's
// top can extend past a block boundary, including the very top of the tower.
inline unsigned int temperature_tower_setpoint(double start, double end, double slice_z)
{
    const double block = std::floor(std::max(0.0, slice_z) / 10.0);
    return static_cast<unsigned int>(std::min(start, std::max(end, start - block * 5.0)));
}

} // namespace Slic3r
