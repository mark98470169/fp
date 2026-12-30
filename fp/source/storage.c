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

    cJSON* inputs = cJSON_GetObjectItemCaseSensitive(root, "inputs");
    cJSON* a = cJSON_GetObjectItemCaseSensitive(root, "A");
    cJSON* b = cJSON_GetObjectItemCaseSensitive(root, "B");
    cJSON* cin = cJSON_GetObjectItemCaseSensitive(root, "Cin");
    cJSON* sum = cJSON_GetObjectItemCaseSensitive(root, "SUM");
    cJSON* carry = cJSON_GetObjectItemCaseSensitive(root, "CARRY");

    if (!cJSON_IsNumber(inputs) || !cJSON_IsNumber(a) ||
        !cJSON_IsNumber(b) || !cJSON_IsNumber(sum) ||
        !cJSON_IsNumber(carry) ||
        (inputs->valueint != 2 && inputs->valueint != 3) ||
        (inputs->valueint == 3 && !cJSON_IsNumber(cin)))
    {
        printf("Invalid result data!\n");
        cJSON_Delete(root);
        return;
    }

    printf("\n===== Last Saved Result =====\n");
    printf("Type  : %s\n", inputs->valueint == 2 ?
        "Half adder" : "Full adder");
    printf("A     : %d\n", a->valueint);
    printf("B     : %d\n", b->valueint);
    if (inputs->valueint == 3)
        printf("Cin   : %d\n", cin->valueint);
    printf("SUM   : %d\n", sum->valueint);
    printf("CARRY : %d\n", carry->valueint);

    FILE* csv = fopen("result.csv", "w");
    if (csv != NULL)
    {
        int success = fprintf(csv, "Inputs,A,B,Cin,SUM,CARRY\n") >= 0;
        if (inputs->valueint == 3)
            success = (fprintf(csv, "3,%d,%d,%d,%d,%d\n",
                a->valueint, b->valueint, cin->valueint,
                sum->valueint, carry->valueint) >= 0) && success;
        else
            success = (fprintf(csv, "2,%d,%d,,%d,%d\n",
                a->valueint, b->valueint,
                sum->valueint, carry->valueint) >= 0) && success;
        if (fclose(csv) == EOF)
            success = 0;
        printf(success ? "Exported result.csv\n" : "CSV export failed!\n");
    }
    else
        printf("Cannot create CSV file!\n");

    cJSON_Delete(root);
}