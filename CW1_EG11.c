
#include <stdio.h>
#include <time.h>

#define BUSINESS_NAME "Mobile Money Agent"

/* Defining Constants */
#define WATER_FEE        500
#define POWER_FEE        500
#define TV_FEE           800
#define SCHOOL_FEE       1000
#define HANDLING_PERCENT 1
#define MAX_FEE          5000
#define MIN_BILL         1000
#define MAX_BILL         5000000

int main(void)
{
    int category, billAmount;
    int fixedFee, handlingCharge, feeBeforeCap, feeCharged, totalToPay;
    char nextChar;               
    const char *categoryName;
    time_t now;

    printf("=========================================\n");
    printf("   MOBILE MONEY BILL PAYMENT \n");
    printf("   SENTE POINT AGENCY\n");
    printf("   E-G11\n");
    printf("=========================================\n");

    /* Input biller category */
    printf("BILLER CATEGORIES\n");
    printf("1. Water\n");
    printf("2. Power\n");
    printf("3. TV\n");
    printf("4. School Fees\n\n");

        printf("Enter biller category: ");

    if (scanf("%8d%c", &category, &nextChar) != 2 || nextChar != '\n')
    {
        printf("Invalid Biller Category: enter a whole number (1, 2, 3 or 4). "
               "No slip or total is printed.\n");
        return 1;
    }

    if (category < 1 || category > 4)
    {
        printf("Invalid Biller Category: Biller category must be 1, 2, 3 or 4. "
               "You entered %d. No slip or total is printed.\n", category);
        return 1;
    }

    /* Input bill amount */
        printf("Enter bill amount (UGX, no commas): ");

    if (scanf("%8d%c", &billAmount, &nextChar) != 2 || nextChar != '\n')
    {
        printf("Rejected: Bill amount must be a whole number of up to 8 digits, "
               "without commas. No slip or total is printed.\n");
        return 1;
    }

    if (billAmount < MIN_BILL || billAmount > MAX_BILL)
    {
        printf("Rejected: Bill amount must be from %d to %d UGX. "
               "You entered %d. No slip or total is printed.\n",
               MIN_BILL, MAX_BILL, billAmount);
        return 1;
    }

    /* Calculating the fixed fee */
    switch (category)
    {
        case 1:
            fixedFee = WATER_FEE;
            categoryName = "Water";
            break;
        case 2:
            fixedFee = POWER_FEE;
            categoryName = "Power";
            break;
        case 3:
            fixedFee = TV_FEE;
            categoryName = "TV";
            break;
        default:                 
            fixedFee = SCHOOL_FEE;
            categoryName = "School fees";
            break;
    }

    /* Calculting the handling charge */
    handlingCharge = billAmount * HANDLING_PERCENT / 100;
    feeBeforeCap = fixedFee + handlingCharge;

    if (feeBeforeCap > MAX_FEE)
    {
        feeCharged = MAX_FEE;
    }
    else
    {
        feeCharged = feeBeforeCap;
    }

    totalToPay = billAmount + feeCharged;

    /* Printing the Receipt */
    now = time(NULL);

    printf("\n=========================================\n");
    printf("              PAYMENT SLIP\n");
    printf("Receipt number     : EG11-%ld\n", (long)now);
    printf("Date and time      : %s", ctime(&now));
    printf("-----------------------------------------\n");
    printf("Biller category    : %15s\n", categoryName);
    printf("Bill amount        : UGX %11d\n", billAmount);
    printf("Fixed fee          : UGX %11d\n", fixedFee);
    printf("Handling charge 1%% : UGX %11d\n", handlingCharge);
    printf("Fee before cap     : UGX %11d\n", feeBeforeCap);
    printf("Fee charged        : UGX %11d\n", feeCharged);
    printf("-----------------------------------------\n");
    printf("TOTAL TO PAY       : UGX %11d\n", totalToPay);
    printf("=========================================\n");



    printf("THANK YOU! \n");

    return 0;
}
