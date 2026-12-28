#include <stdio.h>
#include <stdlib.h>

int main() {
    int amount;

    printf("Amount of weights: ");
    scanf("%d", &amount);

    float totalSum = 0;
    float weightSum = 0;

    for (int i = 0; i < amount; i++) {
        float weight;
        float number;
        printf("Weight %d: ", i+1);
        scanf("%f", &weight);
        weightSum += weight;
        printf("Number %d: ", i+1);
        scanf("%f", &number);
        totalSum += weight * number;
    }

    float result;

    result = totalSum / weightSum;

    printf("Your result is: %f", result);
}