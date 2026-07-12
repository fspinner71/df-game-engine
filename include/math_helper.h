#ifndef MATH_HELPER_H
#define MATH_HELPER_H

#include <glm/glm.hpp>

const float EPSILON {1e-3f};

bool is_close(float a, float b);
bool is_greater(float a, float b);
bool is_less(float a, float b);
std::pair<float, float> find_closest_line_line_alpha(glm::vec3 p1, glm::vec3 q1, glm::vec3 p2, glm::vec3 q2);
float find_closest_point_segment_alpha(glm::vec3 a, glm::vec3 p, glm::vec3 q);
std::pair<glm::vec3, glm::vec3> find_closest_segment_segment(glm::vec3 p1, glm::vec3 q1, glm::vec3 p2, glm::vec3 q2);
glm::vec3 find_closest_point_plane(glm::vec3 q, glm::vec3 p, glm::vec3 n);
bool point_in_triangle(glm::vec3 r, glm::vec3 a, glm::vec3 b, glm::vec3 c);
std::pair<glm::vec3, glm::vec3> find_closest_segment_triangle(glm::vec3 p, glm::vec3 q, glm::vec3 a, glm::vec3 b, glm::vec3 c);

#endif
