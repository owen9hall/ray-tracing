#include "color.h"
#include "vec3.h"
#include "ray.h"

#include <iostream>

double hit_sphere(const point3& center, double radius, const ray& r) {
    vec3 oc = center - r.origin(); // offset from the ray origin to sphere, represents C - Q
    // compute quadratic formula
    auto a = dot(r.direction(), r.direction());
    auto b = -2.0 * dot(r.direction(), oc);
    auto c = dot(oc, oc) - radius * radius;
    auto discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return -1.0;
    } else {
        return (-b - std::sqrt(discriminant)) / (2.0 * a); // use the quadratic formula to solve for t (aka what point along the ray does it intersect with the sphere)
    }
}


// placeholder function that returns the resulting pixel color of a ray cast
color ray_color(const ray& r) {
    auto t = hit_sphere(point3(0,0,-1), 0.5, r);
    if (t > 0.0) {
        vec3 N = unit_vector(r.at(t) - vec3(0,0,-1)); // we calculate the unit vector of the surface normal from the origin of the sphere to the ray's intersection point on the surface (t)
        return 0.5 * color(N.x() + 1, N.y() + 1, N.z() + 1); // x, y, z are between -1 and 1 so we convert to 0-1 so we can represent each as a color
    }

    // simple gradient
    vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
}

int main() {
    
    //image
    auto aspect_ratio = 16.0 / 9.0;
    int image_width = 400;

    // calculate image height based on aspect ratio (min 1)
    int image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    //camera
    auto focal_length = 1.0; // distance from eye point to viewport
    auto viewport_height = 2.0; // height of viewport in world units (not pixels)
    auto viewport_width = viewport_height * (double(image_width) / image_height); // ensures viewport is same aspect ratio as image
    auto camera_center = point3(0, 0, 0); // eye point is the origin 0,0,0

    // vectors that trace viewport edges (to help us calculate pixel positions in viewport)
    auto viewport_u = vec3(viewport_width, 0, 0); // vector spanning x axis
    auto viewport_v = vec3(0, -viewport_height, 0); // inverse because world y-axis and pixel-axis is flipped

    // calculate the spacing between each pixel according to the size of viewport and image
    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;

    // calculate upper left pixel location (pixel 00) to then lay out each pixel relative to it
    auto viewport_upper_left = camera_center - vec3(0, 0, focal_length) - viewport_u / 2 - viewport_v / 2; // subtract half the length of each vector to translate from the center of the viewport to upper left edge
    // 0.5 inset of the pixel spacing so that we fire rays through the center of each rectangle of the viewport grid
    auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

    // render image
    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; i++) {
            auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v); // center of each pixel as we iterate
            auto ray_direction = pixel_center - camera_center; // a vector representing the direction of the ray by subtracting the camera point from the pixel point
            ray r(camera_center, ray_direction); // define a ray from the camera in the direction

            color pixel_color = ray_color(r); // get the resulting color of the ray
            write_color(std::cout, pixel_color); // write the color in ppm format
        }
    }

    std::clog << "\rDone.                   \n";
}