#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TRIPS 100
#define NAME_LEN 50
#define PLATE_LEN 20
#define ROUTE_LEN 60

/* Standard TODA fare rules (adjust as needed) */
#define BASE_FARE 15.00f       /* First 2 km per passenger */
#define BASE_KM 2.0f
#define EXTRA_KM_RATE 3.00f    /* Per additional km per passenger */
#define DISCOUNT_RATE 0.20f    /* 20% Senior / PWD / Student discount */

typedef struct {
    int trip_id;
    char driver_name[NAME_LEN];
    char body_number[PLATE_LEN];
    char route[ROUTE_LEN];
    int passengers;
    float distance_km;
    int discounted;            /* 1 = Student/Senior/PWD, 0 = Regular */
    float total_fare;
    int active;                /* 1 = valid record, 0 = empty/deleted slot */
} TripLog;

/* Function Prototypes */
void clear_input_buffer(void);
void trim_newline(char *str);
int contains_ignore_case(const char *haystack, const char *needle);
void compute_fare(TripLog *t);
int find_index_by_trip_id(const TripLog list[], int capacity, int trip_id);
int next_trip_id(const TripLog list[], int capacity);
void print_menu(void);
void add_trip(TripLog list[], int capacity);
void display_all_trips(const TripLog list[], int capacity);
void search_trips(const TripLog list[], int capacity);
void update_trip(TripLog list[], int capacity);
void delete_trip(TripLog list[], int capacity);
void show_summary(const TripLog list[], int capacity);

int main(void) {
    TripLog logs[MAX_TRIPS] = {0};
    int choice = 0;

    printf("====================================================\n");
    printf("      TODA TRICYCLE FARE LOGBOOK SYSTEM (LITE)\n");
    printf("====================================================\n");

    do {
        print_menu();
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number from 1 to 7.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_trip(logs, MAX_TRIPS);
                break;
            case 2:
                display_all_trips(logs, MAX_TRIPS);
                break;
            case 3:
                search_trips(logs, MAX_TRIPS);
                break;
            case 4:
                update_trip(logs, MAX_TRIPS);
                break;
            case 5:
                delete_trip(logs, MAX_TRIPS);
                break;
            case 6:
                show_summary(logs, MAX_TRIPS);
                break;
            case 7:
                printf("Exiting Tricycle Fare Logbook. Drive safely!\n");
                break;
            default:
                printf("Choice out of range. Please select 1 to 7.\n");
                break;
        }
    } while (choice != 7);

    return 0;
}

void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* flush leftover characters */
    }
}

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int contains_ignore_case(const char *haystack, const char *needle) {
    if (*needle == '\0') {
        return 1;
    }
    for (size_t i = 0; haystack[i] != '\0'; i++) {
        size_t j = 0;
        while (haystack[i + j] != '\0' && needle[j] != '\0' &&
               tolower((unsigned char)haystack[i + j]) == tolower((unsigned char)needle[j])) {
            j++;
        }
        if (needle[j] == '\0') {
            return 1;
        }
    }
    return 0;
}

void compute_fare(TripLog *t) {
    if (t == NULL) {
        return;
    }
    float per_head = BASE_FARE;
    if (t->distance_km > BASE_KM) {
        per_head += (t->distance_km - BASE_KM) * EXTRA_KM_RATE;
    }
    float gross = per_head * (float)t->passengers;
    if (t->discounted) {
        gross *= (1.0f - DISCOUNT_RATE);
    }
    t->total_fare = gross;
}

int find_index_by_trip_id(const TripLog list[], int capacity, int trip_id) {
    for (int i = 0; i < capacity; i++) {
        if (list[i].active && list[i].trip_id == trip_id) {
            return i;
        }
    }
    return -1;
}

int next_trip_id(const TripLog list[], int capacity) {
    int max_id = 100;
    for (int i = 0; i < capacity; i++) {
        if (list[i].active && list[i].trip_id > max_id) {
            max_id = list[i].trip_id;
        }
    }
    return max_id + 1;
}

