#pragma once

namespace Slic3r {

// The bundled tower has planar boundaries every 10 mm. Offsetting a cut by EPSILON
// creates sliver triangles at those boundaries and can leave the cap open.
constexpr double temperature_tower_cut_height(int block_count)
{
    return 10.0 * block_count;
}

} // namespace Slic3r
