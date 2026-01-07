/*----------------------------------------------------------------------------*\ 
| Written by: Aiden Lumley, Andrew Dool & Jordan Beaubien
| For: CMPT 201, X01L, Assignment 3
| Lab instructor: Philip Mees
| Lecture instructor: Philip Mees
| Program/Module purpose: Helper function prototypes with documentation.
\*----------------------------------------------------------------------------*/

#ifndef DB_IMPL_H
#define DB_IMPL_H

#include <stdio.h>


/*************************************************************************
---------- Purpose : Creates a new neighbourhood struct
------- Parameters : id, name
                id : string value of the neighbourhood id
              name : name of the neighbourhood
----------- Return : pointer to the populated Neighbourhood struct 
*************************************************************************/
Neighbourhood *newNeighbourhood(char *id, char *name);


/*************************************************************************
---------- Purpose : Initializes an empty NeighbourhoodTable
------- Parameters : None 
----------- Return : pointer to the initialized NeighbourhoodTable struct
*************************************************************************/
NeighbourhoodTable *newNeighbourhoodTable();



/*************************************************************************
---------- Purpose : Initializes an empty Table
------- Parameters : None 
----------- Return : pointer to the initialized Table struct
*************************************************************************/
Table *newTable();


/*************************************************************************
---------- Purpose : Locates table value by foreign key
------- Parameters : type, table
              type : table.type -> lookup key
             table : table struct
----------- Return : Index of relevant type 
*************************************************************************/
int foreignTableIndex(char *type, Table *table);


/*************************************************************************
---------- Purpose : Locates neighbourhood information by foreign key
------- Parameters : neighbourhood_id
  neighbourhood_id : Neighbourhood.id -> lookup key
neighbourhood_name : Neighbourhood.name -> derived from key
 neighborhoodTable : Array of neighbourhood information {id : name}
----------- Return : Index of relevant neighbourhoodTable 
*************************************************************************/
int foreignNeighbourIndex(char *neighbourhood_id, char *neighbourhood_name, NeighbourhoodTable *neighborhoodTable);


/*************************************************************************
---------- Purpose : format a line of data from a csv file into the database
------- Parameters : new_table_line, delim
    new_table_line : A line of data from a picnic table csv file
	         delim : The delimiter string used by strtok
----------- Return : None
*************************************************************************/
void inputTable(char *new_table_line, const char *delim);


/*************************************************************************
----- Purpose : Check success of memory allocation
-- Parameters : ptr
          ptr : Any pointer variable
------ Return : None; Exits program if memory allocation has failed
*************************************************************************/
void isNullExit(void *ptr);


/*************************************************************************
----- Purpose : Initialize a header struct
-- Parameters : None
------ Return : pointer to an initialized header struct
*************************************************************************/
struct hdr *newHeader();


/*************************************************************************
----- Purpose : free a header struct and all its members
-- Parameters : header
       header : a pointer to a valid header struct
------ Return : None
*************************************************************************/
void freeHeader(struct hdr *header);


/*************************************************************************
----- Purpose : set the value of a header
-- Parameters : header, line
       header : pointer to the header struct
         line : the string to be copied to the header
------ Return : None
*************************************************************************/
void setHeader(struct hdr *header, const char *line);


/*************************************************************************
----- Purpose : copy the value of a header struct to an allocated character array
-- Parameters : destination, header
  destination : the allocated memory to store the header value
       header : a pointer to a valid header struct
------ Return : None
*************************************************************************/
void copyHeader(char *destination, struct hdr *header);


/*************************************************************************
----- Purpose : Initialize the database
-- Parameters : None
------ Return : None; Exits program if memory allocation has failed
*************************************************************************/
void DB_create();


/*************************************************************************
---------- Purpose : free a Table struct and all its members
------- Parameters : table
             table : pointer to a valid table struct
----------- Return : None
*************************************************************************/
void freeTable(Table *table);


/*************************************************************************
---------- Purpose : free a Neighbourhood struct and all its members
------- Parameters : neighbourhood
     neighbourhood : pointer to a valid neighbourhood struct
----------- Return : None
*************************************************************************/
void freeNeighbourhood(Neighbourhood *neighbourhood);


