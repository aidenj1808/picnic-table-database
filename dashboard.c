/*----------------------------------------------------------------------------*\ 
| Written by: Jordan Beaubien
| For: CMPT 201, X01L, Assignment 3
| Lab instructor: Philip Mees
| Lecture instructor: Philip Mees
| Program/Module purpose: Serves as the user interface for all interaction with
| a picnic table database.
\*----------------------------------------------------------------------------*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <getopt.h>
#include <ctype.h>   // tolower() & toupper()

#include "DB.h"             /* Only import the public database header. */
#include "dashboard.h"      /* dashboard.c is not allowed access to the DB_impl.h private header */


/*----------------------------*/
int main(int argc, char *argv[]) {
/*----------------------------*/
    int opt, option = -1, c;
    
    // Fill database from a csv or binary file based on command line argument
    while ((opt = getopt(argc, argv, ":c:b:")) != -1) {
        switch (opt) {
            case 'b':
                unCompressDB(optarg);
                break;
            case 'c':
                importDB(optarg);
                break;
            case '?':
                printf("Invalid option\n");
                return 1;
        }
    }

    while (1) {
        printDashboard();
        
        while ((option != 1) && (option != 2) && (option != 3) && (option != 4) && 
               (option != 5) && (option != 6) && (option != 7)) {
            printf("Option: ");
            scanf("%d", &option); 
            while ((c = getchar()) != '\n') {} // flush buffer for invalid input
        }

            switch (option) {
                case 1: choose_export();    break;
                case 2: choose_count();     break;
                case 3: choose_sortBy();    break;
                case 4: choose_editEntry(); break;
                case 5: choose_reportBy();  break;
                case 6: choose_compress();  break;
                case 7: 
                    printf("Exit\n");
                    freeDB();
                    exit(EXIT_SUCCESS);
                case '?':
                    printf("Invalid Entry\n");
                    break;
            }
            option = -1;
    }
        return 0;
}


void printDashboard(void) {
    printf("\n");
    printf("---------------------------\n");
    printf("|  PICNIC TABLE DATABASE  |\n");
    printf("---------------------------\n");
    printf("|  (1) Export Database    |\n");
    printf("|  (2) Count Entries      |\n");
    printf("|  (3) Sort By...         |\n");
    printf("|  (4) Edit Entry         |\n");
    printf("|  (5) Report By...       |\n");
    printf("|  (6) Compress database  |\n");
    printf("|  (7) Exit Session       |\n");
    printf("---------------------------\n");
    printf("\n");
}


/* Option 1 */
void choose_export(void) {
    char *outFile = malloc(sizeof(char) * 57);
    char *filename = malloc(sizeof(char) * 41);
    char *export_directory = "export_database/";
    char *illegal_char = "#%&{}\\<>*? $!'\":;+,`|=~";
    printf("\n");

    // Prompt user for filename to save database
    printf("Enter a filename: %s", export_directory);
    fgets(filename, 40, stdin);
    filename[strcspn(filename, "\n")] = '\0'; // circumvent fgets new-line char
    
    // Input validate filename for dangerous characters
    for (int i = 0; i < strlen(filename); i++) {
        for (int j = 0; j < strlen(illegal_char); j++) {
            if (filename[i] == illegal_char[j]) {
                printf("<%c> is not an acceptable character\n", filename[i]);
                printf("Please choose a different filename than <%s>\n", filename);
                return;
            }
        }
    }

    // Format filename with correct destination and export
    strcpy(outFile, export_directory);
    strcat(outFile, filename);
    exportDB(outFile);
    free(filename);
    free(outFile);
}