void print_menu(void) {
    printf("\n--- TODA LOGBOOK MENU ---\n");
    printf("1. Log New Trip\n");
    printf("2. View All Trip Logs\n");
    printf("3. Search Trip (by Trip ID or Driver Name)\n");
    printf("4. Update Trip Record\n");
    printf("5. Delete Trip Record\n");
    printf("6. Daily Fare & Passenger Summary\n");
    printf("7. Exit\n");
}

void add_trip(TripLog list[], int capacity) {
    int slot = -1;
    for (int i = 0; i < capacity; i++) {
        if (!list[i].active) {
            slot = i;
            break;
        }
    }

    if (slot == -1) {
        printf("Logbook is full (%d maximum trips).\n", capacity);
        return;
    }

    TripLog *t = &list[slot];
    t->trip_id = next_trip_id(list, capacity);

    printf("Driver Name: ");
    fgets(t->driver_name, NAME_LEN, stdin);
    trim_newline(t->driver_name);

    printf("Tricycle Body / Plate No.: ");
    fgets(t->body_number, PLATE_LEN, stdin);
    trim_newline(t->body_number);

    printf("Route (Origin - Destination): ");
    fgets(t->route, ROUTE_LEN, stdin);
    trim_newline(t->route);

    printf("Number of Passengers (1-6): ");
    while (scanf("%d", &t->passengers) != 1 || t->passengers < 1 || t->passengers > 6) {
        printf("Enter a valid passenger count (1-6): ");
        clear_input_buffer();
    }
    clear_input_buffer();

    printf("Distance (km): ");
    while (scanf("%f", &t->distance_km) != 1 || t->distance_km <= 0.0f) {
        printf("Enter a positive distance in km: ");
        clear_input_buffer();
    }
    clear_input_buffer();

    printf("Apply 20%% Student/Senior/PWD Discount? (1 = Yes, 0 = No): ");
    while (scanf("%d", &t->discounted) != 1 || (t->discounted != 0 && t->discounted != 1)) {
        printf("Enter 1 for Yes or 0 for No: ");
        clear_input_buffer();
    }
    clear_input_buffer();

    compute_fare(t);
    t->active = 1;

    printf("Trip logged! Trip ID: %d | Computed Fare: PHP %.2f\n", t->trip_id, t->total_fare);
}

void display_all_trips(const TripLog list[], int capacity) {
    int count = 0;
    printf("\n%-6s %-20s %-10s %-24s %-5s %-7s %-6s %-10s\n",
           "ID", "Driver", "Body No.", "Route", "Pax", "Km", "Disc", "Fare(PHP)");
    printf("-----------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < capacity; i++) {
        if (list[i].active) {
            const TripLog *t = &list[i];
            printf("%-6d %-20s %-10s %-24s %-5d %-7.1f %-6s %-10.2f\n",
                   t->trip_id, t->driver_name, t->body_number, t->route,
                   t->passengers, t->distance_km,
                   t->discounted ? "20%" : "None", t->total_fare);
            count++;
        }
    }

    if (count == 0) {
        printf("No trip records logged yet.\n");
    } else {
        printf("Total logged trips: %d\n", count);
    }
}

