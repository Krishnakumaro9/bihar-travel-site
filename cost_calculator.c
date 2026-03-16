#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Place {
    char name[50];
    int distance;
};

float getRate(char transport[]) {
    if (strcmp(transport, "Bus") == 0) return 5.0;
    if (strcmp(transport, "CAR") == 0) return 10.0;
    if (strcmp(transport, "VIPCAR") == 0 || strcmp(transport, "VIP CAR") == 0) return 20.0;
    return 0.0;
}

int main() {
    struct Place places[] = {
        {"BodhGaya", 120},
        {"Nalanda", 90},
        {"Rajgir", 100},
        {"Barabar", 140},
        {"Maner", 300},
        {"Vikramshila", 250},
        {"Valmiki", 300},
        {"GandhiGhat", 100},
        {"BiharMuseum", 150}
    };

    int numPlaces = sizeof(places) / sizeof(places[0]);

    char destination[50], transport[20];
    int people, found = 0, distance = 0;
    float rate, total;

    printf("Available Destinations:\n");
    for (int i = 0; i < numPlaces; i++) {
        printf("- %s (%d km)\n", places[i].name, places[i].distance);
    }

    printf("\nEnter destination (e.g., BodhGaya): ");
    scanf("%s", destination);

    printf("Enter transport type (Bus / CAR / VIPCAR): ");
    scanf("%s", transport);

    printf("Enter number of travelers: ");
    scanf("%d", &people);

    // Search for destination
    for (int i = 0; i < numPlaces; i++) {
        if (strcmp(destination, places[i].name) == 0) {
            distance = places[i].distance;
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("❌ Destination not found.\n");
        return 1;
    }

    rate = getRate(transport);
    if (rate == 0.0) {
        printf("❌ Invalid transport type.\n");
        return 1;
    }

    total = distance * rate * people;

    // Output
    printf("\n🧮 Travel Cost Estimate\n");
    printf("----------------------------\n");
    printf("Destination     : %s\n", destination);
    printf("Transport Type  : %s\n", transport);
    printf("Distance        : %d km\n", distance);
    printf("Travelers       : %d\n", people);
    printf("Rate per km     : ₹%.2f\n", rate);
    printf("Total Cost      : ₹%.2f\n", total);

    // Save to file
    FILE *fp = fopen("cost.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "🧮 Travel Cost SummarAy\n----------------------------\n");
        fprintf(fp, "Destination     : %s\n", destination);
        fprintf(fp, "Transport Type  : %s\n", transport);
        fprintf(fp, "Distance        : %d km\n", distance);
        fprintf(fp, "Travelers       : %d\n", people);
        fprintf(fp, "Rate per km     : ₹%.2f\n", rate);
        fprintf(fp, "Total Cost      : ₹%.2f\n", total);
        fclose(fp);
        printf("\n✅ Cost summary saved to cost.txt\n");
    } else {
        printf("\n⚠️ Could not write to cost.txt\n");
    }

    return 0;
}


