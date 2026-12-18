#pragma once

// 三次元ベクトル
struct Vector3
{
    float x;
    float y;
    float z;
};

// ベクトルの合成
Vector3 add(const Vector3 &left, const Vector3 &right);

// ベクトルの差
Vector3 subtract(const Vector3 &left, const Vector3 &right);

// ベクトルの差（a-b）
Vector3 operator-(const Vector3 &left, const Vector3 &right);

// ベクトルのスカラー倍
Vector3 scale(const Vector3 &vector, float factor);

// ベクトルの内積
float dot(const Vector3 &left, const Vector3 &right);

// ベクトルの外積
Vector3 cross(const Vector3 &left, const Vector3 &right);

// ベクトルの長さ
float length(const Vector3 &vector);

// ベクトルの正規化
Vector3 normalize(const Vector3 &vector);