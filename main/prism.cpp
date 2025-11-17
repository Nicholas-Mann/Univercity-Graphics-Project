#include "prism.hpp"

#include <numbers>
SimpleMeshData make_triangular_prism(bool aCapped, Vec3f aColor, float length, float base, float height)  
{  
   std::vector<Vec3f> pos;  

   // Define the vertices of the right-angled triangular base  
   Vec3f v0{ 0.f, 0.f, 0.f };  
   Vec3f v1{ base, 0.f, 0.f };  
   Vec3f v2{ 0.f, height, 0.f };  

   // Define the vertices of the top face  
   Vec3f v3{ 0.f, 0.f, length };  
   Vec3f v4{ base, 0.f, length };  
   Vec3f v5{ 0.f, height, length };  

   // Add the faces of the prism  
   // Front face (v0, v1, v2) - Clockwise
   pos.emplace_back(v0);  
   pos.emplace_back(v1);  
   pos.emplace_back(v2);  

   // Back face (v3, v4, v5) - Clockwise
   pos.emplace_back(v3);  
   pos.emplace_back(v4);  
   pos.emplace_back(v5);  

   // Side faces
   // (v0, v4, v1) and (v0, v3, v4) - Clockwise
   pos.emplace_back(v0);  
   pos.emplace_back(v4);  
   pos.emplace_back(v1);  
   pos.emplace_back(v0);  
   pos.emplace_back(v3);  
   pos.emplace_back(v4);  

   // (v1, v2, v5) and (v1, v5, v4) - Clockwise
   pos.emplace_back(v1);  
   pos.emplace_back(v2);  
   pos.emplace_back(v5);  
   pos.emplace_back(v1);  
   pos.emplace_back(v5);  
   pos.emplace_back(v4);  

   // (v2, v0, v3) and (v2, v3, v5) - Clockwise
   pos.emplace_back(v2);  
   pos.emplace_back(v0);  
   pos.emplace_back(v3);  
   pos.emplace_back(v2);  
   pos.emplace_back(v3);  
   pos.emplace_back(v5);  

   // Add ends if capped  
   if (aCapped) {  
       // Bottom cap (v0, v2, v1) - Clockwise
       pos.emplace_back(v0);  
       pos.emplace_back(v2);  
       pos.emplace_back(v1);  

       // Top cap (v3, v4, v5) - Clockwise
       pos.emplace_back(v3);  
       pos.emplace_back(v4);  
       pos.emplace_back(v5);  
   }  

   std::vector col(pos.size(), aColor);  
   return SimpleMeshData{ std::move(pos), std::move(col) };  
}
