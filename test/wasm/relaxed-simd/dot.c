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

#define SIMDE_TEST_WASM_RELAXED_SIMD_INSN dot
#include <simde/wasm/relaxed-simd.h>
#include "test-relaxed-simd.h"

static int
test_simde_wasm_i16x8_relaxed_dot_i8x16_i7x16(SIMDE_MUNIT_TEST_ARGS) {
  #if 1
    SIMDE_TEST_STRUCT_MODIFIERS struct {
      int8_t a[sizeof(simde_v128_t) / sizeof(int8_t)];
      int8_t b[sizeof(simde_v128_t) / sizeof(int8_t)];
      int16_t r[sizeof(simde_v128_t) / sizeof(int16_t)];
    } test_vec[] = {
      { {     INT8_MIN,     INT8_MIN,     INT8_MAX,     INT8_MAX,     INT8_MIN,     INT8_MAX, -INT8_C(  1),  INT8_C(  1),     INT8_MIN,     INT8_MIN,     INT8_MAX,     INT8_MAX,     INT8_MIN,     INT8_MAX, -INT8_C(  1),  INT8_C(  1) },
        {     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,  INT8_C(  0),     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,  INT8_C(  0),     INT8_MAX,     INT8_MAX },
        { -INT16_C(32512),  INT16_C(32258), -INT16_C(16256),  INT16_C(    0), -INT16_C(32512),  INT16_C(32258), -INT16_C(16256),  INT16_C(    0) } },
      { { -INT8_C(101), -INT8_C(114),  INT8_C( 33), -INT8_C(110),  INT8_C(  0), -INT8_C( 40), -INT8_C( 70), -INT8_C( 71), -INT8_C( 70), -INT8_C(  6),  INT8_C( 30), -INT8_C(105), -INT8_C( 50), -INT8_C( 30),  INT8_C(  2), -INT8_C( 66) },
        {  INT8_C( 48),  INT8_C( 97),  INT8_C( 97),  INT8_C( 86),  INT8_C( 38),  INT8_C( 94),  INT8_C(116),  INT8_C( 82),  INT8_C(111),  INT8_C(100),  INT8_C( 81),  INT8_C( 44),  INT8_C( 23),  INT8_C( 99),  INT8_C(113),  INT8_C( 25) },
        { -INT16_C(15906), -INT16_C( 6259), -INT16_C( 3760), -INT16_C(13942), -INT16_C( 8370), -INT16_C( 2190), -INT16_C( 4120), -INT16_C( 1424) } },
      { {  INT8_C( 84), -INT8_C( 12),  INT8_C(112), -INT8_C( 14),  INT8_C( 42),  INT8_C( 68),  INT8_C( 17),  INT8_C( 95),  INT8_C( 92),  INT8_C(110), -INT8_C( 15),  INT8_C( 81), -INT8_C(  6), -INT8_C(123), -INT8_C( 71), -INT8_C(  9) },
        {  INT8_C( 12),  INT8_C( 60),  INT8_C( 39),  INT8_C( 36),  INT8_C( 79),  INT8_C( 32),  INT8_C( 77),  INT8_C(  9),  INT8_C(111),  INT8_C(103),  INT8_C( 49),  INT8_C(  6),  INT8_C( 82),  INT8_C(113),  INT8_C( 68),  INT8_C( 76) },
        {  INT16_C(  288),  INT16_C( 3864),  INT16_C( 5494),  INT16_C( 2164),  INT16_C(21542), -INT16_C(  249), -INT16_C(14391), -INT16_C( 5512) } },
      { { -INT8_C( 96),  INT8_C(111), -INT8_C( 64), -INT8_C( 13),  INT8_C( 21),  INT8_C( 32),  INT8_C( 98),  INT8_C( 28), -INT8_C( 24), -INT8_C(126), -INT8_C( 58),  INT8_C( 10), -INT8_C( 19),  INT8_C( 19),  INT8_C( 31), -INT8_C( 75) },
        {  INT8_C( 58),  INT8_C( 91),  INT8_C(106),  INT8_C(  1),  INT8_C( 74),  INT8_C( 10),  INT8_C( 55),  INT8_C( 34),  INT8_C( 78),  INT8_C( 42),  INT8_C( 76),  INT8_C(112),  INT8_C(123),  INT8_C(108),  INT8_C( 31),  INT8_C( 35) },
        {  INT16_C( 4533), -INT16_C( 6797),  INT16_C( 1874),  INT16_C( 6342), -INT16_C( 7164), -INT16_C( 3288), -INT16_C(  285), -INT16_C( 1664) } },
      { {  INT8_C( 72), -INT8_C(122), -INT8_C(  8),  INT8_C(118),  INT8_C(  5), -INT8_C(118), -INT8_C( 76),  INT8_C( 94), -INT8_C( 32), -INT8_C( 42),  INT8_C( 63),  INT8_C( 99),  INT8_C( 92),  INT8_C(105), -INT8_C( 58), -INT8_C( 36) },
        {  INT8_C( 12),  INT8_C( 16),  INT8_C( 43),  INT8_C( 21),  INT8_C( 23),  INT8_C( 15),  INT8_C( 71),  INT8_C( 81),  INT8_C(113),  INT8_C( 18),  INT8_C( 75),  INT8_C(  2),  INT8_C(  0),  INT8_C( 81),  INT8_C( 78),  INT8_C( 16) },
        { -INT16_C( 1088),  INT16_C( 2134), -INT16_C( 1655),  INT16_C( 2218), -INT16_C( 4372),  INT16_C( 4923),  INT16_C( 8505), -INT16_C( 5100) } },
      { { -INT8_C( 18), -INT8_C( 84),  INT8_C( 85), -INT8_C( 74),  INT8_C(111),  INT8_C(114),  INT8_C( 58), -INT8_C(102), -INT8_C(  1),  INT8_C( 26), -INT8_C(102), -INT8_C(116),  INT8_C( 16),  INT8_C( 69),  INT8_C( 53), -INT8_C(  1) },
        {  INT8_C( 89),  INT8_C(114),  INT8_C(120),  INT8_C( 92),  INT8_C( 54),  INT8_C(  8),  INT8_C( 77),  INT8_C(  0),  INT8_C(112),  INT8_C( 83),  INT8_C(113),  INT8_C(126),  INT8_C( 42),  INT8_C( 74),  INT8_C(  0),  INT8_C( 95) },
        { -INT16_C(11178),  INT16_C( 3392),  INT16_C( 6906),  INT16_C( 4466),  INT16_C( 2046), -INT16_C(26142),  INT16_C( 5778), -INT16_C(   95) } },
      { { -INT8_C( 83),  INT8_C( 26), -INT8_C( 58),  INT8_C( 59), -INT8_C( 53), -INT8_C( 80),  INT8_C( 13), -INT8_C(  9),  INT8_C( 26),  INT8_C( 22),  INT8_C( 36),  INT8_C(  4),  INT8_C(109), -INT8_C(  2),  INT8_C( 41),     INT8_MIN },
        {  INT8_C( 81),  INT8_C( 35),  INT8_C( 43),  INT8_C(  2),  INT8_C( 96),  INT8_C( 39),  INT8_C( 41),  INT8_C( 29),  INT8_C(  6),  INT8_C( 55),  INT8_C(100),  INT8_C( 63),  INT8_C( 74),  INT8_C(125),  INT8_C( 57),  INT8_C( 98) },
        { -INT16_C( 5813), -INT16_C( 2376), -INT16_C( 8208),  INT16_C(  272),  INT16_C( 1366),  INT16_C( 3852),  INT16_C( 7816), -INT16_C(10207) } },
      { {  INT8_C( 60),  INT8_C(115), -INT8_C(110), -INT8_C( 19),  INT8_C( 62),  INT8_C(107), -INT8_C(119),  INT8_C(112),  INT8_C( 81),  INT8_C( 52), -INT8_C(  6),  INT8_C( 89), -INT8_C( 50),  INT8_C( 98), -INT8_C( 95),  INT8_C( 83) },
        {  INT8_C( 45),  INT8_C(107),  INT8_C(125),  INT8_C(125),  INT8_C( 30),  INT8_C( 22),  INT8_C( 41),  INT8_C( 48),  INT8_C( 78),  INT8_C(118),  INT8_C(124),  INT8_C(126),  INT8_C( 58),  INT8_C( 59),  INT8_C( 57),  INT8_C( 82) },
        {  INT16_C(15005), -INT16_C(16125),  INT16_C( 4214),  INT16_C(  497),  INT16_C(12454),  INT16_C(10470),  INT16_C( 2882),  INT16_C( 1391) } }
    };

    for (size_t i = 0 ; i < (sizeof(test_vec) / sizeof(test_vec[0])) ; i++) {
      simde_v128_t a = simde_wasm_v128_load(test_vec[i].a);
      simde_v128_t b = simde_wasm_v128_load(test_vec[i].b);
      simde_v128_t r = simde_wasm_i16x8_relaxed_dot_i8x16_i7x16(a, b);
      simde_test_wasm_i16x8_assert_equal(r, simde_wasm_v128_load(test_vec[i].r));
    }
    return 0;
  #else
    fputc('\n', stdout);
    for (int i = 0 ; i < 8 ; i++) {
      simde_v128_t
        a = simde_test_wasm_i8x16_random(),
        b = simde_wasm_v128_and(simde_test_wasm_i8x16_random(), simde_wasm_i8x16_splat(INT8_MAX)),
        r;

      r = simde_wasm_i16x8_relaxed_dot_i8x16_i7x16(a, b);

      simde_test_wasm_i8x16_write(3, a, SIMDE_TEST_VEC_POS_FIRST);
      simde_test_wasm_i8x16_write(3, b, SIMDE_TEST_VEC_POS_MIDDLE);
      simde_test_wasm_i16x8_write(3, r, SIMDE_TEST_VEC_POS_LAST);
    }
    return 1;
  #endif
}

