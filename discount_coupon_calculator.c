#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 30
#define MAX_COUPONS 5

/* Function declarations */
int getItemCount();
void getItems(char itemNames[MAX_ITEMS][35], float itemPrices[MAX_ITEMS],
              float itemDiscPct[MAX_ITEMS], int itemCount);
float calculateOriginalTotal(float itemPrices[MAX_ITEMS], int itemCount);
float calculateDiscountedTotal(float itemPrices[MAX_ITEMS],
                               float itemDiscPct[MAX_ITEMS], int itemCount);
int findCoupon(char enteredCoupon[], char coupons[MAX_COUPONS][20],
               float couponDiscPct[MAX_COUPONS], float *discountPercent);
void displayReceipt(float originalTotal, float discountedTotal,
                    float couponPercent, int couponFound);

int main() {
    char itemNames[MAX_ITEMS][35];
    float itemPrices[MAX_ITEMS];
    float itemDiscPct[MAX_ITEMS];

    /* These are example coupons. Change them if your assignment gives others. */
    char coupons[MAX_COUPONS][20] = {
        "SAVE10", "FIRST20", "STUDENT5", "OFF15", "WELCOME"
    };
    float couponDiscPct[MAX_COUPONS] = {10, 20, 5, 15, 10};

    char enteredCoupon[20];
    float couponPercent = 0.0f;
    float originalTotal;
    float discountedTotal;
    int itemCount;
    int couponFound;

    itemCount = getItemCount();
    getItems(itemNames, itemPrices, itemDiscPct, itemCount);

    originalTotal = calculateOriginalTotal(itemPrices, itemCount);
    discountedTotal = calculateDiscountedTotal(itemPrices, itemDiscPct, itemCount);

    printf("\nEnter coupon code (or NONE): ");
    scanf("%19s", enteredCoupon);

    if (strcmp(enteredCoupon, "NONE") == 0) {
        couponFound = 1;
        couponPercent = 0.0f;
    } else {
        couponFound = findCoupon(enteredCoupon, coupons, couponDiscPct,
                                 &couponPercent);
    }

    displayReceipt(originalTotal, discountedTotal, couponPercent, couponFound);

    return 0;
}

/* Ask for the number of items and check that it is in range. */
int getItemCount() {
    int count;

    do {
        printf("How many items do you have (1 to 30)? ");
        scanf("%d", &count);

        if (count < 1 || count > MAX_ITEMS) {
            printf("Please enter a number from 1 to 30.\n");
        }
    } while (count < 1 || count > MAX_ITEMS);

    return count;
}

/* Read each item's name, price, and discount percentage. */
void getItems(char itemNames[MAX_ITEMS][35], float itemPrices[MAX_ITEMS],
              float itemDiscPct[MAX_ITEMS], int itemCount) {
    int i;

    for (i = 0; i < itemCount; i++) {
        printf("\nItem %d name (one word): ", i + 1);
        scanf("%34s", itemNames[i]);

        do {
            printf("Price of %s (0 or more): ", itemNames[i]);
            scanf("%f", &itemPrices[i]);
            if (itemPrices[i] < 0) {
                printf("Price cannot be negative. Try again.\n");
            }
        } while (itemPrices[i] < 0);

        do {
            printf("Discount for %s (0 to 100): ", itemNames[i]);
            scanf("%f", &itemDiscPct[i]);
            if (itemDiscPct[i] < 0 || itemDiscPct[i] > 100) {
                printf("Discount must be between 0 and 100. Try again.\n");
            }
        } while (itemDiscPct[i] < 0 || itemDiscPct[i] > 100);
    }
}

/* Add the prices before applying any discounts. */
float calculateOriginalTotal(float itemPrices[MAX_ITEMS], int itemCount) {
    float total = 0.0f;
    int i;

    for (i = 0; i < itemCount; i++) {
        total = total + itemPrices[i];
    }

    return total;
}

/* Apply each item's discount and add the discounted prices. */
float calculateDiscountedTotal(float itemPrices[MAX_ITEMS],
                               float itemDiscPct[MAX_ITEMS], int itemCount) {
    float total = 0.0f;
    float discountedUnit;
    int i;

    for (i = 0; i < itemCount; i++) {
        discountedUnit = itemPrices[i] * (1.0f - itemDiscPct[i] / 100.0f);
        total = total + discountedUnit;
    }

    return total;
}

/* Search the stored coupon list. Return 1 if found, otherwise return 0. */
int findCoupon(char enteredCoupon[], char coupons[MAX_COUPONS][20],
               float couponDiscPct[MAX_COUPONS], float *discountPercent) {
    int i;

    for (i = 0; i < MAX_COUPONS; i++) {
        if (strcmp(enteredCoupon, coupons[i]) == 0) {
            *discountPercent = couponDiscPct[i];
            return 1;
        }
    }

    return 0;
}

/* Apply the coupon and show the totals. */
void displayReceipt(float originalTotal, float discountedTotal,
                    float couponPercent, int couponFound) {
    float finalPrice;
    float totalSavings;

    if (couponFound == 0) {
        printf("\nThat coupon code is invalid. No coupon discount was applied.\n");
        couponPercent = 0.0f;
    }

    finalPrice = discountedTotal * (1.0f - couponPercent / 100.0f);
    totalSavings = originalTotal - finalPrice;

    printf("\n----- BILL -----\n");
    printf("Total before discounts: %.2f\n", originalTotal);
    printf("Total after item discounts: %.2f\n", discountedTotal);
    printf("Coupon discount: %.0f%%\n", couponPercent);
    printf("Total savings: %.2f\n", totalSavings);
    printf("Final price: %.2f\n", finalPrice);
}