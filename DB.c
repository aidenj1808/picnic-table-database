/*----------------------------------------------------------------------------*\ 
| Written by: Aiden Lumley, Andrew Dool & Jordan Beaubien
| For: CMPT 201, X01L, Assignment 3
| Lab instructor: Philip Mees
| Lecture instructor: Philip Mees
| Program/Module purpose: Function implementation of the main 10 functions for
| the database.
\*----------------------------------------------------------------------------*/

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h> // tolower() & toupper()

#include "DB.h"       /* Import the public database header. */
#include "DB_impl.h"  /* Import the private database header */

DataBase *Db; /* definition of the main database variable */


void importDB(char *fileName) {
	// Create new database
    DB_create();
    
    // initialize the database values
    char new_table_line[300], *delim = ",";
    FILE *fp = fopen(fileName, "r");

	isNullExit(fp);
	fgets(new_table_line, 300, fp);		// skip the header line
	setHeader(Db->header, new_table_line);

    while (fgets(new_table_line, 300, fp)) { 
        inputTable(new_table_line, delim);
    }

    fclose(fp);

}


void exportDB(char *fileName) {
    int i;

    FILE *fp = fopen(fileName, "w");
    if (!fp) {
        printf("Failed to open %s for writing", fileName);
        exit(EXIT_FAILURE);
    }

	char header[300];
	copyHeader(header, Db->header);
    fprintf(fp, "%s", header); // header for csv file

    for (i = 0; i < Db->load; i++) {
        fprintf(fp, "%d,", Db->picnicTableTable[i]->site_id); // Id
        fprintf(fp, "%s,", Db->tableTypeTable->type[Db->picnicTableTable[i]->type_id]); // Table Type
        fprintf(fp, "%s,", Db->surfaceMaterialTable->type[Db->picnicTableTable[i]->surface_id]); // Surface material
        fprintf(fp, "%s,", Db->structuralMaterialTable->type[Db->picnicTableTable[i]->structure_id]); // Structural material
        fprintf(fp, "%s,", Db->picnicTableTable[i]->streetAve); // Street / Avenue
        fprintf(fp, "%s,", Db->picnicTableTable[i]->neighbourhood_id); // Neighbourhood Id
        for (int j = 0; j < Db->neighbourhoodTable->load; j++) { // Neighbourhood Name
            if (!strcmp(Db->neighbourhoodTable->neighbourhoods[j]->id, Db->picnicTableTable[i]->neighbourhood_id)) {
                fprintf(fp, "%s,", Db->neighbourhoodTable->neighbourhoods[j]->name);
            }
        }
        fprintf(fp, "%s,", Db->picnicTableTable[i]->ward); // Ward
        fprintf(fp, "%s,", Db->picnicTableTable[i]->latitude); // Latitude
        fprintf(fp, "%s,", Db->picnicTableTable[i]->longitude); // Longitude
        fprintf(fp, "\"(%s, ", Db->picnicTableTable[i]->latitude); // Location A (Latitude)
        fprintf(fp, "%s)\"", Db->picnicTableTable[i]->longitude); // Location B (Longitude)
        fprintf(fp, "%s","\n");
    }

    printf("Database exported to %s\n", fileName);
    fclose(fp);
}



/* see helper functions in DB_impl.c */
void freeDB(void) {
	freeHeader(Db->header);
	freeTable(Db->tableTypeTable);
	freeTable(Db->surfaceMaterialTable);
	freeTable(Db->structuralMaterialTable);
	freeNeighbourhoodTable(Db->neighbourhoodTable);
	for (int i = 0; i < Db->load; i++) {
		freePicnicTable(Db->picnicTableTable[i]);
	}
	free(Db->picnicTableTable);
	free(Db);
 }


