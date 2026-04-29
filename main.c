#include <stdio.h>
#include <stdlib.h>

struct Supply {
    char name[50];
    char category[30];
    float weight;
    float urgency;
    float ratio;
    float quantity_loaded;
};

void sortSupplies(struct Supply supplies[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (supplies[i].ratio < supplies[j].ratio) {
                struct Supply temp = supplies[i];
                supplies[i] = supplies[j];
                supplies[j] = temp;
            }
        }
    }
}

int main() {
    int n;
    float cargoCapacity;

    printf("========== CARGO OPTIMIZER - DISASTER RELIEF ==========\n\n");
    printf("Enter number of relief supplies: ");

    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid number of supplies\n");
        return 1;
    }

    struct Supply *supplies = malloc(n * sizeof(struct Supply));
    if (!supplies) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Supply Item %d ---\n", i + 1);

        printf("Enter supply name: ");
        if (scanf("%49s", supplies[i].name) != 1) {
            fprintf(stderr, "Invalid input\n");
            free(supplies);
            return 1;
        }

        printf("Enter category (Medical/Water/Food/Shelter/Other): ");
        if (scanf("%29s", supplies[i].category) != 1) {
            fprintf(stderr, "Invalid input\n");
            free(supplies);
            return 1;
        }

        printf("Enter weight (kg) of %s: ", supplies[i].name);
        if (scanf("%f", &supplies[i].weight) != 1 || supplies[i].weight <= 0) {
            fprintf(stderr, "Invalid weight\n");
            free(supplies);
            return 1;
        }

        printf("Enter urgency score (1-10) for %s: ", supplies[i].name);
        if (scanf("%f", &supplies[i].urgency) != 1 || supplies[i].urgency < 0) {
            fprintf(stderr, "Invalid urgency score\n");
            free(supplies);
            return 1;
        }

        supplies[i].ratio = supplies[i].urgency / supplies[i].weight;
        supplies[i].quantity_loaded = 0.0f;
    }

    printf("\nEnter total cargo capacity (kg): ");
    if (scanf("%f", &cargoCapacity) != 1 || cargoCapacity <= 0) {
        fprintf(stderr, "Invalid cargo capacity\n");
        free(supplies);
        return 1;
    }

    sortSupplies(supplies, n);

    printf("\n\n========== SUPPLIES SORTED BY URGENCY/WEIGHT RATIO ==========\n");
    printf("%-20s %-15s %-12s %-12s %-15s\n",
           "Supply", "Category", "Weight(kg)", "Urgency", "U/W Ratio");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-20s %-15s %-12.2f %-12.2f %-15.4f\n",
               supplies[i].name, supplies[i].category,
               supplies[i].weight, supplies[i].urgency, supplies[i].ratio);
    }

    float remainingCapacity = cargoCapacity;
    float totalUrgency = 0.0f;

    printf("\n\n========== CARGO ALLOCATION PROCESS (GREEDY) ==========\n");
    printf("%-20s %-15s %-15s %-15s\n",
           "Supply", "Weight Loaded", "Urgency Gained", "Remaining Cap.");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        if (remainingCapacity <= 0.0f) break;

        if (supplies[i].weight <= remainingCapacity) {
            supplies[i].quantity_loaded = supplies[i].weight;
            totalUrgency += supplies[i].urgency;
            remainingCapacity -= supplies[i].weight;
            printf("%-20s %-15.2f %-15.2f %-15.2f (Full)\n",
                   supplies[i].name, supplies[i].quantity_loaded,
                   supplies[i].urgency, remainingCapacity);
        } else {
            float fraction = remainingCapacity / supplies[i].weight;
            supplies[i].quantity_loaded = remainingCapacity;
            float urgencyGained = supplies[i].urgency * fraction;
            totalUrgency += urgencyGained;
            printf("%-20s %-15.2f %-15.2f %-15.2f (Fractional: %.1f%%)\n",
                   supplies[i].name, supplies[i].quantity_loaded,
                   urgencyGained, 0.0f, fraction * 100);
            remainingCapacity = 0.0f;
        }
    }

    printf("\n\n========== FINAL LOADING PLAN ==========\n");
    printf("Total Cargo Capacity: %.2f kg\n", cargoCapacity);
    printf("Cargo Used: %.2f kg\n", cargoCapacity - remainingCapacity);
    printf("Cargo Remaining: %.2f kg\n", remainingCapacity);
    printf("Total Urgency Score Achieved: %.2f\n", totalUrgency);
    printf("Capacity Utilization: %.2f%%\n",
           ((cargoCapacity - remainingCapacity) / cargoCapacity) * 100);

    printf("\n========== ITEMS TO LOAD ==========\n");
    printf("%-20s %-15s %-15s\n", "Supply", "Category", "Quantity (kg)");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        if (supplies[i].quantity_loaded > 0) {
            printf("%-20s %-15s %-15.2f\n",
                   supplies[i].name, supplies[i].category,
                   supplies[i].quantity_loaded);
        }
    }

    free(supplies);
    return 0;
}