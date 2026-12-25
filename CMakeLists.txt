# ===== プロジェクト設定 =====

# 使用する最低バージョン
cmake_minimum_required(VERSION 3.20)

# プロジェクト名と使用する言語
project(TinySimulator LANGUAGES CXX)

# c++ の規格
set(CMAKE_CXX_STANDARD 17)

# Visual Studio の時は UTF-8 として読ませる
if(MSVC)
    add_compile_options(/utf-8)
endif()



# ===== ビルド =====

# コードをライブラリにまとめる
add_library(math_utils
    src/math/math_utils.cpp src/math/vector3.cpp src/math/matrix4.cpp src/math/quaternion.cpp
    src/render/camera.cpp src/render/image.cpp src/render/depth_buffer.cpp src/render/ppm.cpp src/render/rasterizer.cpp src/render/projection.cpp src/render/clipping.cpp src/render/draw_mesh.cpp
    src/scene/scene_object.cpp src/scene/mesh.cpp src/scene/clock.cpp)

# ヘッダーを簡単に見つけられるようにする
target_include_directories(math_utils PUBLIC src)

# 三角形を描いて PPM に保存するプログラムを作る
add_executable(rasterizer src/main.cpp)
target_link_libraries(rasterizer PRIVATE math_utils)

# 親子の立方体が動く連続画像を PPM に保存するプログラムを作る
add_executable(animation src/animation_main.cpp)
target_link_libraries(animation PRIVATE math_utils)

# テスト用のプログラムを作る
add_executable(test_math_utils tests/math/test_math_utils.cpp)
add_executable(test_vector3 tests/math/test_vector3.cpp)
add_executable(test_matrix4 tests/math/test_matrix4.cpp)
add_executable(test_quaternion tests/math/test_quaternion.cpp)
add_executable(test_camera tests/render/test_camera.cpp)
add_executable(test_image tests/render/test_image.cpp)
add_executable(test_depth_buffer tests/render/test_depth_buffer.cpp)
add_executable(test_ppm tests/render/test_ppm.cpp)
add_executable(test_rasterizer tests/render/test_rasterizer.cpp)
add_executable(test_projection tests/render/test_projection.cpp)
add_executable(test_clipping tests/render/test_clipping.cpp)
add_executable(test_draw_mesh tests/render/test_draw_mesh.cpp)
add_executable(test_scene_object tests/scene/test_scene_object.cpp)
add_executable(test_mesh tests/scene/test_mesh.cpp)
add_executable(test_clock tests/scene/test_clock.cpp)

# ライブラリと繋ぐ
target_link_libraries(test_math_utils PRIVATE math_utils)
target_link_libraries(test_vector3 PRIVATE math_utils)
target_link_libraries(test_matrix4 PRIVATE math_utils)
target_link_libraries(test_quaternion PRIVATE math_utils)
target_link_libraries(test_camera PRIVATE math_utils)
target_link_libraries(test_image PRIVATE math_utils)
target_link_libraries(test_depth_buffer PRIVATE math_utils)
target_link_libraries(test_ppm PRIVATE math_utils)
target_link_libraries(test_rasterizer PRIVATE math_utils)
target_link_libraries(test_projection PRIVATE math_utils)
target_link_libraries(test_clipping PRIVATE math_utils)
target_link_libraries(test_draw_mesh PRIVATE math_utils)
target_link_libraries(test_scene_object PRIVATE math_utils)
target_link_libraries(test_mesh PRIVATE math_utils)
target_link_libraries(test_clock PRIVATE math_utils)

# テストを有効にする
enable_testing()

# テスト用プログラムをテストとして登録する
add_test(NAME test_math_utils COMMAND test_math_utils)
add_test(NAME test_vector3 COMMAND test_vector3)
add_test(NAME test_matrix4 COMMAND test_matrix4)
add_test(NAME test_quaternion COMMAND test_quaternion)
add_test(NAME test_camera COMMAND test_camera)
add_test(NAME test_image COMMAND test_image)
add_test(NAME test_depth_buffer COMMAND test_depth_buffer)
add_test(NAME test_ppm COMMAND test_ppm)
add_test(NAME test_rasterizer COMMAND test_rasterizer)
add_test(NAME test_projection COMMAND test_projection)
add_test(NAME test_clipping COMMAND test_clipping)
add_test(NAME test_draw_mesh COMMAND test_draw_mesh)
add_test(NAME test_scene_object COMMAND test_scene_object)
add_test(NAME test_mesh COMMAND test_mesh)
add_test(NAME test_clock COMMAND test_clock)