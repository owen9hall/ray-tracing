#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"

class hit_record {
    public:
        point3 p;
        vec3 normal;
        double t;
};

class hittable {
    public:
        virtual ~hittable() = default; // virtual destructor so any hittable* pointer that is a member object (e.g. sphere, triangle), the child members are properly cleaned up

        virtual bool hit(const ray& r, double ray_tmin, double ray_tmax, hit_record& rec) const = 0; // abstract hit() method that must be implemented by all member classes
};

#endif