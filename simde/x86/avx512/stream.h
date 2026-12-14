/* SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person
 * obtaining a copy of this software and associated documentation
 * files (the "Software"), to deal in the Software without
 * restriction, including without limitation the rights to use, copy,
 * modify, merge, publish, distribute, sublicense, and/or sell copies
 * of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * Copyright:
 *   2026      Thomas Magnusson <herr.thomas.magnusson@gmail.com>
 */

#if !defined(SIMDE_X86_AVX512_STREAM_H)
#define SIMDE_X86_AVX512_STREAM_H

#include "types.h"
#include "../avx2.h"

HEDLEY_DIAGNOSTIC_PUSH
SIMDE_DISABLE_UNWANTED_DIAGNOSTICS
SIMDE_BEGIN_DECLS_

/* Non-temporal stores/loads.  The non-temporal hint has no observable
 * effect on the result, so when no native 512-bit instruction is
 * available we fall back to narrower native non-temporal instructions,
 * then to __builtin_nontemporal_{store,load}, and finally to a plain
 * (aligned) copy.  As with the native instructions, mem_addr must be
 * aligned on a 64-byte boundary. */

SIMDE_FUNCTION_ATTRIBUTES
void
simde_mm512_stream_ps (void * mem_addr, simde__m512 a) {
  #if defined(SIMDE_X86_AVX512F_NATIVE)
    _mm512_stream_ps(HEDLEY_REINTERPRET_CAST(float*, mem_addr), a);
  #elif defined(SIMDE_X86_AVX_NATIVE)
    simde__m512_private a_ = simde__m512_to_private(a);
    simde_float32* dst = HEDLEY_REINTERPRET_CAST(simde_float32*, mem_addr);
    simde_mm256_stream_ps(dst,     a_.m256[0]);
    simde_mm256_stream_ps(dst + 8, a_.m256[1]);
  #elif defined(SIMDE_X86_SSE_NATIVE)
    simde__m512_private a_ = simde__m512_to_private(a);
    simde_float32* dst = HEDLEY_REINTERPRET_CAST(simde_float32*, mem_addr);
    for (size_t i = 0 ; i < (sizeof(a_.m128) / sizeof(a_.m128[0])) ; i++) {
      simde_mm_stream_ps(dst + (i * 4), a_.m128[i]);
    }
  #elif HEDLEY_HAS_BUILTIN(__builtin_nontemporal_store) && defined(SIMDE_VECTOR_SUBSCRIPT)
    __builtin_nontemporal_store(a, SIMDE_ALIGN_CAST(__typeof__(a)*, mem_addr));
  #else
    simde_memcpy(SIMDE_ALIGN_ASSUME_LIKE(mem_addr, simde__m512), &a, sizeof(a));
  #endif
}
#if defined(SIMDE_X86_AVX512F_ENABLE_NATIVE_ALIASES)
  #undef _mm512_stream_ps
  #define _mm512_stream_ps(mem_addr, a) simde_mm512_stream_ps(mem_addr, a)
#endif

SIMDE_FUNCTION_ATTRIBUTES
void
simde_mm512_stream_pd (void * mem_addr, simde__m512d a) {
  #if defined(SIMDE_X86_AVX512F_NATIVE)
    _mm512_stream_pd(HEDLEY_REINTERPRET_CAST(double*, mem_addr), a);
  #elif defined(SIMDE_X86_AVX_NATIVE)
    simde__m512d_private a_ = simde__m512d_to_private(a);
    simde_float64* dst = HEDLEY_REINTERPRET_CAST(simde_float64*, mem_addr);
    simde_mm256_stream_pd(dst,     a_.m256d[0]);
    simde_mm256_stream_pd(dst + 4, a_.m256d[1]);
  #elif defined(SIMDE_X86_SSE2_NATIVE)
    simde__m512d_private a_ = simde__m512d_to_private(a);
    simde_float64* dst = HEDLEY_REINTERPRET_CAST(simde_float64*, mem_addr);
    for (size_t i = 0 ; i < (sizeof(a_.m128d) / sizeof(a_.m128d[0])) ; i++) {
      simde_mm_stream_pd(dst + (i * 2), a_.m128d[i]);
    }
  #elif HEDLEY_HAS_BUILTIN(__builtin_nontemporal_store) && defined(SIMDE_VECTOR_SUBSCRIPT)
    __builtin_nontemporal_store(a, SIMDE_ALIGN_CAST(__typeof__(a)*, mem_addr));
  #else
    simde_memcpy(SIMDE_ALIGN_ASSUME_LIKE(mem_addr, simde__m512d), &a, sizeof(a));
  #endif
}
#if defined(SIMDE_X86_AVX512F_ENABLE_NATIVE_ALIASES)
  #undef _mm512_stream_pd
  #define _mm512_stream_pd(mem_addr, a) simde_mm512_stream_pd(mem_addr, a)