/*************************************************************************
---------- Purpose : free a NeighbourhoodTable struct and all its members
------- Parameters : table
             table : pointer to a valid NeighbourhoodTable struct
----------- Return : None
*************************************************************************/
void freeNeighbourhoodTable(NeighbourhoodTable *table);


/*************************************************************************
---------- Purpose : free a PicnicTable struct and all its members
------- Parameters : table
             table : pointer to a valid PicnicTable struct
----------- Return : None
*************************************************************************/
void freePicnicTable(PicnicTable *table);


/*************************************************************************
---------- Purpose : Displays picnic table information of database
------- Parameters : None
----------- Return : None
*************************************************************************/
void printPicnicTables(void);


/*************************************************************************
---------- Purpose : Displays table type, surface and structure data
------- Parameters : None
----------- Return : None
*************************************************************************/
void printTableTables(void);


/*************************************************************************
---------- Purpose : Display neighbourhood information of database
------- Parameters : None
----------- Return : None
*************************************************************************/
void printNeighbourhoods(void);


/*************************************************************************
---------- Purpose : qsort compare function for sorting by NeighbourhoodName
------- Parameters : Two names to be compared
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser
*************************************************************************/
int compare_neighbourhoodName(const void *name_a, const void *name_b);


/*************************************************************************
---------- Purpose : qsort compare function for sorting by Ward
------- Parameters : Two wards to be compared
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser
*************************************************************************/
int compare_Ward(const void *name_a, const void *name_b);


/*************************************************************************
---------- Purpose : Counts appropriate type entries from Table structs 
					 given an option.
------- Parameters : value, table, opt
		     value : a string taken in from stdin (dashboard).
			 table : a valid pointer to Table struct.
	           opt : a valid option 0 - tableTypeTabe,
			   						1 - surfaceMaterialTable
									2 - structuralMaterialTable
----------- Return : The amount of entries of type for all picnic tables.
*************************************************************************/
int countTableEntries(char *value, Table *table, int opt);


/*************************************************************************
---------- Purpose : Counts all picnic table entries that have value for
					 their neighrbourhood id.
------- Parameters : value
		     value : a string taken in from stdin (dashboard).
----------- Return : The amount of picnic tables with value as their 
					 neighbourhood id.
*************************************************************************/
int countNeighbourhoodIDEntries(char *value);


/*************************************************************************
---------- Purpose : Counts all picnic table entries that have value for
					 their neighbourhood name.
------- Parameters : value
			 value : a string taken in from stdin (dashboard).
----------- Return : The amount of picnic tables with value as their
				     neighbourhood name.
*************************************************************************/
int countNeighbourhoodNameEntries(char *value);


/*************************************************************************
---------- Purpose : Counts all picnic table entries that have value for
					 their ward.
------- Parameters : value
		     value : a string taken in from stdin (dashboard).
----------- Return : The amount of picnic tables with value as their
					 neighbourhood name.
*************************************************************************/
int countWardEntries(char *value);


/*************************************************************************
---------- Purpose : qsort compare function to sort by table type.
------- Parameters : two table types to compare.
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser
*************************************************************************/
int compareTableType(const void *id_a, const void *id_b);


/*************************************************************************
---------- Purpose : qsort compare function to sort by surface material.
------- Parameters : two surface materials to compare.
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser.
*************************************************************************/
int compareSurfaceMaterial(const void *id_a, const void *id_b);


/*************************************************************************
---------- Purpose : qsort compare function to sort by structural material.
------- Parameters : two structural materials to compare.
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser.
*************************************************************************/
int compareStructuralMaterial(const void *id_a, const void *id_b);


/*************************************************************************
---------- Purpose : qsort compare function to sort neighbourhoods by name.
------- Parameters : two neighbourhood names to compare.
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser.
*************************************************************************/
int compareNeighbourhoodName(const void *name_a, const void *name_b);


/*************************************************************************
---------- Purpose : qsort compare function to sort by neighbourhood id.
------- Parameters : two neighbourhood ids to compare.
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser.
*************************************************************************/
int compareNeighbourhoodID(const void *id_a, const void *id_b);


/*************************************************************************
---------- Purpose : qsort compare function to sort by ward.
------- Parameters : two wards to compare.
----------- Return : 0 if equal, >0 if first is greater, <0 if first is lesser.
*************************************************************************/
int compareWard(const void *ward_a, const void *ward_b);


