#include <catch2/catch_test_macros.hpp>

#include "libslic3r/GCode/TemperatureTower.hpp"

using Slic3r::temperature_tower_setpoint;

TEST_CASE("Temperature tower setpoints follow the sliced block", "[calibration][gcode]")
{
    // U1 preset with a 0.25 mm first layer and 0.20 mm subsequent layers.
    // The last layer prints at 90.05 mm but slices the model at 89.95 mm.
    for (int layer = 0; layer < 450; ++layer) {
        const double slice_z = layer == 0 ? 0.125 : 0.15 + layer * 0.2;
        CHECK(temperature_tower_setpoint(230, 190, slice_z) == 230u - 5u * (layer / 50));
    }

    CHECK(temperature_tower_setpoint(230, 190, 9.999) == 230);
    CHECK(temperature_tower_setpoint(230, 190, 10.0) == 225);
    CHECK(temperature_tower_setpoint(230, 190, 90.05) == 190);
    CHECK(temperature_tower_setpoint(205, 200, 20.1) == 200);
    CHECK(temperature_tower_setpoint(350, 170, 360.01) == 170);
    CHECK(temperature_tower_setpoint(350, 170, -0.1) == 350);
}