void reportByWard(void) {
    int i, j;
    char **wards = malloc(sizeof(char *));
	wards[0] = NULL; // initialize to avoid invalid read
    int cnt_wards = 0;

    // Make list of all wards present in database
    for (i = 0; i < Db->load; i++) {
        for (j = 0; j < cnt_wards; j++) { // verify if ward already in list
            if (wards[j] && !strcmp(wards[j], Db->picnicTableTable[i]->ward)) {	
                j = cnt_wards + 1; // end loop if ward is present in list
            } 
        }
        if (j == cnt_wards) { // ward was not found in list
            wards = realloc(wards, sizeof(char *) * (cnt_wards + 1)); // make room for new ward
            wards[cnt_wards] = malloc(sizeof(char) * (strlen(Db->picnicTableTable[i]->ward) + 1)); // extra space for null terminator
            strcpy(wards[cnt_wards], Db->picnicTableTable[i]->ward);
            cnt_wards++;
        }
    }

    // Sort wards array
    qsort(wards, cnt_wards, sizeof(char *), compare_Ward);

    printf("--------------------------\n");
    printf("| Picnic Tables by Ward: |\n");
    printf("--------------------------\n\n");

    // For each ward in order, if a picnic table is in that ward, print it
    for (i = 0; i < cnt_wards; i++) {
        printf("   %s:\n", wards[i]);
        for (j = 0; j < Db->load; j++) {
            if (!strcmp(wards[i], Db->picnicTableTable[j]->ward)) {
                printf("%d,",Db->picnicTableTable[j]->site_id); // Id
                printf("%s,", Db->tableTypeTable->type[Db->picnicTableTable[j]->type_id]); // Table Type
                printf("%s,", Db->surfaceMaterialTable->type[Db->picnicTableTable[j]->surface_id]); // Surface material
                printf("%s,", Db->structuralMaterialTable->type[Db->picnicTableTable[j]->structure_id]); // Structural material
                printf("%s,", Db->picnicTableTable[j]->streetAve); // Street / Avenue
                printf("%s,", Db->picnicTableTable[j]->neighbourhood_id); // Neighbourhood Id
                for (int k = 0; k < Db->neighbourhoodTable->load; k++) { // Reference Neighbourhood table
                    if (!strcmp(Db->neighbourhoodTable->neighbourhoods[k]->id, Db->picnicTableTable[j]->neighbourhood_id)) {
                        printf("%s,", Db->neighbourhoodTable->neighbourhoods[k]->name); // Neighbourhood Name
                    }
                }
                printf("%s,", Db->picnicTableTable[j]->ward); // Ward
                printf("%s,", Db->picnicTableTable[j]->latitude); // Latitude
                printf("%s,", Db->picnicTableTable[j]->longitude); // Longitude
                printf("\"(%s, ", Db->picnicTableTable[j]->latitude); // Location A (Latitude)   
                printf("%s)\"", Db->picnicTableTable[j]->longitude); // Location B (Longitude)             
                printf("\n");
            }
        }
        printf("\n");
    }

    // Free allocated memory for wards
    for (i = 0; i < cnt_wards; i++) {
        free(wards[i]);
    } free(wards);

}


