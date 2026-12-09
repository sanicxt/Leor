#pragma once

// Parametric outlines for the eyes and mouth, in face-local pixels
// (origin at the face centre, y down). The engine projects them in 3D.

#include "leor/face_raster.hpp"

#include <cstdint>

namespace leor {

// Eye shape. One rounded, sloped box that two deformations bend into
// other eye types:
//   bend  > 0 arches the eye up (closed happy "^"), < 0 cups it down ("u").
//         The thickness is kept along the curve, like bending a strip.
//   fold  > 0 pushes the middle of the eye inward, turning a thin upright
//         bar into a chevron (">" for the left eye; the right is mirrored).
//   shine is the thickness of a clear highlight band near the top.
enum EyeParam : uint8_t {
  kOx, kOy,      // centre offset
  kH, kW,        // size
  kSt, kSb,      // top / bottom edge slope (fraction of height)
  kRt, kRb,      // top / bottom corner radius
  kBend, kFold,  // deformations (px)
  kShine,        // highlight band thickness (px)
  kEyeParams
};

struct EyeShape {
  float p[kEyeParams];
  float operator[](int i) const { return p[i]; }
};

enum MouthShape : int8_t {
  MOUTH_SMILE = 0,
  MOUTH_FROWN,
  MOUTH_OPEN,
  MOUTH_OOO,
  MOUTH_FLAT,
  MOUTH_W,  // UwU cat mouth
  MOUTH_D,  // XD open mouth
  MOUTH_SMIRK,
  MOUTH_ZIGZAG,
  MOUTH_O,  // large open circle
  MOUTH_COUNT
};

// Eye outline centred on (cx, cy) plus the shape's own offset.
void build_eye(Path& path, const EyeShape& s, float cx, float cy);
// Highlight band for kShine > 0; leaves the path empty otherwise.
void build_eye_shine(Path& path, const EyeShape& s, float cx, float cy);
// Mouth of the given width with its top centre at (ax, ay).
void build_mouth(Path& path, int shape, float width, float open, float ax, float ay);

// Dizzy spiral: a stroked Archimedean spiral from the centre out to
// `radius`, rotated by `angle` and turning clockwise when dir > 0.
void add_spiral(Path& path, float cx, float cy, float radius, float angle, float dir, float width);
// Four-pointed sparkle star of outer radius r.
void add_star(Path& path, float cx, float cy, float r);

// cos/sin for 0..180 degrees in 15 degree steps (13 entries).
const Vec2* half_circle();

}  // namespace leor
