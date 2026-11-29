/* C++ headers */
#include <array>
#include <cstddef>

/* benchmark library */
#include <benchmark/benchmark.h>

/* user headers */
#include "ml/all.h"

using namespace ml;

static constexpr size_t N = 1024;

// ---- SIMD mat4x4 benchmarks ----

static simd::mat4x4 make_simd_matrix(int i)
{
    return simd::mat4x4{
      {static_cast<float>(i * 1 + 1), static_cast<float>(i * 1 + 2), static_cast<float>(i * 1 + 3), 1.f},
      {static_cast<float>(i * 2 + 1), static_cast<float>(i * 2 + 2), static_cast<float>(i * 2 + 3), 1.f},
      {static_cast<float>(i * 3 + 1), static_cast<float>(i * 3 + 2), static_cast<float>(i * 3 + 3), 1.f},
      {0.f, 0.f, 0.f, 1.f},
    };
}

// Non-singular matrix for inverse — the default make_simd_matrix produces singular matrices.
static simd::mat4x4 make_non_singular_matrix()
{
    return simd::mat4x4{
      {1.0f, 2.0f, 3.0f, 0.5f},
      {4.0f, 5.0f, 6.0f, 1.5f},
      {7.0f, 8.0f, 0.0f, 0.0f},
      {0.0f, 0.0f, 0.0f, 1.0f},
    };
}

static void mat4x4_add_simd(benchmark::State& state)
{
    simd::mat4x4 a[N], b[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        a[i] = make_simd_matrix(i);
        b[i] = make_simd_matrix(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = a[j] + b[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_add_simd);

static void mat4x4_sub_simd(benchmark::State& state)
{
    simd::mat4x4 a[N], b[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        a[i] = make_simd_matrix(i);
        b[i] = make_simd_matrix(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = a[j] - b[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_sub_simd);

static void mat4x4_mul_simd(benchmark::State& state)
{
    simd::mat4x4 a[N], b[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        a[i] = make_simd_matrix(i);
        b[i] = make_simd_matrix(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = a[j] * b[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_mul_simd);

static void mat4x4_mul_scalar_simd(benchmark::State& state)
{
    simd::mat4x4 ma[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = make_simd_matrix(i);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = ma[j] * 2.5f;
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_mul_scalar_simd);

static void mat4x4_mul_vec_simd(benchmark::State& state)
{
    simd::mat4x4 mats[N];
    simd::vec4 vecs[N], res[N];
    for(size_t j = 0; j < N; ++j)
    {
        mats[j] = make_simd_matrix(j % 3);
        vecs[j] = simd::vec4(1.f, 2.f, 3.f, 1.f);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = mats[j] * vecs[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_mul_vec_simd);

static void mat4x4_transpose_simd(benchmark::State& state)
{
    simd::mat4x4 ma[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = make_simd_matrix(i);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = ma[j].transposed();
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_transpose_simd);

static void mat4x4_determinant_simd(benchmark::State& state)
{
    simd::mat4x4 ma[N];
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = make_simd_matrix(i);
    }
    float det_res[N];
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            det_res[j] = ma[j].determinant();
            benchmark::DoNotOptimize(det_res[j]);
        }
    }
}
BENCHMARK(mat4x4_determinant_simd);

static void mat4x4_inverse_simd(benchmark::State& state)
{
    simd::mat4x4 ma[N];
    simd::mat4x4 res[N];
    // All make_simd_matrix(i) are singular → inverse always returns nullopt.
    // Use a non-singular matrix that is guaranteed to be invertible.
    simd::mat4x4 non_singular = make_non_singular_matrix();
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = non_singular;
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            auto opt = ma[j].inverse();
            res[j] = opt.value();
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_inverse_simd);

// ---- Scalar mat4x4 benchmarks ----

static scalar::mat4x4 make_scalar_matrix(int i)
{
    return scalar::mat4x4{
      {static_cast<float>(i * 1 + 1), static_cast<float>(i * 1 + 2), static_cast<float>(i * 1 + 3), 1.f},
      {static_cast<float>(i * 2 + 1), static_cast<float>(i * 2 + 2), static_cast<float>(i * 2 + 3), 1.f},
      {static_cast<float>(i * 3 + 1), static_cast<float>(i * 3 + 2), static_cast<float>(i * 3 + 3), 1.f},
      {0.f, 0.f, 0.f, 1.f},
    };
}

static scalar::mat4x4 make_scalar_non_singular_matrix()
{
    return scalar::mat4x4{
      {1.0f, 2.0f, 3.0f, 0.5f},
      {4.0f, 5.0f, 6.0f, 1.5f},
      {7.0f, 8.0f, 0.0f, 0.0f},
      {0.0f, 0.0f, 0.0f, 1.0f},
    };
}

static void mat4x4_add_scalar(benchmark::State& state)
{
    scalar::mat4x4 a[N], b[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        a[i] = make_scalar_matrix(i);
        b[i] = make_scalar_matrix(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = a[j] + b[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_add_scalar);

static void mat4x4_sub_scalar(benchmark::State& state)
{
    scalar::mat4x4 a[N], b[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        a[i] = make_scalar_matrix(i);
        b[i] = make_scalar_matrix(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = a[j] - b[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_sub_scalar);

static void mat4x4_mul_scalar_mat(benchmark::State& state)
{
    scalar::mat4x4 a[N], b[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        a[i] = make_scalar_matrix(i);
        b[i] = make_scalar_matrix(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = a[j] * b[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_mul_scalar_mat);

static void mat4x4_mul_scalar_float(benchmark::State& state)
{
    scalar::mat4x4 ma[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = make_scalar_matrix(i);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = ma[j] * 2.5f;
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_mul_scalar_float);

static void mat4x4_mul_vec_scalar(benchmark::State& state)
{
    scalar::mat4x4 mats[N];
    scalar::vec4 vecs[N], res[N];
    for(size_t j = 0; j < N; ++j)
    {
        mats[j] = make_scalar_matrix(j % 3);
        vecs[j] = scalar::vec4(1.f, 2.f, 3.f, 1.f);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = mats[j] * vecs[j];
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_mul_vec_scalar);

static void mat4x4_transpose_scalar(benchmark::State& state)
{
    scalar::mat4x4 ma[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = make_scalar_matrix(i);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = ma[j].transposed();
            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_transpose_scalar);

static void mat4x4_determinant_scalar(benchmark::State& state)
{
    scalar::mat4x4 ma[N];
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = make_scalar_matrix(i);
    }
    float det_res[N];
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            det_res[j] = ma[j].determinant();
            benchmark::DoNotOptimize(det_res[j]);
        }
    }
}
BENCHMARK(mat4x4_determinant_scalar);

static void mat4x4_inverse_scalar(benchmark::State& state)
{
    scalar::mat4x4 ma[N];
    scalar::mat4x4 res[N];
    scalar::mat4x4 non_singular = make_scalar_non_singular_matrix();
    for(size_t i = 0; i < N; ++i)
    {
        ma[i] = non_singular;
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            auto opt = ma[j].inverse();
            if(opt.has_value())
            {
                res[j] = opt.value();
            }

            benchmark::DoNotOptimize(res[j]);
        }
    }
}
BENCHMARK(mat4x4_inverse_scalar);

BENCHMARK_MAIN();
