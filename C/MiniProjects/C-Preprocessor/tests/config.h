/* Application configuration settings */
#define BUFFER_SIZE 128
#define TAX_RATE 18
#define ADD_BONUS(amount, bonus) ((amount) + (bonus))

int check_limit(int val) {
    // Ensure value fits inside buffer
    return val <= BUFFER_SIZE;
}

