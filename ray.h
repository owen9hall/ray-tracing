#ifndef RAY_H
#define RAY_H

#include "vec3.h"

class ray {
    public:
        ray() {} // fields are default-constructed, so orig and dir initialized to {0, 0, 0} vectors (b/c of vec3 default-constructor implementation)

        ray(const point3& origin, const vec3& direction) : orig(origin), dir(direction) {} // calls vec3's copy constructor (C++ compiler creates it automatically), to copy field vals of vec3 args to the fields initialized here

        // const <return type> enforces the reference to be read-only
        const point3& origin() const { return orig; } // returns a ray's origin point3
        const vec3& direction() const { return dir; } // returns a ray's direction vec3

        // returns P(t) for the equation P(t) = A + tb (a point along a ray in 3D space)
        point3 at(double t) const {
            return orig + t*dir;
        }

    private:
        point3 orig;
        vec3 dir;
};

#endif