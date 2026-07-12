#include <math_helper.h>

bool is_close(float a, float b) {
    return std::fabs(a - b) < EPSILON;
}
bool is_greater(float a, float b) {
    return a > b + EPSILON;
}
bool is_less(float a, float b) {
    return a < b - EPSILON;
}


std::pair<float, float> find_closest_line_line_alpha(glm::vec3 p1, glm::vec3 q1, glm::vec3 p2, glm::vec3 q2) {
    glm::vec3 d1 {q1 - p1};
    glm::vec3 d2 {q2- p2};
    glm::vec3 r {p1 - p2};
    
    float a {glm::dot(d1, d1)};
    float b {glm::dot(d1, d2)};
    float c {glm::dot(d1, r)};
    float e {glm::dot(d2, d2)};
    float f {glm::dot(d2, r)};

    float d {a * e - b * b};

    if (is_close(a, 0.f) && is_close(e, 0.f)) {
        return {0.f, 0.f};
    }
    if (is_close(a, 0.f)) {
        return {0.f, f/e};
    }
    if (is_close(e, 0.f)) {
        return {-c/a, 0.f};      }

    if (is_close(d, 0.f)) {
        return {0.f, f/e};
    }

    return {(b * f - c * e)/d, (a * f - b * c)/d};
}

float find_closest_point_segment_alpha(glm::vec3 a, glm::vec3 p, glm::vec3 q) {
    glm::vec3 d {q - p};

    float dem {glm::dot(d, d)};

    if (is_close(dem, 0.f)) {
        return 0.f;
    }

    float t {(glm::dot(a - p, d))/dem};

    return glm::clamp(t, 0.f, 1.f);
}

std::pair<glm::vec3, glm::vec3> find_closest_segment_segment(glm::vec3 p1, glm::vec3 q1, glm::vec3 p2, glm::vec3 q2) {
    glm::vec3 d1 {q1 - p1};
    glm::vec3 d2 {q2 - p2};

    float t {};
    float s {};

    std::pair<float, float> line_line {find_closest_line_line_alpha(p1, q1, p2, q2)};
    t = line_line.first;
    s = line_line.second;
    
    if ((t >= 0.f && t <= 1.f && s >= 0.f && s <= 1.f)) {
        return {p1 + t * d1, p2 + s * d2};
    }
    
    if ((s < 0.f || s > 1.f) && t > 0.f && t < 1.f) {
        s = glm::clamp(s, 0.f, 1.f);
        t = find_closest_point_segment_alpha(p2 + s * d2, p1, q1);
    } else if ((t < 0.f || t > 1.f) && s > 0.f && s < 1.f) {
        t = glm::clamp(t, 0.f, 1.f);
        s = find_closest_point_segment_alpha(p1 + t * d1, p2, q2);
    } else if ((s < 0.f || s > 1.f) && (t < 0.f || t > 1.f)) {
        t = glm::clamp(t, 0.f, 1.f);
        s = find_closest_point_segment_alpha(p1 + t * d1, p2, q2);

        if (is_close(s, 0.f) || is_close(s, 1.f)) {
            t = find_closest_point_segment_alpha(p2 + s * d2, p1, q1);
        }
    }

    return {p1 + t * d1, p2 + s * d2};
}

glm::vec3 find_closest_point_plane(glm::vec3 q, glm::vec3 p, glm::vec3 n) {
    n = glm::normalize(n);

    return q - (glm::dot(n, q - p)) * n;
}

bool point_in_triangle(glm::vec3 r, glm::vec3 a, glm::vec3 b, glm::vec3 c) {


    glm::vec3 n = glm::cross(b - a, c - a); // triangle normal (unnormalized)

    // Check that r is on the same side of each edge as the opposite vertex
    if (glm::dot(glm::cross(b - a, r - a), n) < 0.f) return false;
    if (glm::dot(glm::cross(c - b, r - b), n) < 0.f) return false;
    if (glm::dot(glm::cross(a - c, r - c), n) < 0.f) return false;

    return true;
}


std::pair<glm::vec3, glm::vec3> find_closest_segment_triangle(glm::vec3 p, glm::vec3 q, glm::vec3 a, glm::vec3 b, glm::vec3 c) {
    std::pair<glm::vec3, glm::vec3>* closest_pair {};
    float closest_length {};
    float temp_length {};

    std::pair<glm::vec3, glm::vec3> pq_ab {find_closest_segment_segment(p, q, a, b)};
    closest_pair = &pq_ab;
    closest_length = glm::length(closest_pair->second - closest_pair->first);

    std::pair<glm::vec3, glm::vec3> pq_bc {find_closest_segment_segment(p, q, b, c)};
    temp_length = glm::length(pq_bc.first - pq_bc.second);
    if (temp_length < closest_length) {
        closest_pair = &pq_bc;
        closest_length = temp_length;
    }

    std::pair<glm::vec3, glm::vec3> pq_ac {find_closest_segment_segment(p, q, a, c)};
    temp_length = glm::length(pq_ac.second - pq_ac.first);
    if (temp_length < closest_length) {
        closest_pair = &pq_ac;
        closest_length = temp_length;
    }

    glm::vec3 n {glm::cross(b - a, c - a)};

    std::pair<glm::vec3, glm::vec3> p_abc {p, find_closest_point_plane(p, a, n)};
    if (point_in_triangle(p_abc.second, a, b, c)) {
        temp_length = glm::length(p_abc.second - p_abc.first);
        if (temp_length < closest_length) {
            closest_pair = &p_abc;
            closest_length = temp_length;
        }
    }

    std::pair<glm::vec3, glm::vec3> q_abc {q, find_closest_point_plane(q, a, n)};
    if (point_in_triangle(q_abc.second, a, b, c)) {
        temp_length = glm::length(q_abc.second - q_abc.first);
        if (temp_length < closest_length) {
            closest_pair = &q_abc;
            closest_length = temp_length;
        }
    }

    return *closest_pair;
}
