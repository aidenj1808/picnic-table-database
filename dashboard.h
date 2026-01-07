/*----------------------------------------------------------------------------*\ 
| Written by: Jordan Beaubien
| For: CMPT 201, X01L, Assignment 3
| Lab instructor: Philip Mees
| Lecture instructor: Philip Mees
| Program/Module purpose: Serves as the user interface for all interaction with
| a picnic table database.
\*----------------------------------------------------------------------------*/

#ifndef DASHBOARD_H
#define DASHBOARD_H


/*************************************************************************
---------- Purpose : Converts value to titled format 
------- Parameters : value
             value : string to be converted
----------- Return : Value in titled format, must be freed after return
*************************************************************************/
char *totitle(char *value);


/*************************************************************************
---------- Purpose : Display dashboard to user
------- Parameters : None
----------- Return : None
*************************************************************************/
void printDashboard(void);


/*************************************************************************
---------- Purpose : Exports database to filename of users choice
------- Parameters : None
----------- Return : None
*************************************************************************/
void choose_export(void);


/*************************************************************************
---------- Purpose : Prints count of user-inputted values for specific table member
------- Parameters : None
----------- Return : None
*************************************************************************/
void choose_count(void);


/*************************************************************************
---------- Purpose : Sorts database by member value and exports to .csv
------- Parameters : None
----------- Return : None
*************************************************************************/
void choose_sortBy(void);


/*************************************************************************
---------- Purpose : Edit existing value within database
------- Parameters : None
----------- Return : None
*************************************************************************/
void choose_editEntry(void);


/*************************************************************************
---------- Purpose : Print picnic data based on member value
------- Parameters : None
----------- Return : None
*************************************************************************/
void choose_reportBy(void);


/*************************************************************************
---------- Purpose : Export database to binary file
------- Parameters : None
----------- Return : None
*************************************************************************/
void choose_compress(void);


/*************************************************************************
---------- Purpose : Display information for specific entry by table ID
------- Parameters : table_id
          table_id : Identifier for which entry to print
----------- Return : None
*************************************************************************/
void print_tableID(int table_id);

#endif // DASHBOARD_H
