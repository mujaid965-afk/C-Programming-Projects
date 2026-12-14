
/*
 * Project Name : Dynamic Sensor Monitoring System
 * Filename     : dynamic_sensor_monitor.c
 * Language     : C
 *
 * Description:
 * A dynamic sensor database application using:
 * - Structures and nested structures
 * - typedef
 * - Pointers and pointer arithmetic
 * - calloc(), realloc(), free()
 * - Functions with structure pointers
 *
 * Author: Your Name
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------
   1. Structure Definitions
   ------------------------------------------------ */

// Location structure
typedef struct
{
    int x;
    int y;

} Location;


// Sensor structure
typedef struct
{
    int id;
    char name[20];
    float temperature;
    float pressure;

    Location position;

} Sensor;


/* ------------------------------------------------
   2. Function Declarations
   ------------------------------------------------ */

void inputSensors(Sensor *ptr, int start, int end);

void displaySensors(Sensor *ptr, int n);

float calculateAverage(Sensor *ptr, int n);

void updateTemperature(
    Sensor *ptr,
    int id,
    float newTemp,
    int n
);


/* ------------------------------------------------
   3. Input Sensor Information
   ------------------------------------------------ */

void inputSensors(Sensor *ptr, int start, int end)
{
    for(int i = start; i < end; i++)
    {
        printf("\nSensor %d:\n", i + 1);

        printf("ID = ");
        if(scanf("%d", &(ptr + i)->id) != 1)
        {
            printf("Invalid ID input.\n");
            exit(EXIT_FAILURE);
        }

        printf("Name = ");
        if(scanf("%19s", (ptr + i)->name) != 1)
        {
            printf("Invalid name input.\n");
            exit(EXIT_FAILURE);
        }

        printf("Temperature = ");
        if(scanf("%f", &(ptr + i)->temperature) != 1)
        {
            printf("Invalid temperature input.\n");
            exit(EXIT_FAILURE);
        }

        printf("Pressure = ");
        if(scanf("%f", &(ptr + i)->pressure) != 1)
        {
            printf("Invalid pressure input.\n");
            exit(EXIT_FAILURE);
        }

        printf("X and Y position = ");

        if(scanf("%d %d",
                &(ptr + i)->position.x,
                &(ptr + i)->position.y) != 2)
        {
            printf("Invalid position input.\n");
            exit(EXIT_FAILURE);
        }
    }
}


/* ------------------------------------------------
   4. Display Sensor Information
   ------------------------------------------------ */

void displaySensors(Sensor *ptr, int n)
{
    printf("\n========== SENSOR DATABASE ==========\n");

    for(int i = 0; i < n; i++)
    {
        printf("\nSensor %d:\n", i + 1);

        printf("ID          = %d\n", (ptr + i)->id);

        printf("Name        = %s\n", (ptr + i)->name);

        printf("Temperature = %.2f\n",
               (ptr + i)->temperature);

        printf("Pressure    = %.2f\n",
               (ptr + i)->pressure);

        printf("Position X  = %d\n",
               (ptr + i)->position.x);

        printf("Position Y  = %d\n",
               (ptr + i)->position.y);
    }

    printf("\n=====================================\n");
}


/* ------------------------------------------------
   5. Calculate Average Temperature
   ------------------------------------------------ */

float calculateAverage(Sensor *ptr, int n)
{
    float sum = 0.0f;

    for(int i = 0; i < n; i++)
    {
        sum += (ptr + i)->temperature;
    }

    return sum / n;
}


/* ------------------------------------------------
   6. Update Sensor Temperature
   ------------------------------------------------ */

void updateTemperature(
    Sensor *ptr,
    int id,
    float newTemp,
    int n)
{
    int found = 0;

    for(int i = 0; i < n; i++)
    {
        // Temporary pointer to current sensor
        Sensor *current = ptr + i;

        // Search for matching sensor ID
        if(current->id == id)
        {
            // Update temperature
            current->temperature = newTemp;

            printf("\nTemperature updated successfully "
                   "for Sensor ID %d.\n", id);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nSensor ID %d not found.\n", id);
    }
}


/* ------------------------------------------------
   7. Main Function
   ------------------------------------------------ */

int main()
{
    int n;
    int extra;
    int targetID;
    float newTemp;

    Sensor *ptr = NULL;


    /* Step 1: Get initial number of sensors */

    printf("Enter number of sensors to register: ");

    if(scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid number of sensors.\n");
        return EXIT_FAILURE;
    }


    /* Step 2: Allocate memory using calloc() */

    ptr = calloc((size_t)n, sizeof(Sensor));

    if(ptr == NULL)
    {
        printf("Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    printf("\nMemory allocated successfully.\n");


    /* Step 3: Input initial sensor records */

    inputSensors(ptr, 0, n);


    /* Step 4: Display initial sensor database */

    displaySensors(ptr, n);


    /* Step 5: Calculate average temperature */

    printf("\nAverage temperature = %.2f\n",
           calculateAverage(ptr, n));


    /* Step 6: Update sensor temperature */

    printf("\nEnter Sensor ID to update: ");

    if(scanf("%d", &targetID) != 1)
    {
        printf("Invalid sensor ID.\n");
        free(ptr);
        return EXIT_FAILURE;
    }

    printf("Enter new temperature: ");

    if(scanf("%f", &newTemp) != 1)
    {
        printf("Invalid temperature.\n");
        free(ptr);
        return EXIT_FAILURE;
    }

    updateTemperature(ptr, targetID, newTemp, n);


    /* Step 7: Display updated database */

    displaySensors(ptr, n);


    /* Step 8: Calculate updated average */

    printf("\nUpdated average temperature = %.2f\n",
           calculateAverage(ptr, n));


    /* Step 9: Get number of additional sensors */

    printf("\nHow many additional sensors to add? ");

    if(scanf("%d", &extra) != 1 || extra < 0)
    {
        printf("Invalid additional sensor count.\n");
        free(ptr);
        ptr = NULL;
        return EXIT_FAILURE;
    }


    /* Step 10: Resize memory using realloc() */

    if(extra > 0)
    {
        // Save original number of sensors
        int oldCount = n;

        // Calculate new total number of sensors
        int newCount = oldCount + extra;

        // Check for integer overflow before allocation
        if(newCount < oldCount)
        {
            printf("Sensor count overflow.\n");
            free(ptr);
            ptr = NULL;
            return EXIT_FAILURE;
        }

        // Temporary pointer protects original allocation
        Sensor *temp = realloc(
            ptr,
            (size_t)newCount * sizeof(Sensor)
        );

        if(temp == NULL)
        {
            printf("Reallocation failed.\n");
            printf("Original sensor database is preserved.\n");

            // Continue using original allocation
        }
        else
        {
            // Update pointer only after successful realloc()
            ptr = temp;

            // Update total sensor count
            n = newCount;

            printf("\nMemory resized successfully.\n");

            // Input ONLY newly added sensor records
            inputSensors(ptr, oldCount, n);
        }
    }


    /* Step 11: Display final sensor database */

    displaySensors(ptr, n);


    /* Step 12: Calculate final average temperature */

    printf("\nFinal average temperature = %.2f\n",
           calculateAverage(ptr, n));


    /* Step 13: Release dynamically allocated memory */

    free(ptr);

    ptr = NULL;

    printf("\nMemory released successfully.\n");
    printf("Sensor database closed.\n");


    return EXIT_SUCCESS;
}
