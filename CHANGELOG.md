# Changelog

## 0.3.0 - 2026-12-09

- JPEG images: `image/jpeg` payloads are decoded with quirewise-jpeg and
  sampled like raw images, so DCT images from real PDFs now render. Adds a
  fixture, unit test and golden.


## 0.2.0 - 2026-12-09

- Image drawing for raw samples: 8-bit gray/RGB/CMYK Image XObjects and
  inline images are placed through the unit-square CTM with nearest sampling
  and clip coverage. Encoded JPEG/JP2 payloads still count as skipped.


## 0.1.1 - 2026-12-09

- Structural pixel golden: pdfrasterdump + pdf_raster_golden.py with tolerant
  comparison; SET_TRANSFORM counts as applied rather than skipped.

## 0.1.0 - 2026-12-09

- First cut of the RGBA8 rasterizer: path fills (non-zero / even-odd), adaptive
  curve flattening, rectangular clip masks, graphics state (q/Q, fill colour),
  axial gradients with ramp stops, CropBox extent, pixel budget and the locked
  document error. Text, images, strokes, radial/mesh shadings are counted as
  skipped for now. ABI 1.
