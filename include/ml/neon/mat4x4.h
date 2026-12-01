/**
 * ml - simple header-only mathematics library
 *
 * 4d matrix implementation using ARM NEON intrinsics (ARMv8).
 *
 * \author Felix Lubbe
 * \copyright Copyright (c) 2026
 * \license Distributed under the MIT software license (see accompanying LICENSE.txt).
 */

#include <optional>

namespace ml
{

namespace simd
{

/* validate vec4 definition. */
static_assert(std::is_same<vec4, ml::simd::vec4>::value,
              "ml::simd::mat4x4 needs vec4 to match ml::simd::vec4");

/** 4x4 matrix */
struct mat4x4
{
    vec4 rows[4];

    mat4x4()
    : rows{vec4::zero(), vec4::zero(), vec4::zero(), vec4::zero()}
    {
    }

    mat4x4(const vec4& row0, const vec4& row1, const vec4& row2, const vec4& row3)
    : rows{row0, row1, row2, row3}
    {
    }

    mat4x4(const mat4x4&) = default;
    mat4x4(mat4x4&&) = default;

    mat4x4& operator=(const mat4x4&) = default;

    /* matrix-matrix operations. */
    mat4x4 operator+(const mat4x4& m) const
    {
        return {
          rows[0] + m.rows[0],
          rows[1] + m.rows[1],
          rows[2] + m.rows[2],
          rows[3] + m.rows[3]};
    }
    mat4x4 operator-(const mat4x4& m) const
    {
        return {
          rows[0] - m.rows[0],
          rows[1] - m.rows[1],
          rows[2] - m.rows[2],
          rows[3] - m.rows[3]};
    }
    mat4x4 operator-() const
    {
        return {-rows[0], -rows[1], -rows[2], -rows[3]};
    }
    mat4x4 operator*(const mat4x4& m) const
    {
        mat4x4 res;
        for(int i = 0; i < 4; ++i)
        {
            res.rows[i].data = matmul_row(rows[i], m);
        }
        return res;
    }

    /* matrix-vector multiplication. */
    vec4 operator*(const vec4& v) const
    {
        const mat4x4 transposed_matrix = transposed();
        float32x4_t result = vmulq_n_f32(transposed_matrix.rows[0].data, vgetq_lane_f32(v.data, 0));
        result = vmlaq_n_f32(result, transposed_matrix.rows[1].data, vgetq_lane_f32(v.data, 1));
        result = vmlaq_n_f32(result, transposed_matrix.rows[2].data, vgetq_lane_f32(v.data, 2));
        result = vmlaq_n_f32(result, transposed_matrix.rows[3].data, vgetq_lane_f32(v.data, 3));
        return vec4{result};
    }

    /* scaling */
    mat4x4 operator*(float s) const
    {
        return {rows[0] * s, rows[1] * s, rows[2] * s, rows[3] * s};
    }

    /* assignments */
    mat4x4& operator+=(const mat4x4& m)
    {
        *this = *this + m;
        return *this;
    }

    mat4x4& operator-=(const mat4x4& m)
    {
        *this = *this - m;
        return *this;
    }

    mat4x4& operator*=(const mat4x4& m)
    {
        *this = *this * m;
        return *this;
    }

    mat4x4& operator*=(float s)
    {
        *this = *this * s;
        return *this;
    }
    mat4x4& operator/=(float s)
    {
        *this = *this * (1.0f / s);
        return *this;
    }

    /* exact comparisons */
    bool operator==(const mat4x4& m) const
    {
        return rows[0] == m.rows[0] && rows[1] == m.rows[1] && rows[2] == m.rows[2] && rows[3] == m.rows[3];
    }
    bool operator!=(const mat4x4& m) const
    {
        return rows[0] != m.rows[0] || rows[1] != m.rows[1] || rows[2] != m.rows[2] || rows[3] != m.rows[3];
    }

    /* matrix transformations */
    void transpose()
    {
        const float32x4x2_t t0 = vtrnq_f32(rows[0].data, rows[1].data);
        const float32x4x2_t t1 = vtrnq_f32(rows[2].data, rows[3].data);

        rows[0].data = vcombine_f32(vget_low_f32(t0.val[0]), vget_low_f32(t1.val[0]));
        rows[1].data = vcombine_f32(vget_low_f32(t0.val[1]), vget_low_f32(t1.val[1]));
        rows[2].data = vcombine_f32(vget_high_f32(t0.val[0]), vget_high_f32(t1.val[0]));
        rows[3].data = vcombine_f32(vget_high_f32(t0.val[1]), vget_high_f32(t1.val[1]));
    }

    mat4x4 transposed() const
    {
        mat4x4 m{*this};
        m.transpose();
        return m;
    }

