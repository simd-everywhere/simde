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
 *   2026      Matt Hargett <1550766+matthargett@users.noreply.github.com>
 */

#define SIMDE_TEST_WASM_RELAXED_SIMD_INSN q15mulr
#include <simde/wasm/relaxed-simd.h>
#include "test-relaxed-simd.h"

static int
test_simde_wasm_i16x8_relaxed_q15mulr(SIMDE_MUNIT_TEST_ARGS) {
  #if 1
    SIMDE_TEST_STRUCT_MODIFIERS struct {
      int16_t a[sizeof(simde_v128_t) / sizeof(int16_t)];
      int16_t b[sizeof(simde_v128_t) / sizeof(int16_t)];
      int16_t r[sizeof(simde_v128_t) / sizeof(int16_t)];
    } test_vec[] = {
      { {       INT16_MIN,       INT16_MIN,       INT16_MAX,       INT16_MAX,  INT16_C(16384), -INT16_C(    1),  INT16_C(    0), -INT16_C(32767) },
        {       INT16_MAX, -INT16_C(32767),       INT16_MAX,       INT16_MIN,  INT16_C(16384),  INT16_C(    1),       INT16_MIN,       INT16_MIN },
        { -INT16_C(32767),       INT16_MAX,  INT16_C(32766), -INT16_C(32767),  INT16_C( 8192),  INT16_C(    0),  INT16_C(    0),       INT16_MAX } },
      { { -INT16_C(14188),  INT16_C(20663), -INT16_C( 7069),  INT16_C(22277),  INT16_C(30255),  INT16_C( 7915),  INT16_C(12443), -INT16_C( 3792) },
        {  INT16_C(20547),  INT16_C(19324),  INT16_C(19152),  INT16_C(26701),  INT16_C(10874), -INT16_C( 3472), -INT16_C(25384),  INT16_C(12288) },
        { -INT16_C( 8897),  INT16_C(12185), -INT16_C( 4132),  INT16_C(18152),  INT16_C(10040), -INT16_C(  839), -INT16_C( 9639), -INT16_C( 1422) } },
      { {  INT16_C( 1136),  INT16_C( 3766), -INT16_C(14094), -INT16_C( 1012), -INT16_C(26157),  INT16_C(16170),  INT16_C(   74), -INT16_C(25951) },
        { -INT16_C( 7260), -INT16_C(18157),  INT16_C(18088),  INT16_C( 8996),  INT16_C(13314),  INT16_C( 3744), -INT16_C( 1641),  INT16_C(18819) },
        { -INT16_C(  252), -INT16_C( 2087), -INT16_C( 7780), -INT16_C(  278), -INT16_C(10628),  INT16_C( 1848), -INT16_C(    4), -INT16_C(14904) } },
      { { -INT16_C(18808), -INT16_C(27262),  INT16_C(24295), -INT16_C( 2102), -INT16_C( 3624), -INT16_C(15495), -INT16_C( 5608),  INT16_C(25631) },
        { -INT16_C(31668), -INT16_C(26446),  INT16_C( 1545),  INT16_C(27153), -INT16_C( 5465),  INT16_C( 4215), -INT16_C(19321),  INT16_C(11749) },
        {  INT16_C(18177),  INT16_C(22002),  INT16_C( 1146), -INT16_C( 1742),  INT16_C(  604), -INT16_C( 1993),  INT16_C( 3307),  INT16_C( 9190) } },
      { { -INT16_C(  157),  INT16_C(19195), -INT16_C(18580), -INT16_C(  255),  INT16_C( 8196),  INT16_C(12331),  INT16_C( 3947), -INT16_C(15567) },
        {  INT16_C(13659),  INT16_C(26604), -INT16_C(24615), -INT16_C( 6345),  INT16_C( 8057),  INT16_C(30200), -INT16_C( 5879), -INT16_C( 6956) },
        { -INT16_C(   65),  INT16_C(15584),  INT16_C(13957),  INT16_C(   49),  INT16_C( 2015),  INT16_C(11365), -INT16_C(  708),  INT16_C( 3305) } },
      { {  INT16_C(18695), -INT16_C(29193), -INT16_C(11526),  INT16_C(24687), -INT16_C(18666), -INT16_C( 5961), -INT16_C(20044), -INT16_C( 1665) },
        {  INT16_C(16344), -INT16_C( 6964), -INT16_C(19204), -INT16_C( 5323), -INT16_C(13623),  INT16_C( 2310),  INT16_C(11777),  INT16_C(15393) },
        {  INT16_C( 9325),  INT16_C( 6204),  INT16_C( 6755), -INT16_C( 4010),  INT16_C( 7760), -INT16_C(  420), -INT16_C( 7204), -INT16_C(  782) } },
      { { -INT16_C(15171), -INT16_C(29478), -INT16_C(15544), -INT16_C( 5741),  INT16_C(15557),  INT16_C( 5488),  INT16_C( 5684), -INT16_C(20304) },
        { -INT16_C(   16),  INT16_C( 1442), -INT16_C(15512), -INT16_C(30776),  INT16_C( 9699),  INT16_C( 5821),  INT16_C( 3218),  INT16_C(11636) },
        {  INT16_C(    7), -INT16_C( 1297),  INT16_C( 7358),  INT16_C( 5392),  INT16_C( 4605),  INT16_C(  975),  INT16_C(  558), -INT16_C( 7210) } },
      { {  INT16_C(10370),  INT16_C(29555),  INT16_C(20148),  INT16_C(27317),  INT16_C(24282),  INT16_C( 2634), -INT16_C( 3672), -INT16_C( 5502) },
        {  INT16_C( 1280), -INT16_C( 3840),  INT16_C(  452), -INT16_C(11310),  INT16_C(13041),  INT16_C(17235),  INT16_C(17062),  INT16_C(12401) },
        {  INT16_C(  405), -INT16_C( 3463),  INT16_C(  278), -INT16_C( 9429),  INT16_C( 9664),  INT16_C( 1385), -INT16_C( 1912), -INT16_C( 2082) } }
    };

    for (size_t i = 0 ; i < (sizeof(test_vec) / sizeof(test_vec[0])) ; i++) {
      simde_v128_t a = simde_wasm_v128_load(test_vec[i].a);
      simde_v128_t b = simde_wasm_v128_load(test_vec[i].b);
      simde_v128_t r = simde_wasm_i16x8_relaxed_q15mulr(a, b);
      simde_test_wasm_i16x8_assert_equal(r, simde_wasm_v128_load(test_vec[i].r));
    }
    return 0;
  #else
    fputc('\n', stdout);
    for (int i = 0 ; i < 8 ; i++) {
      simde_v128_t
        a = simde_test_wasm_i16x8_random(),
        b = simde_test_wasm_i16x8_random(),
        r;

      r = simde_wasm_i16x8_relaxed_q15mulr(a, b);

      simde_test_wasm_i16x8_write(3, a, SIMDE_TEST_VEC_POS_FIRST);
      simde_test_wasm_i16x8_write(3, b, SIMDE_TEST_VEC_POS_MIDDLE);
      simde_test_wasm_i16x8_write(3, r, SIMDE_TEST_VEC_POS_LAST);
    }
    return 1;
  #endif
}

SIMDE_TEST_FUNC_LIST_BEGIN
  SIMDE_TEST_FUNC_LIST_ENTRY(wasm_i16x8_relaxed_q15mulr)
SIMDE_TEST_FUNC_LIST_END

#include "test-relaxed-simd-footer.h"
