#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUF_SIZE 1024

int main(void)
{
    int input = 0;
    if (scanf("%d", &input) != 1)
    {
        return 0;
    }

    FILE *fp = fopen("sample.csv", "r");
    if (fp == NULL)
    {
        printf("NG\n");
        return 0;
    }

    char line[LINE_BUF_SIZE];
    int found = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char *comma1 = strchr(line, ',');
        if (comma1 == NULL)
        {
            continue;
        }
        *comma1 = '\0';

        char *comma2 = strchr(comma1 + 1, ',');
        if (comma2 == NULL)
        {
            continue;
        }
        *comma2 = '\0';

        char *end_no = NULL;
        errno = 0;
        long record_no = strtol(line, &end_no, 10);
        if (errno != 0 || end_no == line)
        {
            continue;
        }

        if (record_no == (long)input)
        {
            char *end_d1 = NULL;
            errno = 0;
            double d1 = strtod(comma1 + 1, &end_d1);
            if (errno == 0 && end_d1 != (comma1 + 1))
            {
                printf("%.2f\n", d1);
                found = 1;
                break;
            }
        }
    }

    fclose(fp);

    if (!found)
    {
        printf("NG\n");
    }

    return 0;
}