    float determinant() const
    {
        const float m00 = rows[0].x, m01 = rows[0].y, m02 = rows[0].z, m03 = rows[0].w;
        const float m10 = rows[1].x, m11 = rows[1].y, m12 = rows[1].z, m13 = rows[1].w;
        const float m20 = rows[2].x, m21 = rows[2].y, m22 = rows[2].z, m23 = rows[2].w;
        const float m30 = rows[3].x, m31 = rows[3].y, m32 = rows[3].z, m33 = rows[3].w;

        const float s0 = m00 * m11 - m10 * m01;
        const float s1 = m00 * m12 - m10 * m02;
        const float s2 = m00 * m13 - m10 * m03;
        const float s3 = m01 * m12 - m11 * m02;
        const float s4 = m01 * m13 - m11 * m03;
        const float s5 = m02 * m13 - m12 * m03;

        const float c5 = m22 * m33 - m32 * m23;
        const float c4 = m21 * m33 - m31 * m23;
        const float c3 = m21 * m32 - m31 * m22;
        const float c2 = m20 * m33 - m30 * m23;
        const float c1 = m20 * m32 - m30 * m22;
        const float c0 = m20 * m31 - m30 * m21;

        return s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
    }

    bool invert()
    {
        mat4x4 inv;
        float det;

        if(!inverse(&inv, &det))
        {
            return false;
        }

        *this = inv;
        return true;
    }

    std::optional<mat4x4> inverse() const
    {
        mat4x4 result{*this};

        if(!result.invert())
        {
            return std::nullopt;
        }

        return result;
    }

    /* access. */
    vec4& operator[](int c)
    {
        assert(c >= 0 && c < 4);
        return rows[c];
    }
    vec4 operator[](int c) const
    {
        assert(c >= 0 && c < 4);
        return rows[c];
    }

    /* special matrices. */
    static mat4x4 identity()
    {
        return {
          {1.0f, 0.0f, 0.0f, 0.0f},
          {0.0f, 1.0f, 0.0f, 0.0f},
          {0.0f, 0.0f, 1.0f, 0.0f},
          {0.0f, 0.0f, 0.0f, 1.0f}};
    }

    static mat4x4 one()
    {
        return mat4x4{vec4::one(), vec4::one(), vec4::one(), vec4::one()};
    }

    static mat4x4 zero()
    {
        return mat4x4{vec4::zero(), vec4::zero(), vec4::zero(), vec4::zero()};
    }

private:
    /* Multiply a row by matrix m: result = row * m (as SIMD). */
    static float32x4_t matmul_row(vec4 row, const mat4x4& m)
    {
        const float32x4_t mat0 = m.rows[0].data;
        const float32x4_t mat1 = m.rows[1].data;
        const float32x4_t mat2 = m.rows[2].data;
        const float32x4_t mat3 = m.rows[3].data;

        float32x4_t result = vmulq_n_f32(mat0, vgetq_lane_f32(row.data, 0));
        result = vmlaq_n_f32(result, mat1, vgetq_lane_f32(row.data, 1));
        result = vmlaq_n_f32(result, mat2, vgetq_lane_f32(row.data, 2));
        result = vmlaq_n_f32(result, mat3, vgetq_lane_f32(row.data, 3));

        return result;
    }