void reportByNeighbourhood(void) {
    int i, j;

    // Make new list of all current neighbourhoods in database
    Neighbourhood **neighbourhoods = malloc(sizeof(Neighbourhood *) * Db->neighbourhoodTable->load);
    for (i = 0; i < Db->neighbourhoodTable->load; i++) {
        neighbourhoods[i] = malloc(sizeof(Neighbourhood));
        neighbourhoods[i]->id = malloc(sizeof(char) * (strlen(Db->neighbourhoodTable->neighbourhoods[i]->id) + 1));
        neighbourhoods[i]->name = malloc(sizeof(char) * (strlen(Db->neighbourhoodTable->neighbourhoods[i]->name) + 1));
        strcpy(neighbourhoods[i]->id, Db->neighbourhoodTable->neighbourhoods[i]->id);
        strcpy(neighbourhoods[i]->name, Db->neighbourhoodTable->neighbourhoods[i]->name);
    }
    // Sort neighbourhoods array by name member
    qsort(neighbourhoods, Db->neighbourhoodTable->load, sizeof(Neighbourhood *), compare_neighbourhoodName);

    printf("----------------------------------------\n");
    printf("| Picnic Tables by Neighbourhood Name: |\n");
    printf("----------------------------------------\n\n");

    // For each neighbourhood in order, if a picnic table is in that neighbourhood, print it
    for (i = 0; i < Db->neighbourhoodTable->load; i++) {
        printf("   %s:\n", neighbourhoods[i]->name);
        for (j = 0; j < Db->load; j++) {
            if (!strcmp(neighbourhoods[i]->id, Db->picnicTableTable[j]->neighbourhood_id)) {
                printf("%d,",Db->picnicTableTable[j]->site_id); // Id
                printf("%s,", Db->tableTypeTable->type[Db->picnicTableTable[j]->type_id]); // Table Type
                printf("%s,", Db->surfaceMaterialTable->type[Db->picnicTableTable[j]->surface_id]); // Surface material
                printf("%s,", Db->structuralMaterialTable->type[Db->picnicTableTable[j]->structure_id]); // Structural material
                printf("%s,", Db->picnicTableTable[j]->streetAve); // Street / Avenue
                printf("%s,", neighbourhoods[i]->id); // Neighbourhood Id
                printf("%s,", neighbourhoods[i]->name); // Neighbourhood Name
                printf("%s,", Db->picnicTableTable[j]->ward); // Ward
                printf("%s,", Db->picnicTableTable[j]->latitude); // Latitude
                printf("%s,", Db->picnicTableTable[j]->longitude); // Longitude
                printf("\"(%s, ", Db->picnicTableTable[j]->latitude); // Location A (Latitude)   
                printf("%s)\"", Db->picnicTableTable[j]->longitude); // Location B (Longitude)             
                printf("\n");
            }
        }
        printf("\n");
    }

    // Free allocated memory for temporary neighbourhoods
    for (i = 0; i < Db->neighbourhoodTable->load; i++) {
        free(neighbourhoods[i]->id);
        free(neighbourhoods[i]->name);
        free(neighbourhoods[i]);
    } free(neighbourhoods);
}


int countEntries(char *memberName, char *value) {
	int count = 0;
	
	// If the user enters member code 1 (Table Type).
	if (strcmp(memberName, "table_type") == 0) {
		count = countTableEntries(value, Db->tableTypeTable, 0);
	}
	
	// If the user enters member code 2 (Surface Material).
	if (strcmp(memberName, "surface_material") == 0) {
		count = countTableEntries(value, Db->surfaceMaterialTable, 1);
	}
	
	// If the user enters member code 3 (Structural Material).
	if (strcmp(memberName, "structure_material") == 0) {
		count = countTableEntries(value, Db->structuralMaterialTable, 2);
	}
	
	// If the user enters member code 4 (Neighbourhood ID).
	if (strcmp(memberName, "neighbourhood_id") == 0) {
		count = countNeighbourhoodIDEntries(value);
	}
	
	// If the user enters member code 5 (Neighbourhood Name).
	if (strcmp(memberName, "neighbourhood_name") == 0) {
		count = countNeighbourhoodNameEntries(value);
	}
	
	// If the user enters member code 6 (Ward).
	if (strcmp(memberName, "ward") == 0) {
		count = countWardEntries(value);
	}
	return count;
}


