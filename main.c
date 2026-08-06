#include <stdio.h>

// Structure to store weather data
struct Weather
{
    float temperatureC;
    float humidity;
};

// Structure to store daily weather readings
struct Day
{
    struct Weather readings[24];
    int totalReadings;
};

// Function Prototypes
void addReading(struct Day *day, float tempC, float humidity);
void displayReadings(struct Day day);
float convertToFahrenheit(float tempC);
float averageTemperature(struct Day day);
float averageHumidity(struct Day day);
void analyzeDay(struct Day day);
int menu();

int main()
{
    struct Day today;
    today.totalReadings = 0;

    int choice;

    do
    {
        choice = menu();

        switch (choice)
        {
            case 1:
            {
                float temp, hum;

                printf("\nEnter Temperature (°C): ");
                scanf("%f", &temp);

                printf("Enter Humidity (%%): ");
                scanf("%f", &hum);

                addReading(&today, temp, hum);
                break;
            }

            case 2:
                displayReadings(today);
                break;

            case 3:
                analyzeDay(today);
                break;

            case 0:
                printf("\nThank you for using Weather Monitoring System!\n");
                break;

            default:
                printf("\nInvalid Choice! Please try again.\n");
        }

    } while(choice != 0);

    return 0;
}

// Menu
int menu()
{
    int ch;

    printf("\n=========================================\n");
    printf(" WEATHER MONITORING SYSTEM\n");
    printf("=========================================\n");

    printf("1. Add Weather Reading\n");
    printf("2. View Weather Readings\n");
    printf("3. Daily Weather Analysis\n");
    printf("0. Exit\n");

    printf("-----------------------------------------\n");
    printf("Enter your choice: ");

    scanf("%d",&ch);

    return ch;
}

// Add Reading
void addReading(struct Day *day, float tempC, float humidity)
{
    if(day->totalReadings < 24)
    {
        day->readings[day->totalReadings].temperatureC = tempC;
        day->readings[day->totalReadings].humidity = humidity;

        day->totalReadings++;

        printf("\nWeather Reading Added Successfully!\n");
    }
    else
    {
        printf("\nMaximum limit of 24 readings reached.\n");
    }
}

// Display Readings
void displayReadings(struct Day day)
{
    if(day.totalReadings == 0)
    {
        printf("\nNo weather readings available.\n");
        return;
    }

    printf("\n================ WEATHER READINGS ================\n");

    for(int i=0;i<day.totalReadings;i++)
    {
        printf("\nReading %d\n",i+1);
        printf("Temperature : %.2f °C (%.2f °F)\n",
               day.readings[i].temperatureC,
               convertToFahrenheit(day.readings[i].temperatureC));

        printf("Humidity : %.2f %%\n",
               day.readings[i].humidity);
    }
}

// Celsius to Fahrenheit
float convertToFahrenheit(float tempC)
{
    return (tempC * 9.0 / 5.0) + 32;
}

// Average Temperature
float averageTemperature(struct Day day)
{
    float sum = 0;

    for(int i=0;i<day.totalReadings;i++)
    {
        sum += day.readings[i].temperatureC;
    }

    if(day.totalReadings == 0)
        return 0;

    return sum/day.totalReadings;
}

// Average Humidity
float averageHumidity(struct Day day)
{
    float sum = 0;

    for(int i=0;i<day.totalReadings;i++)
    {
        sum += day.readings[i].humidity;
    }

    if(day.totalReadings == 0)
        return 0;

    return sum/day.totalReadings;
}

// Daily Analysis
void analyzeDay(struct Day day)
{
    if(day.totalReadings == 0)
    {
        printf("\nNo weather data available.\n");
        return;
    }

    float highestTemp = day.readings[0].temperatureC;
    float lowestTemp = day.readings[0].temperatureC;

    float highestHumidity = day.readings[0].humidity;
    float lowestHumidity = day.readings[0].humidity;

    for(int i=1;i<day.totalReadings;i++)
    {
        if(day.readings[i].temperatureC > highestTemp)
            highestTemp = day.readings[i].temperatureC;

        if(day.readings[i].temperatureC < lowestTemp)
            lowestTemp = day.readings[i].temperatureC;

        if(day.readings[i].humidity > highestHumidity)
            highestHumidity = day.readings[i].humidity;

        if(day.readings[i].humidity < lowestHumidity)
            lowestHumidity = day.readings[i].humidity;
    }

    printf("\n============= DAILY WEATHER ANALYSIS =============\n");

    printf("Total Readings : %d\n",day.totalReadings);

    printf("Average Temperature : %.2f °C (%.2f °F)\n",
           averageTemperature(day),
           convertToFahrenheit(averageTemperature(day)));

    printf("Average Humidity : %.2f %%\n",
           averageHumidity(day));

    printf("Highest Temperature : %.2f °C\n",highestTemp);

    printf("Lowest Temperature : %.2f °C\n",lowestTemp);

    printf("Highest Humidity : %.2f %%\n",highestHumidity);

    printf("Lowest Humidity : %.2f %%\n",lowestHumidity);

    if(highestTemp >= 40)
    {
        printf("\n⚠ Weather Alert : High Temperature Detected!\n");
    }

    if(highestHumidity >= 90)
    {
        printf("⚠ Weather Alert : High Humidity Detected!\n");
    }
}
