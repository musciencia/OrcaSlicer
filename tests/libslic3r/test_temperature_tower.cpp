#include <catch2/catch_test_macros.hpp>
#include "libslic3r/CutUtils.hpp"
#include "libslic3r/TemperatureTower.hpp"

using namespace Slic3r;

TEST_CASE("Temperature tower stays closed after both calibration cuts", "[calibration]")
{
    TriangleMesh mesh;
    const std::string path = std::string(TEST_RESOURCES_DIR) + "/calib/temperature_tower/temperature_tower.stl";
    REQUIRE(mesh.ReadSTLFile(path.c_str()));
    Model model;
    auto* tower = model.add_object("tower", path.c_str(), std::move(mesh));
    tower->center_around_origin();
    tower->add_instance();
    tower->ensure_on_bed();

    auto plane = [](const ModelObject* object, int blocks) {
        return Geometry::translation_transform(temperature_tower_cut_height(blocks) * Vec3d::UnitZ() - object->instances[0]->get_offset());
    };

    // Default 230 to 190 C range, including both endpoints.
    Cut top(tower, 0, plane(tower, 33), ModelObjectCutAttribute::KeepLower);
    const auto& lower = top.perform_with_plane();
    REQUIRE(lower.size() == 1);
    lower.front()->ensure_on_bed();
    REQUIRE(lower.front()->volumes.front()->mesh().stats().manifold());

    Cut bottom(lower.front(), 0, plane(lower.front(), 24), ModelObjectCutAttribute::KeepUpper);
    const auto& upper = bottom.perform_with_plane();
    REQUIRE(upper.size() == 1);
    const auto& result = upper.front()->volumes.front()->mesh();
    CHECK(result.stats().manifold());
    CHECK(std::abs(result.size().z() - 90.0) < EPSILON);
}