#endif

SIMDE_FUNCTION_ATTRIBUTES
void
simde_mm512_stream_si512 (void * mem_addr, simde__m512i a) {
  #if defined(SIMDE_X86_AVX512F_NATIVE)
    _mm512_stream_si512(HEDLEY_REINTERPRET_CAST(__m512i*, mem_addr), a);
  #elif defined(SIMDE_X86_AVX_NATIVE)
    simde__m512i_private a_ = simde__m512i_to_private(a);
    simde__m256i* dst = HEDLEY_REINTERPRET_CAST(simde__m256i*, mem_addr);
    simde_mm256_stream_si256(&(dst[0]), a_.m256i[0]);
    simde_mm256_stream_si256(&(dst[1]), a_.m256i[1]);
  #elif defined(SIMDE_X86_SSE2_NATIVE)
    simde__m512i_private a_ = simde__m512i_to_private(a);
    simde__m128i* dst = HEDLEY_REINTERPRET_CAST(simde__m128i*, mem_addr);
    for (size_t i = 0 ; i < (sizeof(a_.m128i) / sizeof(a_.m128i[0])) ; i++) {
      simde_mm_stream_si128(&(dst[i]), a_.m128i[i]);
    }
  #elif HEDLEY_HAS_BUILTIN(__builtin_nontemporal_store) && defined(SIMDE_VECTOR_SUBSCRIPT)
    __builtin_nontemporal_store(a, SIMDE_ALIGN_CAST(__typeof__(a)*, mem_addr));
  #else
    simde_memcpy(SIMDE_ALIGN_ASSUME_LIKE(mem_addr, simde__m512i), &a, sizeof(a));
  #endif
}
#if defined(SIMDE_X86_AVX512F_ENABLE_NATIVE_ALIASES)
  #undef _mm512_stream_si512
  #define _mm512_stream_si512(mem_addr, a) simde_mm512_stream_si512(mem_addr, a)
#endif

SIMDE_FUNCTION_ATTRIBUTES
simde__m512i
simde_mm512_stream_load_si512 (void const * mem_addr) {
  #if defined(SIMDE_X86_AVX512F_NATIVE)
    return _mm512_stream_load_si512(HEDLEY_CONST_CAST(void*, mem_addr));
  #elif defined(SIMDE_X86_AVX2_NATIVE)
    simde__m512i_private r_;
    simde__m256i const* src = HEDLEY_REINTERPRET_CAST(simde__m256i const*, mem_addr);
    r_.m256i[0] = simde_mm256_stream_load_si256(&(src[0]));
    r_.m256i[1] = simde_mm256_stream_load_si256(&(src[1]));
    return simde__m512i_from_private(r_);
  #elif defined(SIMDE_X86_SSE4_1_NATIVE)
    simde__m512i_private r_;
    simde__m128i const* src = HEDLEY_REINTERPRET_CAST(simde__m128i const*, mem_addr);
    for (size_t i = 0 ; i < (sizeof(r_.m128i) / sizeof(r_.m128i[0])) ; i++) {
      r_.m128i[i] = simde_mm_stream_load_si128(&(src[i]));
    }
    return simde__m512i_from_private(r_);
  #elif HEDLEY_HAS_BUILTIN(__builtin_nontemporal_load) && defined(SIMDE_VECTOR_SUBSCRIPT)
    return __builtin_nontemporal_load(SIMDE_ALIGN_CAST(simde__m512i const*, mem_addr));
  #else
    simde__m512i r;
    simde_memcpy(&r, SIMDE_ALIGN_ASSUME_LIKE(mem_addr, simde__m512i), sizeof(r));
    return r;
  #endif
}
#if defined(SIMDE_X86_AVX512F_ENABLE_NATIVE_ALIASES)
  #undef _mm512_stream_load_si512
  #define _mm512_stream_load_si512(mem_addr) simde_mm512_stream_load_si512(mem_addr)
#endif

SIMDE_END_DECLS_
HEDLEY_DIAGNOSTIC_POP

#endif /* !defined(SIMDE_X86_AVX512_STREAM_H) */
