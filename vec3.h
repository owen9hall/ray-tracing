#ifndef VEC3_H
#define VEC3_H

class vec3 {
    public:
        double e[3];

        vec3() : e{0, 0, 0} {} // no-args constructor to set the vector (the public field 'e') to 0,0,0 ({} = empty constructor body)
        vec3(double e0, double e1, double e2) : e{e0, e1, e2} {}

        double x() const { return e[0]; } // my_vec.x() --> e[0] | 'const' implies the function wont modify the object (aka vector 'e')
        double y() const { return e[1]; }
        double z() const { return e[2]; }

        vec3 operator-() const { return vec3(-e[0], -e[1], -e[2]); } // -my_vec --> {-e[0], -e[1], -e[2]}
        
        double operator[](int i) const { return e[i]; } // my_vec[1] --> e[1] (a copy of e[1])
        double& operator[](int i) { return e[i]; } // my_vec[1] --> e[1] ( a reference to e[1])

        vec3& operator+=(const vec3& v) { // my_vec += your_vec --> e[0] += f[0], e[1] += f[1], e[2] += f[2]
            e[0] += v.e[0];
            e[1] += v.e[1];
            e[2] += v.e[2];
            return *this;
        }

        vec3& operator*=(double t) { // my_vec *= x --> e[0] *= x, e[1] *= x, e[2] *= x
            e[0] *= t;
            e[1] *= t;
            e[2] *= t;
            return *this;
        }

        vec3& operator/=(double t) {
            return *this *= 1/t;
        }

        double length_squared() const {
            return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
        }

        double length() const {
            return std::sqrt(length_squared());
        }

        bool near_zero() const {
            // returns true if the vector is close to zero in all dimensions
            auto s = 1e-8;
            return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) && (std::fabs(e[2]) < s);
        }

        static vec3 random() {
            // returns a new random vector
            return vec3(random_double(), random_double(), random_double());
        }

        static vec3 random(double min, double max){
            // returns a new random vector within a range
            return vec3(random_double(min, max), random_double(min, max), random_double(min, max));
        }

    };

    using point3 = vec3; // point3 is an alias for vec3, since we are representing a point as a vector

    // utility functions

    inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
        return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
    }

    inline vec3 operator+(const vec3& u, const vec3& v) {
        return vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
    }

    inline vec3 operator-(const vec3& u, const vec3& v) {
        return vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
    }

    inline vec3 operator*(const vec3& u, const vec3& v) {
        return vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
    }

    inline vec3 operator*(double t, const vec3& v) {
        return vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
    }
    
    inline vec3 operator*(const vec3& v, double t) {
        return t * v;
    }

    inline vec3 operator/(const vec3& v, double t) {
        return (1/t) * v;
    }

    inline double dot(const vec3& u, const vec3& v) {
        return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
    }

    inline vec3 cross(const vec3& u, const vec3& v) {
        return vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
            u.e[2] * v.e[0] - u.e[0] * v.e[2],
            u.e[0] * v.e[1] - u.e[1] * v.e[0]);
    }

    inline vec3 unit_vector(const vec3& v) {
        return v / v.length();
    }

    inline vec3 random_unit_vector() {
        // generate random vectors until we get one that is within the unit sphere (effectively giving us vector with random direction)
        while (true) {
            auto p = vec3::random(-1, 1);
            auto lensq = p.length_squared();
            if (1e-160 < lensq && lensq <= 1) // if x^2 + y^2 + z^ 2 <= 1, the vector is on or within the unit sphere
                return p / sqrt(lensq); // normalize the vector
        }
    }

    inline vec3 random_on_hemisphere(const vec3& normal) {
        // return a random unit vector facing outside of the surface of the collision hittable using its normal
        vec3 on_unit_sphere = random_unit_vector();
        if (dot(on_unit_sphere, normal) > 0.0)
            return on_unit_sphere;
        else
            return -on_unit_sphere; // return the inverse if the collision is the wrong direction
    }

    inline vec3 reflect(const vec3& v, const vec3& n) {
        // computes a reflected ray off a polished surface
        return v - 2 * dot(v, n) * n;
    }

    inline vec3 refract(const vec3& uv, const vec3& n, double etai_over_etat) {
        auto cos_theta = std::fmin(dot(-uv, n), 1.0);
        vec3 r_out_perp = etai_over_etat * (uv + cos_theta*n);
        vec3 r_out_parallel = -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
        return r_out_perp + r_out_parallel;
    }

    #endif