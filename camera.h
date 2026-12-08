#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
/*
    Two jobs:
        1) construct and dispatch rays into the world
        2) use the results of these rays to construct the rendered image
*/
class camera {
    public:
        double aspect_ratio = 1.0;
        int image_width = 100;

        void render(const hittable& world) {
            initialize();

            // render image
            std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

            for (int j = 0; j < image_height; j++) {
                std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
                for (int i = 0; i < image_width; i++) {
                    auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v); // center of each pixel as we iterate
                    auto ray_direction = pixel_center - center; // a vector representing the direction of the ray by subtracting the camera point from the pixel point
                    ray r(center, ray_direction); // define a ray from the camera in the direction

                    color pixel_color = ray_color(r, world); // get the resulting color of the ray
                    write_color(std::cout, pixel_color); // write the color in ppm format
                }
            }

            std::clog << "\rDone.                   \n";
        }

    private:
        int    image_height;   // Rendered image height
        point3 center;         // Camera center
        point3 pixel00_loc;    // Location of pixel 0, 0
        vec3   pixel_delta_u;  // Offset to pixel to the right
        vec3   pixel_delta_v;  // Offset to pixel below

        void initialize() {
            // calculate image height based on aspect ratio (min 1)
            image_height = int(image_width / aspect_ratio);
            image_height = (image_height < 1) ? 1 : image_height;

            center = point3(0, 0, 0); // eye point is the origin 0,0,0
            
            auto focal_length = 1.0; // distance from eye point to viewport
            auto viewport_height = 2.0; // height of viewport in world units (not pixels)
            auto viewport_width = viewport_height * (double(image_width) / image_height); // ensures viewport is same aspect ratio as image

             // vectors that trace viewport edges (to help us calculate pixel positions in viewport)
            auto viewport_u = vec3(viewport_width, 0, 0); // vector spanning x axis
            auto viewport_v = vec3(0, -viewport_height, 0); // inverse because world y-axis and pixel-axis is flipped

            // calculate the spacing between each pixel according to the size of viewport and image
            pixel_delta_u = viewport_u / image_width;
            pixel_delta_v = viewport_v / image_height;

             // calculate upper left pixel location (pixel 00) to then lay out each pixel relative to it
            auto viewport_upper_left = center - vec3(0, 0, focal_length) - viewport_u / 2 - viewport_v / 2; // subtract half the length of each vector to translate from the center of the viewport to upper left edge
            // 0.5 inset of the pixel spacing so that we fire rays through the center of each rectangle of the viewport grid
            pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        
        }

        color ray_color(const ray& r, const hittable& world) const {
            // returns the resulting pixel color of a ray cast in the world (list of all hittable objects)
            hit_record rec;

            if (world.hit(r, interval(0, infinity), rec)) { // take a ray and see if it hits anywhere in the world
                return 0.5 * (rec.normal + color(1,1,1));
            }

            // simple gradient
            vec3 unit_direction = unit_vector(r.direction());
            auto a = 0.5 * (unit_direction.y() + 1.0);
            return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
        }
};

#endif