/*
 * RGBA8 page rasterizer for Quirewise PDF display lists.
 *
 * v1 covers paths (fills, non-zero/even-odd), rectangular clipping and axial
 * gradients. Text, images and mesh shadings are counted as skipped for now;
 * their ops stay in the display list for higher-level consumers.
 */

#ifndef QUIREWISE_PDF_RASTER_PDF_RASTER_H
#define QUIREWISE_PDF_RASTER_PDF_RASTER_H

#include <stddef.h>
#include <stdint.h>

#include "quirewise/pdf_view/pdf_view.h"
#include "quirewise/types/api.h"
#include "quirewise/types/status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define QUIREWISE_PDF_RASTER_ABI_VERSION 1u

typedef struct QwPdfRasterOptions {
    size_t struct_size;     /* sizeof(QwPdfRasterOptions) */
    double scale;           /* device pixels per PDF point (default 1) */
    double origin_x;        /* page point mapped to device (0, 0) */
    double origin_y;
    uint32_t background;    /* 0xAABBGGRR, default 0xFFFFFFFF (white) */
    size_t max_pixels;      /* budget; 0 = 4096x4096 default */
} QwPdfRasterOptions;

typedef struct QwPdfRasterImage {
    size_t struct_size;     /* sizeof(QwPdfRasterImage) */
    uint8_t *pixels;        /* malloc-owned, RGBA byte order, top-down */
    int width;
    int height;
    size_t bytes;
    size_t ops_applied;
    size_t ops_skipped;
} QwPdfRasterImage;

/* Fills options with the defaults above. */
QW_API QwStatus qw_pdf_raster_options_init(QwPdfRasterOptions *options);

/*
 * Rasterizes page `index` into an RGBA8 image. The page MediaBox (with rotation
 * applied) defines the extent, scaled by options->scale. Locked documents report
 * ERR_SECURITY. Release with qw_pdf_raster_image_free().
 */
QW_API QwStatus qw_pdf_raster_page(const struct QwPdfViewDoc *doc, size_t index,
                                   const QwPdfRasterOptions *options,
                                   QwPdfRasterImage *out_image);

QW_API void qw_pdf_raster_image_free(QwPdfRasterImage *image);

QW_API uint32_t qw_pdf_raster_abi_version(void);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_PDF_RASTER_PDF_RASTER_H */
