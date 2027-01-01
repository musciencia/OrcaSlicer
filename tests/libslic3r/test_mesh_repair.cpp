#include <catch2/catch_test_macros.hpp>
#include "libslic3r/MeshRepair.hpp"

using namespace Slic3r;

TEST_CASE("Hole repair preserves face indices and rejects unsafe repairs", "[mesh_repair]")
{
    auto cube = make_cube(10, 10, 10);
    REQUIRE(cube.stats().manifold());
    CHECK(MeshBoolean::cgal::close_mesh_holes(cube).empty());

    SECTION("Missing triangle") {
        auto open = cube.its;
        open.indices.pop_back();
        const TriangleMesh damaged(std::move(open));
        REQUIRE(damaged.stats().open_edges == 3);
        auto fixed = MeshBoolean::cgal::close_mesh_holes(damaged);
        REQUIRE(!fixed.empty());
        CHECK(fixed.stats().manifold());
        CHECK(fixed.facets_count() == cube.facets_count());
        CHECK(std::abs(fixed.stats().volume - cube.stats().volume) < EPSILON);
        CHECK(fixed.its.vertices == damaged.its.vertices);
        CHECK(std::equal(damaged.its.indices.begin(), damaged.its.indices.end(), fixed.its.indices.begin()));
        CHECK(damaged.stats().open_edges == 3);
    }

    SECTION("Conflicting face") {
        auto invalid = cube.its;
        invalid.indices.pop_back();
        invalid.indices.push_back(invalid.indices.front());
        const TriangleMesh damaged(std::move(invalid));
        CHECK(MeshBoolean::cgal::close_mesh_holes(damaged).empty());
    }
}