void editTableEntry(int tableID, char *memberName, char *newValue) {
    int i, j, capitalize = 1;
    
    // Find requested picnic table
    for (i = 0; i < Db->load; i++) {
        if (Db->picnicTableTable[i]->table_id == tableID) { 
            break;
        }
    }

    // Set newValue to Title format
    char *frmtd_newValue = malloc(sizeof(char) * (strlen(newValue) + 1));
    for (j = 0; j < strlen(newValue); j++) {
        if (capitalize) {
            frmtd_newValue[j] = toupper(newValue[j]);
            capitalize = 0;
        } else {
            frmtd_newValue[j] = tolower(newValue[j]);
            if (newValue[j] == ' ') {
                capitalize = 1;
            }
        }
    } frmtd_newValue[j] = '\0';

    // Modify requested table's entry and insert new value into chosen table
    if (!strcmp(memberName, "table_type")) {
        Db->picnicTableTable[i]->type_id = foreignTableIndex(frmtd_newValue, Db->tableTypeTable);
    } else if (!strcmp(memberName, "surface_material")) {
        Db->picnicTableTable[i]->surface_id = foreignTableIndex(frmtd_newValue, Db->surfaceMaterialTable);
    } else { // last option is structural material
        Db->picnicTableTable[i]->structure_id = foreignTableIndex(frmtd_newValue, Db->structuralMaterialTable);
    }

    free(frmtd_newValue);
}


void sortByMember(char *memberName) {
	// If the user enters member code 1 (Table Type).
	if (strcmp(memberName, "table_type") == 0) {
		qsort(Db->picnicTableTable, Db->load, sizeof(PicnicTable *),
			  compareTableType);
		exportDB("export_sorted/tableTypeOUT.csv");
	}
	
	// If the user enters member code 2 (Surface Material).
	if (strcmp(memberName, "surface_material") == 0) {
		qsort(Db->picnicTableTable, Db->load, sizeof(PicnicTable *),
			  compareSurfaceMaterial);
		exportDB("export_sorted/surfaceMaterialOUT.csv");
	}
	
	// If the user enters member code 3 (Structural Material).
	if (strcmp(memberName, "structure_material") == 0) {
		qsort(Db->picnicTableTable, Db->load, sizeof(PicnicTable *), 
			  compareStructuralMaterial);
		exportDB("export_sorted/structuralMaterialOUT.csv");
	}
	
	// If the user enters member code 4 (Neighbourhood ID).
	if (strcmp(memberName, "neighbourhood_id") == 0) {
		qsort(Db->picnicTableTable, Db->load, sizeof(PicnicTable *),
			  compareNeighbourhoodID);
		exportDB("export_sorted/neighbourhoodIDOUT.csv");
	}
	
	// If the user enters member code 5 (Neighbourhood Name).
	if (strcmp(memberName, "neighbourhood_name") == 0) {
		qsort(Db->neighbourhoodTable->neighbourhoods, Db->neighbourhoodTable->load,
			  sizeof(Neighbourhood *), compareNeighbourhoodName);

		PicnicTable **picnicTableTableCopy = malloc(sizeof(PicnicTable *) * Db->load);
		for (int i = 0; i < Db->load; i++) {
			picnicTableTableCopy[i] = Db->picnicTableTable[i];
			Db->picnicTableTable[i] = NULL;
		}
		
		int order_index = 0;
		for (int i = 0; i < Db->neighbourhoodTable->load; i++) {
			for (int j = 0; j < Db->load; j++) {
				if (!strcmp(Db->neighbourhoodTable->neighbourhoods[i]->id,
					        picnicTableTableCopy[j]->neighbourhood_id)) {
					Db->picnicTableTable[order_index++] = picnicTableTableCopy[j];
				}
			}
		}
		
		free(picnicTableTableCopy);
		exportDB("export_sorted/neighbourhoodNameOUT.csv");
	}
	
	// If the user enters member code 6 (Ward).
	if (strcmp(memberName, "ward") == 0) {
		qsort(Db->picnicTableTable, Db->load, sizeof(PicnicTable *),
			  compareWard);
		exportDB("export_sorted/WardOUT.csv");
	}
}


void compressDB(char *filename) {
	writeBinaryDB(filename);
    printf("Database compressed to %s\n", filename);
}


void unCompressDB(char *filename) {
	readBinaryDB(filename);
}


