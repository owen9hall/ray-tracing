#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
/*
    Two jobs:
        1) construct and dispatch rays into the world
        2) use the results of these rays to construct the rendered image
*/
class camera {
    public:
        double aspect_ratio = 1.0;
        int image_width = 100;
        int samples_per_pixel; // count of random samples for each pixel
        int max_depth = 10; // max number of ray bounces (to avoid too long recursion)

        double vfov = 90;
        point3 lookfrom = point3(0,0,0);   // Point camera is looking from
        point3 lookat   = point3(0,0,-1);  // Point camera is looking at
        vec3   vup      = vec3(0,1,0);     // Camera-relative "up" direction

        void render(const hittable& world) {
            initialize();

            // render image
            std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

            for (int j = 0; j < image_height; j++) {
                std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
                for (int i = 0; i < image_width; i++) {
                    color pixel_color(0,0,0);
                    for (int sample = 0; sample < samples_per_pixel; sample++) {
                        // collect random samples for each pixel (for anti-aliasing)
                        ray r = get_ray(i, j);
                        pixel_color += ray_color(r, max_depth, world); // sum all of the ray colors first
                    }
                    write_color(std::cout, pixel_samples_scale * pixel_color); // write the color (which is the average of out color sum
                }
            }

            std::clog << "\rDone.                   \n";
        }

    private:
        int    image_height;   // Rendered image height
        double pixel_samples_scale; // color scale factor for a sum of pixel samples
        point3 center;         // Camera center
        point3 pixel00_loc;    // Location of pixel 0, 0
        vec3   pixel_delta_u;  // Offset to pixel to the right
        vec3   pixel_delta_v;  // Offset to pixel below
        vec3   u, v, w;     

        void initialize() {
            // calculate image height based on aspect ratio (min 1)
            image_height = int(image_width / aspect_ratio);
            image_height = (image_height < 1) ? 1 : image_height;

            pixel_samples_scale = 1.0 / samples_per_pixel; // is the fractional count of the number of sampled pixels (so we can compute average color)

            center = lookfrom; // eye point is the origin (usually 0,0,0)
            
            auto focal_length = (lookfrom - lookat).length(); // distance from eye point to viewport
            auto theta = degrees_to_radians(vfov);
            auto h = std::tan(theta/2);
            auto viewport_height = 2 * h * focal_length;
            auto viewport_width = viewport_height * (double(image_width) / image_height); // ensures viewport is same aspect ratio as image

            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w, u);

            // vectors that trace viewport edges (to help us calculate pixel positions in viewport)
            vec3 viewport_u = viewport_width * u; // vector spanning x axis
            vec3 viewport_v = viewport_height * -v; // inverse because world y-axis and pixel-axis is flipped

            // calculate the spacing between each pixel according to the size of viewport and image
            pixel_delta_u = viewport_u / image_width;
            pixel_delta_v = viewport_v / image_height;

             // calculate upper left pixel location (pixel 00) to then lay out each pixel relative to it
            auto viewport_upper_left = center - (focal_length * w) - viewport_u / 2 - viewport_v / 2; // subtract half the length of each vector to translate from the center of the viewport to upper left edge
            // 0.5 inset of the pixel spacing so that we fire rays through the center of each rectangle of the viewport grid
            pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        
        }

        ray get_ray(int i, int j) const {
            // construct a camera ray originating from the origin and directed at randomly samples point around pixel location i, j

            auto offset = sample_square();
            auto pixel_sample = pixel00_loc + ((i + offset.x()) * pixel_delta_u) + ((j + offset.y()) * pixel_delta_v);
            auto ray_origin = center;
            auto ray_direction = pixel_sample - ray_origin;

            return ray(ray_origin, ray_direction);
        }

        vec3 sample_square() const {
            // returns the vector to a random point in the [-.5,-.5]-[+.5,+.5] unit square
            return vec3(random_double() - 0.5, random_double() - 0.5, 0);
        }

        color ray_color(const ray& r, int depth, const hittable& world) const {
            // returns the resulting pixel color of a ray cast in the world (list of all hittable objects)
            if (depth <= 0)
                // no more light gathered if ray bounce limit reached
                return color(0,0,0);
            hit_record rec;

            if (world.hit(r, interval(0.001, infinity), rec)) { 
                // take a ray and see if it hits anywhere in the world
                ray scattered;
                color attenuation;
                if (rec.mat->scatter(r, rec, attenuation, scattered))
                    // material absorbs attenuation % of light, so each bounce we take attenuation % of the color, and then recurse to see what the reflected ray hits
                    return attenuation * ray_color(scattered, depth-1, world);
                return color(0,0,0);
            }

            // simple gradient
            vec3 unit_direction = unit_vector(r.direction());
            auto a = 0.5 * (unit_direction.y() + 1.0);
            return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
        }
};

#endif