/*************************************************************************
---------- Purpose : compression helper function.
					 Write a string preceded by its length to a binary file.
------- Parameters : st, fp
                st : string to be written
                fp : pointer to a valid file opened to write binary
----------- Return : None
*************************************************************************/
void writeBinaryString(char *st, FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Read a string from a binary file as written by writeBinaryString.
------- Parameters : fp
                fp : pointer to a valid file opened to read binary
----------- Return : malloc'd string
*************************************************************************/
char *readBinaryString(FILE *fp);


/*************************************************************************
---------- Purpose : Compression helper function.
					 Write up to 255 strings of <32 characters.
					 Better compression per string than writeBinaryString.
------- Parameters : strings, size, fp
           strings : an array of character strings, each of length <32
		      size : the number of strings in the array
                fp : pointer to a valid file opened to write binary
----------- Return : None
*************************************************************************/
void writeBinaryShortStrings(char **strings, unsigned char size, FILE *fp);


/*************************************************************************
---------- Purpose : Compression helper function.
					 Read a series of strings written by writeBinaryShortStrings.
------- Parameters : fp
                fp : pointer to a valid file opened to read binary
----------- Return : malloc'd array of strings
*************************************************************************/
char **readBinaryShortStrings(FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Write all members of a Neighbourhood struct to a binary file.
------- Parameters : nbh, fp
               nbh : pointer to a Neighbourhood struct
                fp : pointer to a valid file opened to write binary
----------- Return : None
*************************************************************************/
void writeBinaryNeighbourhood(Neighbourhood *nbh, FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Read a neighbourhood from a binary file as written by writeBinaryNeighbourhood.
------- Parameters : fp
                fp : pointer to a valid file opened to read binary
----------- Return : malloc'd Neighbourhood pointer
*************************************************************************/
Neighbourhood *readBinaryNeighbourhood(FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Write all members of a Table struct to a binary file.
------- Parameters : tbl, fp
               tbl : pointer to a Table struct
                fp : pointer to a valid file opened to write binary
----------- Return : None
*************************************************************************/
void writeBinaryTable(Table *tbl, FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Read a Table from a binary file as written by writeBinaryTable.
------- Parameters : fp
                fp : pointer to a valid file opened to read binary
----------- Return : malloc'd Table pointer
*************************************************************************/
Table *readBinaryTable(FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Write all members of a NeighbourhoodTable struct to a binary file.
------- Parameters : nb, fp
                nb : pointer to a NeighbourhoodTable struct
                fp : pointer to a valid file opened to write binary
----------- Return : None
*************************************************************************/
void writeBinaryNeighbourhoodTable(NeighbourhoodTable *nb, FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Read a NeighbourhoodTable from a binary file
					 as written by writeBinaryNeighbourhoodTable.
------- Parameters : fp
                fp : pointer to a valid file opened to read binary
----------- Return : malloc'd NeighbourhoodTable pointer
*************************************************************************/
NeighbourhoodTable *readBinaryNeighbourhoodTable(FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Write all members of a PicnicTable struct to a binary file.
------- Parameters : table, fp
             table : pointer to a PicnicTable struct
                fp : pointer to a valid file opened to write binary
----------- Return : None
*************************************************************************/
void writeBinaryPicnicTable(PicnicTable *table, FILE *fp);


/*************************************************************************
---------- Purpose : compression helper function.
					 Read a PicnicTable from a binary file as
					 written by writeBinaryPicnicTable.
------- Parameters : fp
                fp : pointer to a valid file opened to read binary
----------- Return : malloc'd PicnicTable pointer
*************************************************************************/
PicnicTable *readBinaryPicnicTable(FILE *fp);


/*************************************************************************
---------- Purpose : write an existing database to a binary file
------- Parameters : fileName
          fileName : fileName to write the table to
----------- Return : None
*************************************************************************/
void writeBinaryDB(char *fileName);


/*************************************************************************
---------- Purpose : import a database from a binary file written by writeBinaryDB
------- Parameters : fileName
          fileName : fileName to read the table from
----------- Return : None
*************************************************************************/
void readBinaryDB(char *fileName);

#endif // DB_IMPL_H
