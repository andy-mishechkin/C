#include <stdlib.h>
#include <stdbool.h>

typedef unsigned long long ull;

extern ull *productFib(ull prod);
static void dotest(ull product, const ull expected[3]);

Test(productFib, SampleTests) {
    dotest(0, (ull[3]) { 0, 1, true });
    dotest(1, (ull[3]) { 1, 1, true });
    dotest(2, (ull[3]) { 1, 2, true });
    dotest(3, (ull[3]) { 2, 3, false });
    dotest(4, (ull[3]) { 2, 3, false });
    dotest(5, (ull[3]) { 2, 3, false });
    dotest(6, (ull[3]) { 2, 3, true });
    dotest(7, (ull[3]) { 3, 5, false });
    dotest(105, (ull[3]) { 13, 21, false });
    dotest(2563195080744681828ull, (ull[3]) { 1836311903, 2971215073, false });
    dotest(5456077604922913920ull, (ull[3]) { 2971215073, 4807526976, false });
}

static void dotest(ull product, const ull expected[3]) {
    static const size_t mem_size = 3 * sizeof *expected;
    ull *actual = productFib(product);

    cr_assert_arr_eq(actual, expected, mem_size,
        "for product %llu\n"
        "expected { %llu, %llu, %llu }\n"
        "but got  { %llu, %llu, %llu }",
        product,
        expected[0], expected[1], expected[2],
        actual  [0], actual  [1], actual  [2]
    );
    free(actual);
}