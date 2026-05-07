/*
   HoT Skill Assessment - Compiler Design
   Problem 1: Token Density Indicator

   Name  : Aditya Menon
   Reg No: RA2311026050050
*/

#include <stdio.h>
#include <string.h>

#define MAX_FILES 10
#define THRESHOLD 10.0   // tokens per line limit

// structure to store info about each source file
struct LexRecord {
    char file_name[40];
    int total_tokens;
    int total_lines;
    float token_density;
    int is_token_heavy;
};

int main()
{
    // sample lexical analysis data for 8 source files
    struct LexRecord files[MAX_FILES] = {
        {"lexer.c",         850, 120, 0, 0},
        {"parser.c",        640,  80, 0, 0},
        {"symbol_table.c",  410, 110, 0, 0},
        {"codegen.c",       980,  75, 0, 0},
        {"optimizer.c",     560, 140, 0, 0},
        {"main.c",          220,  45, 0, 0},
        {"semantic.c",      720,  60, 0, 0},
        {"error_handler.c", 180,  90, 0, 0}
    };

    int n = 8;
    int i;
    int heavy_count = 0;
    int normal_count = 0;
    float sum_density = 0;

    // calculate token density and set the flag for each file
    for (i = 0; i < n; i++)
    {
        // density = total tokens / total lines
        if (files[i].total_lines > 0)
            files[i].token_density = (float)files[i].total_tokens / files[i].total_lines;
        else
            files[i].token_density = 0;

        // check if file is token heavy
        if (files[i].token_density > THRESHOLD)
        {
            files[i].is_token_heavy = 1;
            heavy_count++;
        }
        else
        {
            files[i].is_token_heavy = 0;
            normal_count++;
        }

        sum_density = sum_density + files[i].token_density;
    }

    // printing the report
    printf("\n");
    printf("=====================================================================\n");
    printf("       LEXICAL ANALYSIS - TOKEN DENSITY INDICATOR REPORT\n");
    printf("=====================================================================\n");
    printf(" Threshold for Is_Token_Heavy  :  %.2f tokens/line\n", THRESHOLD);
    printf(" Total Source Files Analyzed   :  %d\n", n);
    printf("---------------------------------------------------------------------\n");
    printf(" %-18s %-8s %-8s %-12s %-12s\n",
           "File Name", "Tokens", "Lines", "Density", "Token_Heavy");
    printf("---------------------------------------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        printf(" %-18s %-8d %-8d %-12.2f %-12s\n",
               files[i].file_name,
               files[i].total_tokens,
               files[i].total_lines,
               files[i].token_density,
               files[i].is_token_heavy ? "YES" : "NO");
    }

    printf("---------------------------------------------------------------------\n");
    printf(" Average Token Density  :  %.2f tokens/line\n", sum_density / n);
    printf(" Token-Heavy Files      :  %d\n", heavy_count);
    printf(" Normal Files           :  %d\n", normal_count);
    printf("=====================================================================\n");

    // final inference
    printf("\n INFERENCE :\n");
    if (heavy_count > 0)
    {
        printf("  -> %d file(s) flagged as TOKEN-HEAVY.  These files have\n", heavy_count);
        printf("     dense code and may need refactoring for readability.\n");
    }
    else
    {
        printf("  -> No file exceeded the density threshold. Code base is\n");
        printf("     within acceptable lexical complexity limits.\n");
    }
    printf("\n");

    return 0;
}