void search_trips(const TripLog list[], int capacity) {
    int mode = 0;
    printf("Search by: 1. Trip ID   2. Driver Name\nChoice: ");
    if (scanf("%d", &mode) != 1) {
        printf("Invalid option.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (mode == 1) {
        int id = 0;
        printf("Enter Trip ID: ");
        if (scanf("%d", &id) != 1) {
            printf("Invalid Trip ID.\n");
            clear_input_buffer();
            return;
        }
        clear_input_buffer();

        int idx = find_index_by_trip_id(list, capacity, id);
        if (idx == -1) {
            printf("No trip found with ID %d.\n", id);
        } else {
            const TripLog *t = &list[idx];
            printf("\nTrip ID: %d | Driver: %s (%s)\n", t->trip_id, t->driver_name, t->body_number);
            printf("Route: %s | Passengers: %d | Distance: %.1f km\n", t->route, t->passengers, t->distance_km);
            printf("Discount: %s | Total Fare: PHP %.2f\n", t->discounted ? "Yes (20%)" : "No", t->total_fare);
        }
    } else if (mode == 2) {
        char query[NAME_LEN];
        int found = 0;
        printf("Enter Driver Name (or keyword): ");
        fgets(query, NAME_LEN, stdin);
        trim_newline(query);

        for (int i = 0; i < capacity; i++) {
            if (list[i].active && contains_ignore_case(list[i].driver_name, query)) {
                const TripLog *t = &list[i];
                printf("ID: %d | Driver: %s (%s) | Route: %s | Pax: %d | Fare: PHP %.2f\n",
                       t->trip_id, t->driver_name, t->body_number, t->route, t->passengers, t->total_fare);
                found = 1;
            }
        }
        if (!found) {
            printf("No trips found matching driver \"%s\".\n", query);
        }
    } else {
        printf("Invalid search choice.\n");
    }
}

void update_trip(TripLog list[], int capacity) {
    int id = 0;
    printf("Enter Trip ID to update: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid Trip ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    int idx = find_index_by_trip_id(list, capacity, id);
    if (idx == -1) {
        printf("Trip ID %d not found.\n", id);
        return;
    }

    TripLog *t = &list[idx];
    printf("Updating Trip #%d (Driver: %s)...\n", t->trip_id, t->driver_name);

    printf("New Route: ");
    fgets(t->route, ROUTE_LEN, stdin);
    trim_newline(t->route);

    printf("New Passenger Count (1-6): ");
    while (scanf("%d", &t->passengers) != 1 || t->passengers < 1 || t->passengers > 6) {
        printf("Enter a valid passenger count (1-6): ");
        clear_input_buffer();
    }
    clear_input_buffer();

    printf("New Distance (km): ");
    while (scanf("%f", &t->distance_km) != 1 || t->distance_km <= 0.0f) {
        printf("Enter a positive distance in km: ");
        clear_input_buffer();
    }
    clear_input_buffer();

    printf("Apply 20%% Discount? (1 = Yes, 0 = No): ");
    while (scanf("%d", &t->discounted) != 1 || (t->discounted != 0 && t->discounted != 1)) {
        printf("Enter 1 for Yes or 0 for No: ");
        clear_input_buffer();
    }
    clear_input_buffer();

    compute_fare(t);
    printf("Trip #%d updated. New Total Fare: PHP %.2f\n", t->trip_id, t->total_fare);
}

void delete_trip(TripLog list[], int capacity) {
    int id = 0;
    printf("Enter Trip ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid Trip ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    int idx = find_index_by_trip_id(list, capacity, id);
    if (idx == -1) {
        printf("Trip ID %d not found.\n", id);
        return;
    }

    printf("Deleted Trip #%d (Driver: %s, Fare: PHP %.2f).\n",
           list[idx].trip_id, list[idx].driver_name, list[idx].total_fare);
    list[idx].active = 0;
}

void show_summary(const TripLog list[], int capacity) {
    int total_trips = 0;
    int total_pax = 0;
    float total_km = 0.0f;
    float total_revenue = 0.0f;

    for (int i = 0; i < capacity; i++) {
        if (list[i].active) {
            total_trips++;
            total_pax += list[i].passengers;
            total_km += list[i].distance_km;
            total_revenue += list[i].total_fare;
        }
    }

    printf("\n--- DAILY LOGBOOK SUMMARY ---\n");
    printf("Total Trips Logged  : %d / %d\n", total_trips, capacity);
    printf("Total Passengers    : %d\n", total_pax);
    printf("Total Distance      : %.1f km\n", total_km);
    printf("Total Fare Collected: PHP %.2f\n", total_revenue);
}