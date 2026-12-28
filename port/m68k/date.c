// date.c
// The date and time for the listing and the DATE directive

#include "assembler.h"

#include <time.h>

char date_text[64];

void read_date(void)
{
    static const char days[][4] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    static const char months[][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                     "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    time_t now = time(NULL);
    const struct tm *date = localtime(&now);

    if (date != NULL) {
        snprintf(date_text, sizeof date_text, "%s %s %2d %04d %02d:%02d", days[date->tm_wday],
                 months[date->tm_mon], date->tm_mday, (date->tm_year + 1900) % 10000, date->tm_hour,
                 date->tm_min);
    }
}
