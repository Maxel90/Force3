//
// Created by ismail on 11/24/2026.
//

#include "svg.h"
#include <librsvg/rsvg.h>
#include <cairo/cairo.h>
#include <vector>
#include <algorithm>
#include <iostream>

bool loadSVG(sf::Texture& texture, const std::string& filepath, unsigned int targetWidth, unsigned int targetHeight) {
    GError* error = nullptr;
    RsvgHandle* handle = rsvg_handle_new_from_file(filepath.c_str(), &error);
    if (!handle) {
        std::cerr << "Erreur librsvg sur " << filepath << " : " << (error ? error->message : "inconnu") << std::endl;
        if (error) g_error_free(error);
        return false;
    }

    gdouble svgW = 0.0, svgH = 0.0;
    if (!rsvg_handle_get_intrinsic_size_in_pixels(handle, &svgW, &svgH) || svgW <= 0 || svgH <= 0) {
        svgW = static_cast<gdouble>(targetWidth);
        svgH = static_cast<gdouble>(targetHeight);
    }

    double scale = std::min(static_cast<double>(targetWidth) / svgW, static_cast<double>(targetHeight) / svgH);
    unsigned int finalW = static_cast<unsigned int>(svgW * scale);
    unsigned int finalH = static_cast<unsigned int>(svgH * scale);

    cairo_surface_t* surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, finalW, finalH);
    cairo_t* cr = cairo_create(surface);

    RsvgRectangle viewport = {0.0, 0.0, static_cast<double>(finalW), static_cast<double>(finalH)};
    rsvg_handle_render_document(handle, cr, &viewport, &error);

    cairo_surface_flush(surface);
    unsigned char* src = cairo_image_surface_get_data(surface);
    int stride = cairo_image_surface_get_stride(surface);

    // Conversion ARGB pré-multiplié (Cairo) -> RGBA droit (SFML)
    std::vector<sf::Uint8> pixels(finalW * finalH * 4, 0);
    for (unsigned int y = 0; y < finalH; ++y) {
        const uint32_t* row = reinterpret_cast<const uint32_t*>(src + y * stride);
        for (unsigned int x = 0; x < finalW; ++x) {
            uint32_t argb = row[x];
            sf::Uint8 a = (argb >> 24) & 0xFF;
            sf::Uint8 r = (argb >> 16) & 0xFF;
            sf::Uint8 g = (argb >> 8)  & 0xFF;
            sf::Uint8 b =  argb        & 0xFF;

            size_t idx = (y * finalW + x) * 4;
            if (a > 0) {
                pixels[idx + 0] = static_cast<sf::Uint8>(std::min(255, (r * 255) / a));
                pixels[idx + 1] = static_cast<sf::Uint8>(std::min(255, (g * 255) / a));
                pixels[idx + 2] = static_cast<sf::Uint8>(std::min(255, (b * 255) / a));
            }
            pixels[idx + 3] = a;
        }
    }

    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    g_object_unref(handle);

    texture.create(finalW, finalH);
    texture.update(pixels.data());
    texture.setSmooth(true);
    return true;
}