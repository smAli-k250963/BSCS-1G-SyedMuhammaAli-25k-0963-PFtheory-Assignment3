#include <stdio.h>

int totalYears;

float calculateRepayment(float loan, float interest, int years)
{

    if(loan<=0)
    {
        printf("Loan fully repaid.");
        return 0;
    }
    if(years == 0)
    {
        printf("Time to repay the loan is finished.");
        return 0;
    }

    int currentYear = totalYears - years + 1;
    
    float installment = 20000;
    float extraPayment = 2000;
    
    float payment = installment + extraPayment;

    if(loan < payment)
    {
        payment = loan;
    }

    double remaining = loan - payment;

    remaining = remaining + (remaining * interest);

    printf("Year %d: Remaining Loan = %.2f\n", currentYear,remaining);

    return payment + calculateRepayment(remaining, interest, years - 1);

}

int main()
{
    float loan = 100000;
    float interest = 0.05;
    int years = 3;

    totalYears = years;

    printf("Repayment Schedule:\n");

    float totalPaid = calculateRepayment(loan, interest, years);

    printf("\nTotal repayment = %.2f\n", totalPaid);

    return 0;
}
