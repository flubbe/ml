/* C++ headers */
#include <array>
#include <cstddef>

/* benchmark library */
#include <benchmark/benchmark.h>

/* user headers */
#include "ml/all.h"

using namespace ml;

static constexpr size_t N = 1024;

// ---- SIMD vec4 benchmarks ----

static std::array<float, 4> make_data(int i)
{
    return {{
      static_cast<float>((i * 1 + 7) % 13) / 3.f,
      static_cast<float>((i * 3 + 11) % 17) / 5.f,
      static_cast<float>((i * 7 + 3) % 19) / 7.f,
      static_cast<float>((i * 11 + 5) % 23) / 11.f,
    }};
}

static simd::vec4 make_vec4(int i)
{
    return simd::vec4(make_data(i).data());
}

// Add / Sub / Scalar-mul: both operands vary per slot
static void vec4_add_simd(benchmark::State& state)
{
    simd::vec4 va[N], vb[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        va[i] = make_vec4(i);
        vb[i] = make_vec4(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j] + vb[j];
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_add_simd);

static void vec4_sub_simd(benchmark::State& state)
{
    simd::vec4 va[N], vb[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        va[i] = make_vec4(i);
        vb[i] = make_vec4(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j] - vb[j];
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_sub_simd);

static void vec4_mul_scalar_simd(benchmark::State& state)
{
    simd::vec4 va[N], res[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = make_vec4(i);
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j] * 2.5f;
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_mul_scalar_simd);

// Dot — accumulates float results
static void vec4_dot_simd(benchmark::State& state)
{
    simd::vec4 va[N], vb[N];
    for(size_t i = 0; i < N; ++i)
    {
        va[i] = make_vec4(i);
        vb[i] = make_vec4(i + 1);
    }
    float dot_res[N];
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            dot_res[j] = dot(va[j], vb[j]);
            benchmark::DoNotOptimize(&dot_res[j]);
        }
    }
}
BENCHMARK(vec4_dot_simd);

// Length — accumulates float results
static void vec4_length_simd(benchmark::State& state)
{
    simd::vec4 va[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = make_vec4(i);
    float len_res[N];
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            len_res[j] = va[j].length();
            benchmark::DoNotOptimize(&len_res[j]);
        }
    }
}
BENCHMARK(vec4_length_simd);

// Normalize — returns vec4
static void vec4_normalize_simd(benchmark::State& state)
{
    simd::vec4 va[N], res[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = make_vec4(i);
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j].normalized();
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_normalize_simd);

// Swizzle — struct fields only
static void vec4_swizzle_simd(benchmark::State& state)
{
    simd::vec4 va[N], res[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = simd::vec4(1.f, 2.f, 3.f, static_cast<float>(i + 1));
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            simd::vec4 v = va[j];
            res[j] = v.yxzw();
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_swizzle_simd);

// ---- Scalar vec4 benchmarks ----

static scalar::vec4 make_scalar_vec4(int i)
{
    if(i % 2 == 0)
        return scalar::vec4(1.f, 2.f, 3.f, 4.f);
    return scalar::vec4(5.f, 6.f, 7.f, 8.f);
}

static void vec4_add_scalar(benchmark::State& state)
{
    scalar::vec4 va[N], vb[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        va[i] = make_scalar_vec4(i);
        vb[i] = make_scalar_vec4(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j] + vb[j];
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_add_scalar);

static void vec4_sub_scalar(benchmark::State& state)
{
    scalar::vec4 va[N], vb[N], res[N];
    for(size_t i = 0; i < N; ++i)
    {
        va[i] = make_scalar_vec4(i);
        vb[i] = make_scalar_vec4(i + 1);
    }
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j] - vb[j];
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_sub_scalar);

static void vec4_mul_scalar_vec(benchmark::State& state)
{
    scalar::vec4 va[N], res[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = make_scalar_vec4(i);
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j] * 2.5f;
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_mul_scalar_vec);

static void vec4_dot_scalar(benchmark::State& state)
{
    scalar::vec4 va[N], vb[N];
    for(size_t i = 0; i < N; ++i)
    {
        va[i] = make_scalar_vec4(i);
        vb[i] = make_scalar_vec4(i + 1);
    }
    float dot_res[N];
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            dot_res[j] = dot(va[j], vb[j]);
            benchmark::DoNotOptimize(&dot_res[j]);
        }
    }
}
BENCHMARK(vec4_dot_scalar);

static void vec4_length_scalar(benchmark::State& state)
{
    scalar::vec4 va[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = make_scalar_vec4(i);
    float len_res[N];
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            len_res[j] = va[j].length();
            benchmark::DoNotOptimize(&len_res[j]);
        }
    }
}
BENCHMARK(vec4_length_scalar);

static void vec4_normalize_scalar(benchmark::State& state)
{
    scalar::vec4 va[N], res[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = make_scalar_vec4(i);
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            res[j] = va[j].normalized();
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_normalize_scalar);

static void vec4_swizzle_scalar(benchmark::State& state)
{
    scalar::vec4 va[N], res[N];
    for(size_t i = 0; i < N; ++i)
        va[i] = scalar::vec4(1.f, 2.f, 3.f, static_cast<float>(i + 1));
    for(auto _: state)
    {
        for(size_t j = 0; j < N; ++j)
        {
            scalar::vec4 v = va[j];
            res[j] = v.yxzw();
            benchmark::DoNotOptimize(&res[j]);
        }
    }
}
BENCHMARK(vec4_swizzle_scalar);

BENCHMARK_MAIN();