    /**
     * Calculate the inverse and determinant of a matrix.
     * Based on the Intel paper "Streaming SIMD Extensions - Inverse of 4x4 Matrix".
     * Adapted for ARM NEON.
     */
    bool inverse(
      mat4x4* out,
      float* determinant = nullptr,
      float epsilon = ml::epsilon) const
    {
        float32x4_t row0 = rows[0].data;
        float32x4_t row1 = rows[1].data;
        float32x4_t row2 = rows[2].data;
        float32x4_t row3 = rows[3].data;

        float32x4_t cofactor0, cofactor1, cofactor2, cofactor3;
        float32x4_t det, tmp1;

        // Transpose the input matrix.
        float32x4x2_t t0 = vtrnq_f32(row0, row1);
        float32x4x2_t t1 = vtrnq_f32(row2, row3);

        row0 = vcombine_f32(vget_low_f32(t0.val[0]), vget_low_f32(t1.val[0]));
        row1 = vcombine_f32(vget_low_f32(t0.val[1]), vget_low_f32(t1.val[1]));
        row2 = vcombine_f32(vget_high_f32(t0.val[0]), vget_high_f32(t1.val[0]));
        row3 = vcombine_f32(vget_high_f32(t0.val[1]), vget_high_f32(t1.val[1]));

        // Block 1
        tmp1 = vmulq_f32(row2, row3);
        tmp1 = vrev64q_f32(tmp1);
        cofactor0 = vmulq_f32(row1, tmp1);
        cofactor1 = vmulq_f32(row0, tmp1);
        tmp1 = vextq_f32(tmp1, tmp1, 2);
        cofactor0 = vsubq_f32(vmulq_f32(row1, tmp1), cofactor0);
        cofactor1 = vsubq_f32(vmulq_f32(row0, tmp1), cofactor1);
        cofactor1 = vextq_f32(cofactor1, cofactor1, 2);

        // Block 2
        tmp1 = vmulq_f32(row1, row2);
        tmp1 = vrev64q_f32(tmp1);
        cofactor0 = vaddq_f32(vmulq_f32(row3, tmp1), cofactor0);
        cofactor3 = vmulq_f32(row0, tmp1);
        tmp1 = vextq_f32(tmp1, tmp1, 2);
        cofactor0 = vsubq_f32(cofactor0, vmulq_f32(row3, tmp1));
        cofactor3 = vsubq_f32(vmulq_f32(row0, tmp1), cofactor3);
        cofactor3 = vextq_f32(cofactor3, cofactor3, 2);

        // Block 3
        tmp1 = vmulq_f32(vextq_f32(row1, row1, 2), row3);
        tmp1 = vrev64q_f32(tmp1);
        const float32x4_t row2_shuffled = vextq_f32(row2, row2, 2);
        cofactor0 = vaddq_f32(vmulq_f32(row2_shuffled, tmp1), cofactor0);
        cofactor2 = vmulq_f32(row0, tmp1);
        tmp1 = vextq_f32(tmp1, tmp1, 2);
        cofactor0 = vsubq_f32(cofactor0, vmulq_f32(row2_shuffled, tmp1));
        cofactor2 = vsubq_f32(vmulq_f32(row0, tmp1), cofactor2);
        cofactor2 = vextq_f32(cofactor2, cofactor2, 2);

        // Block 4
        tmp1 = vmulq_f32(row0, row1);
        tmp1 = vrev64q_f32(tmp1);
        cofactor2 = vaddq_f32(vmulq_f32(row3, tmp1), cofactor2);
        cofactor3 = vsubq_f32(vmulq_f32(row2_shuffled, tmp1), cofactor3);
        tmp1 = vextq_f32(tmp1, tmp1, 2);
        cofactor2 = vsubq_f32(vmulq_f32(row3, tmp1), cofactor2);
        cofactor3 = vsubq_f32(cofactor3, vmulq_f32(row2_shuffled, tmp1));

        // Block 5
        tmp1 = vmulq_f32(row0, row3);
        tmp1 = vrev64q_f32(tmp1);
        cofactor1 = vsubq_f32(cofactor1, vmulq_f32(row2_shuffled, tmp1));
        cofactor2 = vaddq_f32(vmulq_f32(row1, tmp1), cofactor2);
        tmp1 = vextq_f32(tmp1, tmp1, 2);
        cofactor1 = vaddq_f32(vmulq_f32(row2_shuffled, tmp1), cofactor1);
        cofactor2 = vsubq_f32(cofactor2, vmulq_f32(row1, tmp1));

        // Block 6
        tmp1 = vmulq_f32(row0, row2_shuffled);
        tmp1 = vrev64q_f32(tmp1);
        cofactor1 = vaddq_f32(vmulq_f32(row3, tmp1), cofactor1);
        cofactor3 = vsubq_f32(cofactor3, vmulq_f32(row1, tmp1));
        tmp1 = vextq_f32(tmp1, tmp1, 2);
        cofactor1 = vsubq_f32(cofactor1, vmulq_f32(row3, tmp1));
        cofactor3 = vaddq_f32(vmulq_f32(row1, tmp1), cofactor3);

        // Determinant calculation
        det = vmulq_f32(row0, cofactor0);
        det = vaddq_f32(vextq_f32(det, det, 2), det);
        det = vaddq_f32(vrev64q_f32(det), det);

        const float d = vgetq_lane_f32(det, 0);

        if(determinant != nullptr)
        {
            // Negated to account for the initial matrix transpose and cofactor signs.
            *determinant = -d;
        }

        const bool invertible = std::abs(d) >= epsilon;
        if(!invertible)
        {
            return false;
        }

        if(out != nullptr)
        {
            row0 = cofactor0;
            row1 = cofactor3;
            row2 = cofactor2;
            row3 = cofactor1;

            // Transpose the adjugate.
            t0 = vtrnq_f32(row0, row1);
            t1 = vtrnq_f32(row2, row3);

            row0 = vcombine_f32(vget_low_f32(t0.val[0]), vget_low_f32(t1.val[0]));
            row1 = vcombine_f32(vget_low_f32(t0.val[1]), vget_low_f32(t1.val[1]));
            row2 = vcombine_f32(vget_high_f32(t0.val[0]), vget_high_f32(t1.val[0]));
            row3 = vcombine_f32(vget_high_f32(t0.val[1]), vget_high_f32(t1.val[1]));

            const float inv_det = 1.0f / d;

            out->rows[0].data = vmulq_n_f32(row0, inv_det);
            out->rows[1].data = vmulq_n_f32(row1, inv_det);
            out->rows[2].data = vmulq_n_f32(row2, inv_det);
            out->rows[3].data = vmulq_n_f32(row3, inv_det);
        }

        return true;
    }
};

inline mat4x4 operator*(float s, const mat4x4& m)
{
    return m * s;
}

} /* namespace simd */

} /* namespace ml */
