#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h> //Windows sleep: Sleep(ms)
#else
#include <unistd.h> // Linux/Mac sleep: sleep(s)
#endif

int main()
{

    int choice;
    printf("Choose time format:\n");
    printf("1. 12-hour format (AM/PM)\n");
    printf("2. 24-hour format\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    while (1)
    {


        // clear the screen
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
// clear screen


        time_t now = time(NULL);
        struct tm *local = localtime(&now);
        int hour24 = local->tm_hour;
        int minute = local->tm_min;
        int second = local->tm_sec;
        int day = local->tm_mday;
        int month = local->tm_mon + 1;    // bcs months are 0-11 in C
        int year = local->tm_year + 1900; // bcs years since 1900 in C
        int hour12;
        char ampm[3];

        // conveting 24-hour to 12-hour format
        if (hour24 == 0)
        {
            hour12 = 12; // midnight
            sprintf(ampm, "AM");
        }
        else if (hour24 == 12)
        {
            hour12 = 12; // noon
            sprintf(ampm, "PM");
        }
        else if (hour24 < 12)
        {
            hour12 = hour24; // morning
            sprintf(ampm, "AM");
        }
        else
        {
            hour12 = hour24 - 12;
            sprintf(ampm, "PM");
        }

        if (choice == 1)
        {
        
        printf("Date: %02d-%02d-%04d\n", day, month, year);
        // PRINT 12-HOUR FORMAT
        printf("Time: %02d:%02d:%02d %s\n",
               hour12, minute, second, ampm);
    }
    else if (choice == 2)
    {
        printf("Date: %02d-%02d-%04d\n", day, month, year);
        // PRINT 24-HOUR FORMAT
        printf("Time: %02d:%02d:%02d\n",
               hour24, minute, second);
    }
    else
    {
        printf("Invalid choice! Showing 12-hour time by default.\n");
        printf("Date: %02d-%02d-%04d\n", day, month, year);
        printf("Time: %02d:%02d:%02d %s\n", hour12, minute, second, ampm);
    }

#ifdef _WIN32
    Sleep(1000);
#else
    sleep(1);
#endif

    }

    return 0;
}