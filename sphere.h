#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"

class sphere : public hittable {
    public:
        sphere(const point3& center, double radius) : center(center), radius(std::fmax(0,radius)) {
            // TODO: initialize the material pointer `mat`
        }

        // given a ray and allowed range of t values, the method determines if the ray hits the sphere at a valid t, and if so, save the surface normal (+ other details) into rec
        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            vec3 oc = center - r.origin(); // offset from the ray origin to sphere, represents C - Q
            // compute quadratic formula
            auto a = r.direction().length_squared();
            auto h = dot(r.direction(), oc);
            auto c = oc.length_squared() - radius * radius;
            auto discriminant = h * h - a * c;

            if (discriminant < 0) // ray doesnt touch the sphere
                return false;
            
            auto sqrtd = std::sqrt(discriminant);

            auto root = (h - sqrtd) / a; // since its +-, subtracting will give the smaller root, aka the closest intersection point
            if (!ray_t.surrounds(root)) {
                root = (h + sqrtd) / a; // get the larger root if smaller one out of t range
                if (!ray_t.surrounds(root))
                    return false; // if both out of t range, return no hit
            }

            rec.t = root; // save the t distance along the ray where the intersection occurred
            rec.p = r.at(rec.t); // save the 3D point along the ray where the intersection occurred -- P(t) 
            
            vec3 outward_normal = (rec.p - center) / radius; // get the surface normal unit vector (using the sphere math shortcut)
            rec.set_face_normal(r, outward_normal); // save the face normal using the function to flip direction if inside the surface
            rec.mat = mat;
           
            return true;
        }

    private:
        point3 center;
        double radius;
        shared_ptr<material> mat;
};

#endif