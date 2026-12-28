#ifndef HITTABLE_H
#define HITTABLE_H

class material; 

class hit_record {
    public:
        point3 p;
        vec3 normal;
        shared_ptr<material> mat;
        double t;
        bool front_face; // true-- ray hits outside of surface, false-- ray hits inside of surface

        void set_face_normal(const ray& r, const vec3& outward_normal) {
            // determines if the ray intersects the surface from the outside or the inside of the surface
            // Note: 'outward_normal' is assumed to have unit length
            front_face = dot(r.direction(), outward_normal) < 0; // positive dot product means vectors same direction, aka surface normal is same direction as ray, so we are inside the surface
            normal = front_face ? outward_normal : -outward_normal;
        }
    };

class hittable {
    public:
        virtual ~hittable() = default; // virtual destructor so any hittable* pointer that is a member object (e.g. sphere, triangle), the child members are properly cleaned up

        virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0; // abstract hit() method that must be implemented by all member classes
};

#endif