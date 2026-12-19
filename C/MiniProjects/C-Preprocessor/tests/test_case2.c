#   include   <config.h>
#include "math_utils.h"

#  define   DISCOUNT   50
#define   TOTAL_BILL(price, qty, extra)   (((price) * (qty)) - 50 + (extra))

/* Main billing routine
   combines config.h and math_utils.h */
int main() {
    int items[BUFFER_SIZE];
    int tax = TAX_RATE;
    int subtotal = TOTAL_BILL(200, 3, 25);
    int final_bill = ADD_BONUS(subtotal, tax);

    // Check buffer limit and division preservation
    int avg = final_bill / 3;
    if (check_limit(100)) {
        return avg + SQUARE(4);
    }
    return 0;
}