/* Option 2 */
void choose_count(void) {
    int mem_code = -1, occurrences, i, c;
    char *mem_value = malloc(sizeof(char) * 31), *frmtd_value;
    char *tables[7] = {"null", "table_type", "surface_material", "structure_material",
                               "neighbourhood_id", "neighbourhood_name", "ward"};

    // Display menu for option 2
    printf("\n");
    printf("Enter     (1) TableType, (4) Nbhd_id,  \n");
    printf("  member  (2) Surface,   (5) Nbhd_Name,\n");
    printf("    code: (3) Structure, (6) Ward      \n");
    printf("\n");

    // Choose member to count
    while ((mem_code != 1) && (mem_code != 2) && (mem_code != 3)
          && (mem_code != 4) && (mem_code != 5) && (mem_code != 6)) {   
        printf("  --> Choice: ");
        scanf(" %d", &mem_code);
        while ((c = getchar()) != '\n') {} // flush buffer for invalid input
    } printf("\n");
    
    // Choose value to count occurrences of
    printf("      Enter value: ");
    fgets(mem_value, 30, stdin);
    mem_value[strcspn(mem_value, "\n")] = '\0';

    // Ensure countBy value is properly formatted
    if (mem_code >= 1 && mem_code <= 3) { // First three members totitle format
        frmtd_value = totitle(mem_value);
    } else { // Remaining members in all capitals
        frmtd_value = malloc(sizeof(char) * (strlen(mem_value) + 1));
        for (i = 0; i < strlen(mem_value); i++) {
            frmtd_value[i] = toupper(mem_value[i]);
        } frmtd_value[i] = '\0';
    }

    // Calculate occurrence of desired value and display outcome of query
    occurrences = countEntries(tables[mem_code], frmtd_value);
    printf("\n%s : <%s> appeared in the table %d time(s)\n", tables[mem_code], frmtd_value, occurrences);
    
    // Free temporary values
    free(frmtd_value);
    free(mem_value);
}   


/* Option 3 */
void choose_sortBy(void) {
    int mem_code = -1, c;
    char *tables[7] = {"null", "table_type", "surface_material", "structure_material",
                     "neighbourhood_id", "neighbourhood_name", "ward"};

    // Display menu for option 3
    printf("\n");
    printf("Choose           (1) TableType, (4) Nbhd_id,  \n");
    printf("  attribute      (2) Surface,   (5) Nbhd_Name,\n");
    printf("     to sort by: (3) Structure, (6) Ward      \n");
    printf("\n");

    // Choose member to count
    while ((mem_code != 1) && (mem_code != 2) && (mem_code != 3)
          && (mem_code != 4) && (mem_code != 5) && (mem_code != 6)) {   
        printf("         --> Choice: ");
        scanf(" %d", &mem_code);
        while ((c = getchar()) != '\n') {} // flush buffer for invalid input
    } printf("\n");
    
    // Sort table by chosen member, and export to export_sorted directory
    sortByMember(tables[mem_code]);
}


/* Option 4 */
void choose_editEntry(void) {
    int entry = -1, mem_code = -1, c;
    char *tables[4] = {"null", "table_type", "surface_material", "structure_material"};
    char *mem_newValue = malloc(sizeof(char) * 31), *frmtd_value;
    printf("\n");

    // Display modifiable range
    printf("Enter number of table entry to modify, \n");
    printf("available id num ranges from [0, %d]\n", (Db->load - 1));
    
    // Choose entry to modify
    while ((entry < 0) || (entry > (Db->load - 1))) {
        printf("  table id: ");
        scanf(" %d", &entry);
        while ((c = getchar()) != '\n') {} // flush buffer for invalid input
    } printf("\n");

    // Display member options
    printf("Enter     (1) TableType, \n");
    printf("  member  (2) Surface,   \n");
    printf("    code: (3) Structure \n");
    printf("\n");

    // Choose member to modify
    while ((mem_code != 1) && (mem_code != 2) && (mem_code != 3)) {   
        printf("  --> Choice: ");
        scanf(" %d", &mem_code);
        while ((c = getchar()) != '\n') {} // flush buffer for invalid input
    } printf("\n");
    
    // Choose new value for member
    printf("Enter new value: ");
    fgets(mem_newValue, 30, stdin);
    mem_newValue[strcspn(mem_newValue, "\n")] = '\0';
    frmtd_value = totitle(mem_newValue);
    printf("\n");

    // Modify member and display its new state
    editTableEntry(entry, tables[mem_code], frmtd_value);
    printf("The edited table entry is:\n");
    print_tableID(entry);

    // Free temporary values
    free(frmtd_value);
    free(mem_newValue);
}