static int
test_simde_wasm_i32x4_relaxed_dot_i8x16_i7x16_add(SIMDE_MUNIT_TEST_ARGS) {
  #if 1
    SIMDE_TEST_STRUCT_MODIFIERS struct {
      int8_t a[sizeof(simde_v128_t) / sizeof(int8_t)];
      int8_t b[sizeof(simde_v128_t) / sizeof(int8_t)];
      int32_t c[sizeof(simde_v128_t) / sizeof(int32_t)];
      int32_t r[sizeof(simde_v128_t) / sizeof(int32_t)];
    } test_vec[] = {
      { {     INT8_MIN,     INT8_MIN,     INT8_MAX,     INT8_MAX,     INT8_MIN,     INT8_MAX, -INT8_C(  1),  INT8_C(  1),     INT8_MIN,     INT8_MIN,     INT8_MAX,     INT8_MAX,     INT8_MIN,     INT8_MAX, -INT8_C(  1),  INT8_C(  1) },
        {     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,  INT8_C(  0),     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,     INT8_MAX,  INT8_C(  0),     INT8_MAX,     INT8_MAX },
        {  INT32_C(         1), -INT32_C(         2),  INT32_C(2147383647), -INT32_C(2147383647) },
        { -INT32_C(       253), -INT32_C(     16258),  INT32_C(2147383393), -INT32_C(2147399903) } },
      { {  INT8_C(104),  INT8_C( 79),  INT8_C(124),  INT8_C( 71), -INT8_C( 51), -INT8_C( 93), -INT8_C(127), -INT8_C(127),  INT8_C(  1),  INT8_C( 84),  INT8_C(109),  INT8_C( 66), -INT8_C( 83), -INT8_C( 85), -INT8_C(117), -INT8_C( 92) },
        {  INT8_C(117),  INT8_C( 58),  INT8_C(106),  INT8_C(  3),  INT8_C(  0),  INT8_C(107),  INT8_C(  1),  INT8_C( 10),  INT8_C( 19),  INT8_C( 78),  INT8_C( 66),  INT8_C( 98),  INT8_C( 21),  INT8_C(110),  INT8_C( 80),  INT8_C( 82) },
        { -INT32_C(1542142080),  INT32_C(2076559176),  INT32_C(1093301685), -INT32_C( 625683677) },
        { -INT32_C(1542111973),  INT32_C(2076547828),  INT32_C(1093321918), -INT32_C( 625711674) } },
      { { -INT8_C(110), -INT8_C( 17),  INT8_C( 46), -INT8_C(110), -INT8_C( 94),  INT8_C( 27), -INT8_C(  9), -INT8_C(114), -INT8_C( 64), -INT8_C(106), -INT8_C( 12),  INT8_C( 66),  INT8_C( 81),  INT8_C( 72),  INT8_C( 98),  INT8_C(126) },
        {  INT8_C( 89),  INT8_C(108),  INT8_C(120),  INT8_C(111),  INT8_C( 55),  INT8_C( 21),  INT8_C(  6),  INT8_C(124),  INT8_C( 72),  INT8_C(116),  INT8_C( 29),  INT8_C( 31),  INT8_C( 78),  INT8_C( 56),  INT8_C( 96),  INT8_C( 96) },
        {  INT32_C(1696829749),  INT32_C(1658410224),  INT32_C(1774008570),  INT32_C( 649900847) },
        {  INT32_C(1696811433),  INT32_C(1658391431),  INT32_C(1773993364),  INT32_C( 649932701) } },
      { { -INT8_C( 17), -INT8_C( 68),  INT8_C(117),  INT8_C( 19),  INT8_C( 35), -INT8_C(110),  INT8_C( 13), -INT8_C( 38), -INT8_C( 80),  INT8_C(122),  INT8_C( 67),  INT8_C( 15), -INT8_C( 56), -INT8_C( 53),  INT8_C(106),  INT8_C(  1) },
        {  INT8_C( 87),  INT8_C( 17),  INT8_C( 42),  INT8_C( 85),  INT8_C( 82),  INT8_C( 85),  INT8_C( 10),  INT8_C( 69),  INT8_C(105),  INT8_C( 80),  INT8_C( 14),  INT8_C( 90),  INT8_C(100),  INT8_C( 90),  INT8_C( 37),  INT8_C( 49) },
        {  INT32_C(1474292599), -INT32_C( 165171583), -INT32_C(1081747878),  INT32_C(1404911213) },
        {  INT32_C(1474296493), -INT32_C( 165180555), -INT32_C(1081744230),  INT32_C(1404904814) } },
      { { -INT8_C(113),  INT8_C( 87), -INT8_C( 49), -INT8_C(120),  INT8_C(111),  INT8_C( 59),  INT8_C( 72), -INT8_C( 42), -INT8_C(107),  INT8_C( 44), -INT8_C( 30),  INT8_C( 32), -INT8_C( 40), -INT8_C( 60),  INT8_C(113),  INT8_C(121) },
        {  INT8_C( 78),  INT8_C( 27),  INT8_C( 23),  INT8_C(  7),  INT8_C( 51),  INT8_C(107),  INT8_C( 11),  INT8_C( 53),  INT8_C( 98),  INT8_C(  7),  INT8_C( 54),  INT8_C( 81),  INT8_C(100),  INT8_C( 72),  INT8_C(112),  INT8_C(121) },
        { -INT32_C( 666045751),  INT32_C( 462069559),  INT32_C( 348840536), -INT32_C(1265718612) },
        { -INT32_C( 666054183),  INT32_C( 462080099),  INT32_C( 348831330), -INT32_C(1265699635) } },
      { {  INT8_C( 22), -INT8_C( 75),  INT8_C( 80),  INT8_C( 22), -INT8_C( 72), -INT8_C( 87), -INT8_C( 18),  INT8_C(102),  INT8_C( 36),  INT8_C(  2),  INT8_C( 23), -INT8_C( 43), -INT8_C( 64), -INT8_C( 10), -INT8_C( 49), -INT8_C( 52) },
        {  INT8_C(  7),  INT8_C( 80),  INT8_C( 23),  INT8_C( 60),  INT8_C( 41),  INT8_C( 77),  INT8_C(107),  INT8_C( 14),  INT8_C( 41),  INT8_C( 88),  INT8_C( 77),  INT8_C( 88),  INT8_C( 47),  INT8_C(  8),  INT8_C( 37),  INT8_C( 93) },
        {  INT32_C( 622971868),  INT32_C(1209944891),  INT32_C(1914195124), -INT32_C(1634939653) },
        {  INT32_C( 622969182),  INT32_C(1209934742),  INT32_C(1914194763), -INT32_C(1634949390) } },
      { {  INT8_C( 55),  INT8_C( 40),  INT8_C( 26), -INT8_C( 75), -INT8_C( 33),  INT8_C(  9),  INT8_C( 47), -INT8_C( 31), -INT8_C( 48),  INT8_C( 34),  INT8_C(118),  INT8_C( 40), -INT8_C( 63), -INT8_C( 55), -INT8_C( 45), -INT8_C( 59) },
        {  INT8_C( 54),  INT8_C( 37),  INT8_C(117),  INT8_C( 89),  INT8_C( 21),  INT8_C( 75),  INT8_C( 68),  INT8_C(123),  INT8_C( 43),  INT8_C( 92),  INT8_C( 96),  INT8_C( 14),  INT8_C(  4),  INT8_C( 68),  INT8_C(104),  INT8_C( 23) },
        {  INT32_C( 874086172), -INT32_C(1854630325), -INT32_C(1457330827),  INT32_C(1619306465) },
        {  INT32_C( 874086989), -INT32_C(1854630960), -INT32_C(1457317875),  INT32_C(1619296436) } },
      { { -INT8_C( 32),     INT8_MIN, -INT8_C(113), -INT8_C( 30),  INT8_C( 79),  INT8_C( 71), -INT8_C( 71),  INT8_C( 16),  INT8_C(109),  INT8_C( 96), -INT8_C( 78),  INT8_C( 88), -INT8_C( 21), -INT8_C( 68),  INT8_C( 14),  INT8_C(107) },
        {  INT8_C( 48),  INT8_C( 79),  INT8_C( 58),  INT8_C( 74),  INT8_C( 55),  INT8_C( 66),  INT8_C( 75),  INT8_C( 20),  INT8_C( 88),  INT8_C( 26),  INT8_C( 44),  INT8_C( 36),  INT8_C(  2),  INT8_C( 70),  INT8_C( 33),  INT8_C(118) },
        { -INT32_C( 565067771), -INT32_C(1152267016), -INT32_C( 100183919), -INT32_C( 237994138) },
        { -INT32_C( 565088193), -INT32_C(1152262990), -INT32_C( 100172095), -INT32_C( 237985852) } }
    };

    for (size_t i = 0 ; i < (sizeof(test_vec) / sizeof(test_vec[0])) ; i++) {
      simde_v128_t a = simde_wasm_v128_load(test_vec[i].a);
      simde_v128_t b = simde_wasm_v128_load(test_vec[i].b);
      simde_v128_t c = simde_wasm_v128_load(test_vec[i].c);
      simde_v128_t r = simde_wasm_i32x4_relaxed_dot_i8x16_i7x16_add(a, b, c);
      simde_test_wasm_i32x4_assert_equal(r, simde_wasm_v128_load(test_vec[i].r));
    }
    return 0;
  #else
    fputc('\n', stdout);
    for (int i = 0 ; i < 8 ; i++) {
      simde_v128_t
        a = simde_test_wasm_i8x16_random(),
        b = simde_wasm_v128_and(simde_test_wasm_i8x16_random(), simde_wasm_i8x16_splat(INT8_MAX)),
        c = simde_test_wasm_i32x4_random(),
        r;

      r = simde_wasm_i32x4_relaxed_dot_i8x16_i7x16_add(a, b, c);

      simde_test_wasm_i8x16_write(4, a, SIMDE_TEST_VEC_POS_FIRST);
      simde_test_wasm_i8x16_write(4, b, SIMDE_TEST_VEC_POS_MIDDLE);
      simde_test_wasm_i32x4_write(4, c, SIMDE_TEST_VEC_POS_MIDDLE);
      simde_test_wasm_i32x4_write(4, r, SIMDE_TEST_VEC_POS_LAST);
    }
    return 1;
  #endif
}

SIMDE_TEST_FUNC_LIST_BEGIN
  SIMDE_TEST_FUNC_LIST_ENTRY(wasm_i16x8_relaxed_dot_i8x16_i7x16)
  SIMDE_TEST_FUNC_LIST_ENTRY(wasm_i32x4_relaxed_dot_i8x16_i7x16_add)
SIMDE_TEST_FUNC_LIST_END

#include "test-relaxed-simd-footer.h"
