#pragma once

#include "TriangleMesh.hpp"

namespace Slic3r::MeshBoolean::cgal {

// Append caps without reordering existing faces (paint annotations use their indices).
// Return an empty mesh if no repair is needed or a valid closed result cannot be built.
TriangleMesh close_mesh_holes(const TriangleMesh& source);

} // namespace Slic3r::MeshBoolean::cgal
