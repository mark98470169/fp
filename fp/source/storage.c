#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "cJSON.h"
#include "storage.h"

void saveResult(int inputs, int a, int b, int cin,
    int sum, int carry)
{
    cJSON* root = cJSON_CreateObject();
    if (root == NULL)
        return;

    cJSON_AddNumberToObject(root, "inputs", inputs);
    cJSON_AddNumberToObject(root, "A", a);
    cJSON_AddNumberToObject(root, "B", b);
    if (inputs == 3)
        cJSON_AddNumberToObject(root, "Cin", cin);
    cJSON_AddNumberToObject(root, "SUM", sum);
    cJSON_AddNumberToObject(root, "CARRY", carry);

    char* text = cJSON_Print(root);
    if (text != NULL)
    {
        FILE* fp = fopen("result.json", "w");
        if (fp != NULL)
        {
            int ok = fputs(text, fp) != EOF;
            if (fclose(fp) == EOF)
                ok = 0;
            printf(ok ? "Saved result.json\n" : "Write failed!\n");
        }
        else
            printf("Cannot open file!\n");
        cJSON_free(text);
    }
    cJSON_Delete(root);
}

void loadResult(void)
{
    char buffer[512];
    FILE* fp = fopen("result.json", "r");
    if (fp == NULL)
    {
        printf("No saved result!\n");
        return;
    }

    size_t bytes = fread(buffer, 1, sizeof(buffer) - 1, fp);
    int ok = !ferror(fp) && feof(fp);
    fclose(fp);
    if (!ok)
    {
        printf("Cannot read file!\n");
        return;
    }
    buffer[bytes] = '\0';

    cJSON* root = cJSON_Parse(buffer);
    if (root == NULL)
    {
        printf("Invalid JSON!\n");
        return;
    }

    char* text = cJSON_Print(root);
    if (text != NULL)
    {
        printf("Last saved result:\n%s\n", text);
        cJSON_free(text);
    }
    cJSON_Delete(root);
}