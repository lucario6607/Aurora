//From Obsidian: https://github.com/gab8192/Obsidian
#pragma once

#include <algorithm>
#include <cstdint>
#include <immintrin.h>

namespace SIMD {

#if defined(__AVX512F__) && defined(__AVX512BW__)

  using Vec = __m512i;

  inline Vec addEpi16(Vec x, Vec y) {
    return _mm512_add_epi16(x, y);
  }

  inline Vec addEpi32(Vec x, Vec y) {
    return _mm512_add_epi32(x, y);
  }

  inline Vec subEpi16(Vec x, Vec y) {
    return _mm512_sub_epi16(x, y);
  }

  inline Vec minEpi16(Vec x, Vec y) {
    return _mm512_min_epi16(x, y);
  }

  inline Vec maxEpi16(Vec x, Vec y) {
    return _mm512_max_epi16(x, y);
  }

  inline Vec mulloEpi16(Vec x, Vec y) {
    return _mm512_mullo_epi16(x, y);
  }

  inline Vec maddEpi16(Vec x, Vec y) {
    return _mm512_madd_epi16(x, y);
  }

  inline Vec vecSetZero() {
    return _mm512_setzero_si512();
  }

  inline Vec vecSet1Epi16(int16_t x) {
    return _mm512_set1_epi16(x);
  }

  inline int vecHaddEpi32(Vec vec) {
    return _mm512_reduce_add_epi32(vec);
  }

  inline int64_t vecHaddEpi32I64(Vec vec) {
    return _mm512_reduce_add_epi64(_mm512_add_epi64(
      _mm512_cvtepi32_epi64(_mm512_castsi512_si256(vec)),
      _mm512_cvtepi32_epi64(_mm512_extracti64x4_epi64(vec, 1))));
  }

  inline Vec load(const Vec* x){
    return _mm512_load_si512(x);
  }

  inline void store(Vec* dst, Vec x){
    _mm512_store_si512(dst, x);
  }

  //Widen 32 int8 weights into 32 int16 lanes so they can feed mulloEpi16/maddEpi16.
  inline Vec loadEpi8AsEpi16(const int8_t* x){
    return _mm512_cvtepi8_epi16(_mm256_load_si256(reinterpret_cast<const __m256i*>(x)));
  }

#elif defined(__AVX2__)

  using Vec = __m256i;

  inline Vec addEpi16(Vec x, Vec y) {
    return _mm256_add_epi16(x, y);
  }

  inline Vec addEpi32(Vec x, Vec y) {
    return _mm256_add_epi32(x, y);
  }

  inline Vec subEpi16(Vec x, Vec y) {
    return _mm256_sub_epi16(x, y);
  }

  inline Vec minEpi16(Vec x, Vec y) {
    return _mm256_min_epi16(x, y);
  }

  inline Vec maxEpi16(Vec x, Vec y) {
    return _mm256_max_epi16(x, y);
  }

  inline Vec mulloEpi16(Vec x, Vec y) {
    return _mm256_mullo_epi16(x, y);
  }

  inline Vec maddEpi16(Vec x, Vec y) {
    return _mm256_madd_epi16(x, y);
  }

  inline Vec vecSetZero() {
    return _mm256_setzero_si256();
  }

  inline Vec vecSet1Epi16(int16_t x) {
    return _mm256_set1_epi16(x);
  }

  inline int vecHaddEpi32(Vec vec) {
    __m128i xmm0;
    __m128i xmm1;

    // Get the lower and upper half of the register:
    xmm0 = _mm256_castsi256_si128(vec);
    xmm1 = _mm256_extracti128_si256(vec, 1);

    // Add the lower and upper half vertically:
    xmm0 = _mm_add_epi32(xmm0, xmm1);

    // Get the upper half of the result:
    xmm1 = _mm_unpackhi_epi64(xmm0, xmm0);

    // Add the lower and upper half vertically:
    xmm0 = _mm_add_epi32(xmm0, xmm1);

    // Shuffle the result so that the lower 32-bits are directly above the second-lower 32-bits:
    xmm1 = _mm_shuffle_epi32(xmm0, _MM_SHUFFLE(2, 3, 0, 1));

    // Add the lower 32-bits to the second-lower 32-bits vertically:
    xmm0 = _mm_add_epi32(xmm0, xmm1);

    // Cast the result to the 32-bit integer type and return it:
    return _mm_cvtsi128_si32(xmm0);
  }

  inline int64_t vecHaddEpi32I64(Vec vec) {
    __m256i lo = _mm256_cvtepi32_epi64(_mm256_castsi256_si128(vec));
    __m256i hi = _mm256_cvtepi32_epi64(_mm256_extracti128_si256(vec, 1));
    __m256i s = _mm256_add_epi64(lo, hi);
    __m128i t = _mm_add_epi64(_mm256_castsi256_si128(s), _mm256_extracti128_si256(s, 1));
    return int64_t(_mm_cvtsi128_si64(t)) + int64_t(_mm_extract_epi64(t, 1));
  }

  inline Vec load(const Vec* x){
    return _mm256_load_si256(x);
  }

  inline void store(Vec* dst, Vec x){
    _mm256_store_si256(dst, x);
  }

  //Widen 16 int8 weights into 16 int16 lanes so they can feed mulloEpi16/maddEpi16.
  inline Vec loadEpi8AsEpi16(const int8_t* x){
    return _mm256_cvtepi8_epi16(_mm_load_si128(reinterpret_cast<const __m128i*>(x)));
  }

#else

  using Vec = __m128i;

  inline Vec addEpi16(Vec x, Vec y) {
    return _mm_add_epi16(x, y);
  }

  inline Vec addEpi32(Vec x, Vec y) {
    return _mm_add_epi32(x, y);
  }

  inline Vec subEpi16(Vec x, Vec y) {
    return _mm_sub_epi16(x, y);
  }

  inline Vec minEpi16(Vec x, Vec y) {
    return _mm_min_epi16(x, y);
  }

  inline Vec maxEpi16(Vec x, Vec y) {
    return _mm_max_epi16(x, y);
  }

  inline Vec mulloEpi16(Vec x, Vec y) {
    return _mm_mullo_epi16(x, y);
  }

  inline Vec maddEpi16(Vec x, Vec y) {
    return _mm_madd_epi16(x, y);
  }

  inline Vec vecSetZero() {
    return _mm_setzero_si128();
  }

  inline Vec vecSet1Epi16(int16_t x) {
    return _mm_set1_epi16(x);
  }

  inline int vecHaddEpi32(Vec vec) {
    int* asArray = (int*) &vec; // NOLINT(cppcoreguidelines-pro-type-cstyle-cast)
    return asArray[0] + asArray[1] + asArray[2] + asArray[3];
  }

  inline int64_t vecHaddEpi32I64(Vec vec) {
    int* asArray = (int*) &vec; // NOLINT(cppcoreguidelines-pro-type-cstyle-cast)
    return int64_t(asArray[0]) + asArray[1] + asArray[2] + asArray[3];
  }

  inline Vec load(const Vec* x){
    return _mm_load_si128(x);
  }

  inline void store(Vec* dst, Vec x){
    _mm_store_si128(dst, x);
  }

  //Widen 8 int8 weights into 8 int16 lanes so they can feed mulloEpi16/maddEpi16.
  inline Vec loadEpi8AsEpi16(const int8_t* x){
    return _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(x)));
  }

#endif

  constexpr int Alignment = std::max<int>(8, sizeof(Vec));

}