
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Check if string is a valid number
int is_valid_number(const char *str) {
    int dot_count = 0;
    if (*str == '\0') return 0;
    while (*str) {
        if (*str == '.') {
            dot_count++;
            if (dot_count > 1) return 0;
        } else if (!isdigit(*str)) {
            return 0;
        }
        str++;
    }
    return 1;
}

// Check if input is END
int is_end_command(const char *str) {
    return strcmp(str, "END") == 0;
}

// Get and validate distance
double get_valid_distance(const char *prompt) {
    char input[50];
    double distance = 0;
    while (1) {
        printf("%s", prompt);
        scanf("%s", input);
        if (is_end_command(input)) return -1; // signal to exit
        if (is_valid_number(input)) {
            distance = atof(input);
            if (distance > 0) return distance;
        }
        printf("Invalid distance! Please enter a positive number.\n");
    }
}

// Get and validate time
void get_valid_time(int *hours, int *minutes, int *seconds) {
    char input[50];
    while (1) {
        printf("Enter recent running time (format hh:mm:ss or mm:ss): ");
        scanf("%s", input);

        int h = 0, m = 0, s = 0;
        int count = sscanf(input, "%d:%d:%d", &h, &m, &s);
        if (count == 2) { // mm:ss format
            s = m;
            m = h;
            h = 0;
        }

        if ((count == 2 || count == 3) && m >= 0 && m < 60 && s >= 0 && s < 60 && h >= 0) {
            *hours = h;
            *minutes = m;
            *seconds = s;
            return;
        }
        printf("Invalid time format! Please use hh:mm:ss or mm:ss and ensure values are correct.\n");
    }
}

// Calculate and display estimated time
void calculate_estimated_time(double pace_per_km, double target_distance) {
    double estimated_seconds = pace_per_km * target_distance;
    int est_hours = (int)(estimated_seconds / 3600);
    int est_minutes = (int)((estimated_seconds - est_hours * 3600) / 60);
    int est_seconds = (int)(estimated_seconds - est_hours * 3600 - est_minutes * 60);

    printf("Estimated time to run %.2f km: %02d:%02d:%02d\n", target_distance, est_hours, est_minutes, est_seconds);
}

int main() {
    int hours = 0, minutes = 0, seconds = 0;

    // Step 1: Get recent distance
    double recent_distance = get_valid_distance("Enter recent running distance (km): ");
    if (recent_distance == -1) {
        printf("Exit program.\n");
        return 0;
    }

    // Step 2: Get recent time
    get_valid_time(&hours, &minutes, &seconds);

    // Calculate pace
    double total_seconds = hours * 3600 + minutes * 60 + seconds;
    double pace_per_km = total_seconds / recent_distance;

    // Step 3: Loop for target distance until END
    while (1) {
        char input[50];
        printf("Enter target running distance (km): ");
        scanf("%s", input);
        if (is_end_command(input)) {
            printf("Exit program.\n");
            break;
        }
        if (is_valid_number(input)) {
            double target_distance = atof(input);
            if (target_distance > 0) {
                calculate_estimated_time(pace_per_km, target_distance);
                continue;
            }
        }
        printf("Invalid distance! Please enter a positive number.\n");
    }

    return 0;
}
