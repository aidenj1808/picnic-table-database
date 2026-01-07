/*----------------------------------------------------------------------------*\ 
| Written by: Aiden Lumley, Andrew Dool & Jordan Beaubien
| For: CMPT 201, X01L, Assignment 3
| Lab instructor: Philip Mees
| Lecture instructor: Philip Mees
| Program/Module purpose: Function prototypes with documentation of the main
| 10 functions as well as struct declarations for the overall database.
\*----------------------------------------------------------------------------*/

#ifndef DB_H
#define DB_H

/*
 * DECLARE HERE THE TYPEDEFS OF THE STRUCTS called Table, NeighbourhoodTable, AND
 * PicnicTable, WHICH ARE MEMBERS IN THE TYPEDEF STRUCT DataBase BELOW.
 * YOU MAY DECLARE ADDITIONAL STRUCTS AS NEEDED.
 *
 * If you are using arrays for your DataBase tables, they must use dynamic memory,
 * and the initial size of each table must be set to INIT_SIZE.
 * INIT_SIZE is not needed if you are using linked lists.
 */

typedef struct {
	char **type;
	int load;
	int capacity;
} Table;


typedef struct {
	char *id;
	char *name;
} Neighbourhood;


typedef struct {
	Neighbourhood **neighbourhoods;
	int load;
	int capacity;
} NeighbourhoodTable;


typedef struct {
	int table_id;			
	int site_id;
	int type_id;			// references TableTypeTable
	int surface_id;			// references SurfacerMaterialTable
	int structure_id;		// references StructuralMaterialTable
	char *streetAve;
	char *neighbourhood_id;	// references NeighbourhoodTable
	char *ward;
	char *latitude;
	char *longitude;
} PicnicTable;


// structs to privately store a csv header
struct hdr;
typedef struct hdr *Header;

#define INIT_SIZE 5

/*
 * typedef of the main database struct.
 * You may change the internal details of this struct, but keep it typedef'ed to DataBase
 */
typedef struct {
    // You can add anything you see fit here
	Header header;
    Table *tableTypeTable;
    Table *surfaceMaterialTable;
    Table *structuralMaterialTable;
    NeighbourhoodTable *neighbourhoodTable;
    PicnicTable **picnicTableTable;
	int load;
} DataBase; // main database

/*
 * Declare a global DataBase variable. This is the only allowed global variable.
 * DB.c must contain the definition of this variable.
 */
extern DataBase *Db;

/*
 * Takes the name of a .csv file as parameter and creates and populates the DataBase
 * with the corresponding dataset information. All five DataBase tables must be populated
 * after a call to this function. All strings stored in the DataBase must use dynamic memory.
 * Each line of the .csv file can only be read once, in other words, the four lookup tables
 * must be created at the same time as the main picnicTableTable.
 */
void importDB(char *fileName);

/*
 * Takes the name of a .csv file as parameter and creates a .csv file containing the
 * information of the DataBase.
 * The exported .csv file must be EXACTLY the same as the original .csv file
 * from which the DataBase was created (diff command should find no differences).
 */
void exportDB(char *fileName);

/*
 * Takes the name of a member of the picnicTableTable variable and a value for that member
 * as parameters and returns the number of entries in the picnicTableTable variable which have
 * that value for the memberName.
 *
 * This function must be implemented for the following members:
 *  1- Table Type
 *  2- Surface Material
 *  3- Structural Material
 *  4- Neighbourhood ID
 *  5- Neighbourhood Name
 *  6- Ward
 */

int countEntries(char *memberName, char *value);

/*
 * Takes the name of a member of the picnicTableTable variable as an argument
 * and uses qsort to sort the table in ascending order of the values of that sorting member.
 * After sorting, this function writes the DataBase to a .csv file, named after the sorting member.
 * This function must be implemented for the following members:
 *  1- Table Type
 *  2- Surface Material
 *  3- Structural Material
 *  4- Neighbourhood ID
 *  5- Neighbourhood Name
 *  6- Ward
 */
void sortByMember(char *memberName);

/*
 * Takes a tableID, the name of a member of the picnicTableTable variable and a value for that
 * member as parameters, and finds the picnicTableTable entry which has that tableID and
 * changes its memberName value to newValue. The edited table entry is printed to the screen.
 * This function must be implemented for the following members:
 *  1- Table Type
 *  2- Surface Material
 *  3- Structural Material
 * If the new value is not found in the existing member table, this value must be added to it.
 */
void editTableEntry(int tableID, char *memberName, char *newValue);

/*
 * Prints to standard out a listing of picnic tables grouped by ward in ascending order.
 * Each printed entry must follow the same format as an entry of the .csv data file.
 * Each grouping must start with a header containing the ward name.
 * This function should not sort the picnicTableTable variable.
 */
void reportByWard(void);

/*
 * Prints to standard out a listing of picnic tables grouped by neigbourhood name in
 * ascending alphabetical order.
 * Each printed entry must follow the same format as an entry of the .csv data file.
 * Each grouping must start with a header containing the neighbourhood name.
 * This function should not sort the picnicTableTable variable.
 */
void reportByNeighbourhood(void);

/*
 * Takes the name of a file as a parameter, and creates a binary file named filename containing
 * a compressed version of the DataBase. The binary file must contain all five DataBase tables.
 * More details are given in the assignment specifications.
 * Clearly describe in the design document how the DataBase compression is implemented.
 */
void compressDB(char *filename);

/*
 * Takes the name of an existing file as a parameter. The file must contain a compressed DataBase,
 * obtained by calling compressDB(filename). The function recreates the DataBase which was
 * compressed in the filename. Unlike importDB(), this function does not create the four lookup
 * tables from scratch. When this function is completed, the program should be in the same state
 * as after calling importDB().
 */
void unCompressDB(char *filename);

/*
 * Frees all dynamic memory associated with the DataBase.
 */
void freeDB(void);

#endif // DB_H
