/*----------------------------------------------------------------------------*\ 
| Written by: Aiden Lumley, Andrew Dool & Jordan Beaubien
| For: CMPT 201, X01L, Assignment 3
| Lab instructor: Philip Mees
| Lecture instructor: Philip Mees
| Program/Module purpose: All test cases to test the main 10 function
| implementation for the database.
\*----------------------------------------------------------------------------*/

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 
 #include "DB.h"       /* Import the public database header. */
 #include "DB_impl.h"  /* Import the private database header */
 

 /*----------*/
 int main(void) {
 /*----------*/
 	char *dataSet = "testing/PicnicTableSmall.csv";
// 	char *dataSet = "testing/PicnicTable.csv";
 	char diff[300];
 

    /* Test: void importDB(char *fileName) */
    printf("  **********************\n");
 	printf("  *  test: importDB()  *\n");
    printf("  **********************\n");
    importDB(dataSet);
    printf("\n");
    

    /* Display imported information */
    printf("  *******************\n");
 	printf("  *  test: printDB  *\n");
    printf("  *******************\n");
    printf("\n");
    printPicnicTables();
    printf("\n");
    printNeighbourhoods();
    printf("\n");
    printTableTables();
    printf("\n");
     

    /* Test: void exportDB(char *fileName) */
    printf("  **********************\n");
 	printf("  *  test: exportDB()  *\n");
    printf("  **********************\n");
    printf("\n");
    exportDB("testing/testOUT/dbTest_exportOUT.csv");    
    printf("\n");
 
 	strcpy(diff, "diff ");
 	strcat(diff, dataSet);
 	strcat(diff, " testing/testOUT/dbTest_exportOUT.csv");
 	printf("%s\n", diff);
 	system(diff);
    printf("\n");
 

    /* Test: void compressDB(char *filename) */
    printf("  ************************\n");
 	printf("  *  test: compressDB()  *\n");
    printf("  ************************\n");
    printf("\n");
	printf("Compressing database to testing/testOUT/dbTest_compressOUT.bin\n");
 	compressDB("testing/testOUT/dbTest_compressOUT.bin");
	printf("Database compressed to testing/testOUT/dbTest_compressOUT.bin\n");
    printf("\n");
     

    /* Test: int countEntries(char *memberName, char *value) */
  	printf("  **************************\n");
 	printf("  *  test: countEntries()  *\n");
 	printf("  **************************\n");
    printf("\n");
	
	char *type_found = "Square Picnic Table";
	char *type_missing = "Imaginary Picnic Table";
    int cnt_found = countEntries("table_type", "Square Picnic Table");
    int cnt_missing = countEntries("table_type", "Imaginary Picnic Table");
 	printf("Number of entries with <%s> table type: %d\n", type_found, cnt_found);
 	printf("Number of entries with <%s> table type: %d\n", type_missing, cnt_missing);
 	printf(" ---\n");
	
	char *surf_found = "Wood";
	char *surf_missing = "Seaweed";
 	cnt_found = countEntries("surface_material", surf_found);
 	cnt_missing = countEntries("surface_material", surf_missing);
 	printf("Number of entries with <%s> surface type: %d\n", surf_found, cnt_found);
 	printf("Number of entries with <%s> surface type: %d\n", surf_missing, cnt_missing);
 	printf(" ---\n");
	
	char *struc_found = "Metal";
	char *struc_missing = "Pixie Sticks";
    cnt_found = countEntries("structure_material", struc_found);
    cnt_missing = countEntries("structure_material", struc_missing);
 	printf("Number of entries with <%s> structural type: %d\n", struc_found, cnt_found);
 	printf("Number of entries with <%s> structural type: %d\n", struc_missing, cnt_missing);
 	printf(" ---\n");
	
	char *nbhd_id_found = "1200";
	char *nbhd_id_missing = "666";
	cnt_found = countEntries("neighbourhood_id", nbhd_id_found);
	cnt_missing = countEntries("neighbourhood_id", nbhd_id_missing);
 	printf("Number of entries with Neighbourhood ID <%s> : %d\n", nbhd_id_found, cnt_found);
 	printf("Number of entries with Neighbourhood ID <%s> : %d\n", nbhd_id_missing, cnt_missing);
 	printf(" ---\n");
	
	char *nbhd_name_found = "RIVER VALLEY VICTORIA";
	char *nbhd_name_missing = "RIVER VALLEY TERRIBLE";
 	cnt_found = countEntries("neighbourhood_name", nbhd_name_found);
 	cnt_missing = countEntries("neighbourhood_name", nbhd_name_missing);
 	printf("Number of entries with Neighbourhood Name <%s> : %d\n", nbhd_name_found, cnt_found);
 	printf("Number of entries with Neighbourhood Name <%s> : %d\n", nbhd_name_missing, cnt_missing);
 	printf(" ---\n");
 	
	char *ward_found = "WARD 06";
	char *ward_missing = "WARD 00";
 	cnt_found = countEntries("ward", ward_found);
 	cnt_missing = countEntries("ward", ward_missing);
 	printf("Number of tables with <%s> : %d\n", ward_found, cnt_found);
 	printf("Number of tables with <%s> : %d\n", ward_missing, cnt_missing);
 	printf("\n");
 

	/* Test: void reportByWard(void) */
    printf("  **************************\n");
 	printf("  *  test: reportByWard()  *\n");
    printf("  **************************\n");
    printf("\n");
    reportByWard();
 	printf(" ---\n");
	
	printf("reportByWard() does not affect the ordering of the database\n");
 	printf("%s\n", diff);
 	system(diff);
    printf("\n");
 
     /* Test: void reportByNeighbourhood(void) */
    printf("  *********************************\n");
	printf("  * test: reportByNeighbourhood() *\n");
    printf("  *********************************\n");
    printf("\n");
    reportByNeighbourhood();
	printf(" ---\n");
	
	printf("reportByNeighbourhood() does not affect the ordering of the database\n");
 	printf("%s\n", diff);
 	system(diff);
    printf("\n");	


    /* Test: void sortByMember(char *memberName) */
  	printf("  **************************\n");
 	printf("  *  test: sortByMember()  *\n");
 	printf("  **************************\n");
    printf("\n");

	printf("  ** unload PicnicTableSmall.csv ** \n");
	freeDB();
	printf(" ** load PicnicTableGENERIC.csv ** \n\n");
	importDB("testing/PicnicTableGENERIC.csv");
	sortByMember("table_type");
	sortByMember("neighbourhood_id");
	sortByMember("surface_material");
	sortByMember("structure_material");
	sortByMember("neighbourhood_id");
	sortByMember("neighbourhood_name");
	sortByMember("ward");
	printf("\ndiff export_sorted testing/testCORRECT/testCORRECT_sortedExport\n");
	system("diff export_sorted testing/testCORRECT/testCORRECT_sortedExport");
    printf("\n");

    /* Test: void editTableEntry(int tableID, char *memberName, char *newValue) */
  	printf("  ****************************\n");
 	printf("  *  test: editTableEntry()  *\n");
 	printf("  ****************************\n");
	printf("\n Set table type of ID <0> to 'grass'\n");
	editTableEntry(0, "table_type", "grass");
	printf("\n Set surface type of ID <0> to 'tastes'\n");
	editTableEntry(0, "surface_material", "tastes");
	printf("\n Set structure type of ID <0> to 'really bad'\n");
	editTableEntry(0, "structure_material", "really bad");
    printf("\n");
	printTableTables();
    printf("\n");

    
	/* Test: void freeDB(void) */
    printf("  ********************\n");
	printf("  *  test: freeDB()  *\n");
    printf("  ********************\n");
    freeDB();
    printf("\n");

    
    /* Test: void unCompressDB(char *filename) */
    printf("  **************************\n");
 	printf("  *  test: unCompressDB()  *\n");
    printf("  **************************\n");
    printf("\n");
 	printf("importing database from binary file\n");
 	unCompressDB("testing/testOUT/dbTest_compressOUT.bin");
    exportDB("testing/testOUT/dbTest_exportbinOUT.csv");    
    printf("\n");

	printf("Compare exported-uncompressed binary file to original .csv\n");
 	strcpy(diff, "diff ");
 	strcat(diff, dataSet);
 	strcat(diff, " testing/testOUT/dbTest_exportbinOUT.csv");
 	printf("%s\n", diff);
 	system(diff);
    printf("\n");
	printPicnicTables();
    printf("\n");
	printTableTables();
    printf("\n");

	printf("  -------------------------\n");
	printf("  ** END OF TEST PROGRAM **\n");
	printf("  -------------------------\n");
	printf("  	                .			\n");
	printf("  								\n");
	printf("                     .			\n");
	printf("           /^\\     .				\n");
	printf("      /\\   \"V\"					\n");
	printf("     /__\\   I      O  o			\n");
	printf("    //..\\\\  I     .				\n");
	printf("    \\].`[/  I						\n");
	printf("    /l\\/j\\  (]    .  O			\n");
	printf("   /. ~~ ,\\/I          .			\n");
	printf("   \\\\L__j^\\/I       o				\n");
	printf("    \\/--v}  I     o   .			\n");
	printf("    |    |  I   _________			\n");
	printf("    |    |  I c(`       ')o		\n");
	printf("    |    l  I   \\.     ,/			\n");
	printf("  _/j  L l\\_!  _//^---^\\\\_  		\n\n");

	freeDB();
	system("make clean");

    return 0;
}