/* Option 5 */
void choose_reportBy(void) {
    int mem_code = -1, c;
    printf("\n");

    // Display report options
    printf("Select which detail to report by.\n");
    printf("      (1) Neighbourhood, \n");
    printf("      (2) Ward\n");
    printf("\n");
    
    // Choose member to display by
    while ((mem_code != 1) && (mem_code != 2)) {   
        printf(" -> Choice: ");
        scanf(" %d", &mem_code);
        while ((c = getchar()) != '\n') {} // flush buffer for invalid input
    } printf("\n");

    // Display relevant information
    switch (mem_code) {
        case 1: reportByNeighbourhood(); break;
        case 2: reportByWard(); break;
    }
}


/* Option 6 */
void choose_compress(void) {
    char *outFile = malloc(sizeof(char) * 57);
    char *filename = malloc(sizeof(char) * 41);
    char *compress_directory = "compress_database/";
    char *illegal_char = "#%&{}\\<>*? $!'\":;+,`|=~";
    printf("\n");

    // Prompt user for filename to compress database
    printf("Enter a filename: %s", compress_directory);
    fgets(filename, 40, stdin);
    filename[strcspn(filename, "\n")] = '\0'; // circumvent new-line char
    
    // Input validate filename for dangerous characters
    for (int i = 0; i < strlen(filename); i++) {
        for (int j = 0; j < strlen(illegal_char); j++) {
            if (filename[i] == illegal_char[j]) {
                printf("<%c> is not an acceptable character\n", filename[i]);
                printf("Please choose a different filename than <%s>\n", filename);
                return;
            }
        }
    }
    
    // Format filename with correct destination and compress
    strcpy(outFile, compress_directory);
    strcat(outFile, filename);
    compressDB(outFile);
    free(filename);
    free(outFile);
}

/* For option 4, to display edited entries */
void print_tableID(int print_table_id) {
    int i, j;

    // From all picnic tables in the database
    for (i = 0; i < Db->load; i++) { // Print the matching entry
        if (Db->picnicTableTable[i]->table_id == print_table_id) {
            printf("%d,", Db->picnicTableTable[i]->site_id); // Id
            printf("%s,", Db->tableTypeTable->type[Db->picnicTableTable[i]->type_id]); // Table Type
            printf("%s,", Db->surfaceMaterialTable->type[Db->picnicTableTable[i]->surface_id]); // Surface material
            printf("%s,", Db->structuralMaterialTable->type[Db->picnicTableTable[i]->structure_id]); // Structural material
            printf("%s,", Db->picnicTableTable[i]->streetAve); // Street / Avenue
            printf("%s,", Db->picnicTableTable[i]->neighbourhood_id); // Neighbourhood Id
            for (j = 0; j < Db->neighbourhoodTable->load; j++) { // Neighbourhood Name
                if (!strcmp(Db->neighbourhoodTable->neighbourhoods[j]->id, Db->picnicTableTable[i]->neighbourhood_id)) {
                    printf("%s,", Db->neighbourhoodTable->neighbourhoods[j]->name);
                }
            }
            printf("%s,", Db->picnicTableTable[i]->ward); // Ward
            printf("%s,", Db->picnicTableTable[i]->latitude); // Latitude
            printf("%s,", Db->picnicTableTable[i]->longitude); // Longitude
            printf("\"(%s, ", Db->picnicTableTable[i]->latitude); // Location A (Latitude)
            printf("%s)\"", Db->picnicTableTable[i]->longitude); // Location B (Longitude)
            printf("%s","\n");
            break;
        } 
    }
}


char *totitle(char *value){
    int i, capitalize = 1;

    // Set value to Title format
    char *frmtd_value = malloc(sizeof(char) * (strlen(value) + 1));
    for (i = 0; i < strlen(value); i++) {
        if (capitalize) {
            frmtd_value[i] = toupper(value[i]);
            capitalize = 0;
        } else {
            frmtd_value[i] = tolower(value[i]);
            if (value[i] == ' ') {
               capitalize = 1; 
            }
        }
    } frmtd_value[i] = '\0';

    // Must be freed after return
    return frmtd_value;
}
