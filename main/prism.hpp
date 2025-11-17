// triangular_prism.hpp

#ifndef TRIANGULAR_PRISM_HPP_E4D1E8EC_6CDA_4800_ABDD_264F643AF5DB
#define TRIANGULAR_PRISM_HPP_E4D1E8EC_6CDA_4800_ABDD_264F643AF5DB

#include <vector>
#include <cstdlib>

#include "simple_mesh.hpp"
#include "../vmlib/vec3.hpp"
#include "../vmlib/mat44.hpp"

SimpleMeshData make_triangular_prism(
    bool aCapped = true,
    Vec3f aColor = { 1.f, 1.f, 1.f },
    float length = 1.f,
    float base = 1.f,
    float height = 1.f
);

#endif // TRIANGULAR_PRISM_HPP_E4D1E8EC_6CDA_4800_ABDD_264F643AF5DB