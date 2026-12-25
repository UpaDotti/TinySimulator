#pragma once
#include "math/matrix4.h"
#include "render/depth_buffer.h"
#include "render/image.h"
#include "scene/mesh.h"

// メッシュを1つ、画像と深度バッファに描く
// world は物体のワールド行列、near は projection を作ったときと同じ値を渡す
void draw_mesh(Image &image, DepthBuffer &depth_buffer, const Mesh &mesh, const Matrix4 &world, const Matrix4 &view, const Matrix4 &projection, float near);
