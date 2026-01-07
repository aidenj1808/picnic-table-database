/*----------------------------------------------------------------------------*\ 
| Written by: Aiden Lumley, Andrew Dool & Jordan Beaubien
| For: CMPT 201, X01L, Assignment 3
| Lab instructor: Philip Mees
| Lecture instructor: Philip Mees
| Program/Module purpose: Helper function implementation of all functions used
| in DB.c.
\*----------------------------------------------------------------------------*/

#include "DB.h"      /* Import the public database header. */
#include "DB_impl.h"  /* Import the private database header */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


Neighbourhood *newNeighbourhood(char *id, char *name) {
	Neighbourhood *new_nbh = malloc(sizeof(Neighbourhood));

	new_nbh->id = malloc(sizeof(char) * (strlen(id) + 1));
	strcpy(new_nbh->id, id);

	new_nbh->name = malloc(sizeof(char) * (strlen(name) + 1));
	strcpy(new_nbh->name, name);

	return new_nbh;
}


NeighbourhoodTable *newNeighbourhoodTable() {
	NeighbourhoodTable *new_nbt = malloc(sizeof(NeighbourhoodTable));

	new_nbt->neighbourhoods = malloc(sizeof(Neighbourhood) * INIT_SIZE);
	for (int i = 0; i < INIT_SIZE; i++) {
		new_nbt->neighbourhoods[i] = NULL;
	}
	new_nbt->load = 0;
	new_nbt->capacity = INIT_SIZE;

	return new_nbt;
}


Table *newTable() {
	Table *new_table = malloc(sizeof(Table));

	new_table->type = malloc(sizeof(char *) * INIT_SIZE);
	for (int i = 0; i < INIT_SIZE; i++) {
		new_table->type[i] = NULL;
	}
	new_table->load = 0;
	new_table->capacity = INIT_SIZE;

	return new_table;
}


int foreignTableIndex(char *type, Table *table) {
	// if type is already stored, return the index where it is located
	for (int i = 0; i < table->load; i++) {
		if (table->type[i] && !strcmp(table->type[i], type)) {
			return i;
		}
	}

	// if the the table is full, resize it before continuing
	if (table->load >= table->capacity) {
		table->capacity *= 2;
		table->type = realloc(table->type, (sizeof(char *) * table->capacity));
		// set newly allocated memory to null pointers
		for (int i = table->load; i < table->capacity; i++) {
			table->type[i] = NULL;
		}
	}

	// add the type to the table
	table->type[table->load] = malloc(sizeof(char) * (strlen(type) + 1));
	strcpy(table->type[table->load], type);

	return table->load++;		//increment was too early; index 0 was being skipped
}


int foreignNeighbourIndex(char *neighbourhood_id, char *neighbourhood_name, NeighbourhoodTable *neighbourhoodTable) {
	// if neighbourhood_id is already stored, return the index of that neighbourhood
	for (int i = 0; i < neighbourhoodTable->load; i++) {
		if (neighbourhoodTable->neighbourhoods[i] && !strcmp(neighbourhoodTable->neighbourhoods[i]->id, neighbourhood_id)) {
			return i;
		}
	}

	// if the table is full, resize it before continuing
	if (neighbourhoodTable->load >= neighbourhoodTable->capacity) {
		neighbourhoodTable->capacity *= 2;
		neighbourhoodTable->neighbourhoods = realloc(neighbourhoodTable->neighbourhoods, (sizeof(Neighbourhood *) * neighbourhoodTable->capacity));
		// set newly allocated memory to null pointers
		for (int i = neighbourhoodTable->load; i < neighbourhoodTable->capacity; i++) {
			neighbourhoodTable->neighbourhoods[i] = NULL;
		}
	}

	// add the new neighbourhood to the table
	neighbourhoodTable->neighbourhoods[neighbourhoodTable->load] = newNeighbourhood(neighbourhood_id, neighbourhood_name);

	return neighbourhoodTable->load++;		//increment was too early; index 0 was being skipped
}


void inputTable(char *new_table_line, const char *delim) {
	char *token[10];
	PicnicTable *picnicTable = malloc(sizeof(PicnicTable));

	picnicTable->table_id = Db->load;

	// gather all needed tokens from the line
	token[0] = strtok(new_table_line, delim);
	for (int i = 1; i < 10; i++) {
		token[i] = strtok(NULL, delim);
	}

	// fill the table using the gathered tokens
	picnicTable->table_id = Db->load;
	picnicTable->site_id = atoi(token[0]);
	picnicTable->type_id = foreignTableIndex(token[1], Db->tableTypeTable);
	picnicTable->surface_id = foreignTableIndex(token[2], Db->surfaceMaterialTable);

	picnicTable->structure_id = foreignTableIndex(token[3], Db->structuralMaterialTable);

	picnicTable->streetAve = malloc(sizeof(char) * (strlen(token[4]) + 1));
	strcpy(picnicTable->streetAve, token[4]);

	picnicTable->neighbourhood_id = malloc(sizeof(char) * (strlen(token[5]) + 1));
	strcpy(picnicTable->neighbourhood_id, token[5]);
	foreignNeighbourIndex(token[5], token[6], Db->neighbourhoodTable);

	picnicTable->ward = malloc(sizeof(char) * (strlen(token[7]) + 1));
	strcpy(picnicTable->ward, token[7]);

	picnicTable->latitude = malloc(sizeof(char) * (strlen(token[8]) + 1));
	strcpy(picnicTable->latitude, token[8]);

	picnicTable->longitude = malloc(sizeof(char) * (strlen(token[9]) + 1));
	strcpy(picnicTable->longitude, token[9]);

	// assign the table to the database and increment the database load
	Db->picnicTableTable[Db->load++] = picnicTable;

	// resize picnicTableTable if it is full after this insert
	// this method doesn't require tracking the table capacity, but malloc's quite frequently; I'm not married to this implementation
	if (!(Db->load % INIT_SIZE)) {
		Db->picnicTableTable = realloc(Db->picnicTableTable, (sizeof(PicnicTable) * (Db->load + INIT_SIZE)));
	}
}


void isNullExit(void *ptr){
    if (!(ptr)) {
            printf("****************************\n");
            fprintf(stderr, "| Memory allocation failed |\n");
            printf("****************************\n");
            exit(EXIT_FAILURE);
    }
}


struct hdr {
	char *stringValue;
};


struct hdr *newHeader() {
	struct hdr *header = malloc(sizeof(header));
	header->stringValue = NULL;
	return header;
}


void freeHeader(struct hdr *header) {
	if (header->stringValue) {
		free(header->stringValue);
	}
	free(header);
}


void setHeader(struct hdr *header, const char *line) {
	header->stringValue = malloc(sizeof(char) * (strlen(line) + 1));
	strcpy(header->stringValue, line);
}


void copyHeader(char *destination, struct hdr *header) {
	strcpy(destination, header->stringValue);
}


void DB_create() {
	Db = malloc(sizeof(DataBase));
	Db->header = newHeader();
	Db->tableTypeTable = newTable();
	Db->surfaceMaterialTable = newTable();
	Db->structuralMaterialTable = newTable();
	Db->neighbourhoodTable = newNeighbourhoodTable();
	Db->picnicTableTable = malloc(sizeof(PicnicTable *) * INIT_SIZE);
	Db->load = 0;
}


void freeTable(Table *table) {
	// Frees all memory allocated for table.
	for (int i = 0; i < table->capacity; i++) {
		if (table->type[i]) {
			free(table->type[i]);
		}
	}
	free(table->type);
	free(table);
}


void freeNeighbourhood(Neighbourhood *neighbourhood) {
	if (neighbourhood) {
		free(neighbourhood->name);
		free(neighbourhood->id);
		free(neighbourhood);
	}
}


void freeNeighbourhoodTable(NeighbourhoodTable *table) {
	// Frees all memory allocated for neighbourhoodTable.
	for (int i = 0; i < table->capacity; i++) {
		if (table->neighbourhoods[i]) {
			freeNeighbourhood(table->neighbourhoods[i]);
		}
	}
	free(table->neighbourhoods);
	free(table);
}


void freePicnicTable(PicnicTable *table) {
	// Frees all memory allocated for picnicTableTable.
	free(table->longitude);
	free(table->latitude);
	free(table->ward);
	free(table->neighbourhood_id);
	free(table->streetAve);
	free(table);
}


void printPicnicTables(void) {
    if (Db->load == 0) {
        printf("Database is currently empty. Please run importDB\n");
        exit(EXIT_SUCCESS);
    } 
    printf("  Picnic Table Database:\n");
    printf("--------------------------------------------------------------------------------------------------------------\n");
    printf("| INDEX | SITE | TYPE | TOP | BODY | NB_ID |       STREET & AVENUE NAME        | Ward | Latitude | Longitude |\n");
    printf("--------+------+------+-----+------+-------+-----------------------------------+------+----------+------------\n");
    for (int i = 0; i < Db->load; i++) { // for each picnic table in the database
        printf("| %5d | %4d |", Db->picnicTableTable[i]->table_id, Db->picnicTableTable[i]->site_id);
        printf(" %4d | %3d | %4d |", Db->picnicTableTable[i]->type_id, Db->picnicTableTable[i]->surface_id, Db->picnicTableTable[i]->structure_id);
        printf(" %5s | %-33.33s |", Db->picnicTableTable[i]->neighbourhood_id, Db->picnicTableTable[i]->streetAve);
        printf(" %4s |", Db->picnicTableTable[i]->ward + 4);
        printf(" %-8.8s | %-9.9s |", Db->picnicTableTable[i]->latitude, Db->picnicTableTable[i]->longitude);
        printf("\n");
    }
    printf("--------------------------------------------------------------------------------------------------------------\n");
}


void printTableTables(void) {
    int i;

    printf("  Table Types:\n");
    printf("-----------------------------\n");
    printf("| ID |                 TYPE |\n");
    printf("-----+-----------------------\n");
    for (i = 0; i < Db->tableTypeTable->load; i++) {
        printf("| %2d | %20s |\n", i, Db->tableTypeTable->type[i]);
    } printf("-----------------------------\n");

    printf("\n  Surface Types:\n");
    printf("-----------------------------\n");
    printf("| ID |                 TYPE |\n");
    printf("-----+-----------------------\n");
    for (i = 0; i < Db->surfaceMaterialTable->load; i++) {
        printf("| %2d | %20s |\n", i, Db->surfaceMaterialTable->type[i]);
    } printf("-----------------------------\n");

    printf("\n  Structural Types:\n");
    printf("-----------------------------\n");
    printf("| ID |                 TYPE |\n");
    printf("-----+-----------------------\n");
    for (i = 0; i < Db->structuralMaterialTable->load; i++) {
        printf("| %2d | %20s |\n", i, Db->structuralMaterialTable->type[i]);
    } printf("-----------------------------\n");
}


void printNeighbourhoods(void) {
    int i;

    printf("  Neighbourhoods:\n");
    printf("----------------------------------------\n");
    printf("|  ID  |         NEIGHBOURHOOD         |\n");
    printf("-------+--------------------------------\n");
    for (i = 0; i < Db->neighbourhoodTable->load; i++) {
        printf("| %4s |", Db->neighbourhoodTable->neighbourhoods[i]->id);
        printf(" %29.29s |\n", Db->neighbourhoodTable->neighbourhoods[i]->name);
    } printf("-------+--------------------------------\n");

}


int compare_neighbourhoodName(const void *name_a, const void *name_b) {
    char *str1, *str2;
    str1 = (*(Neighbourhood **) name_a)->name;
    str2 = (*(Neighbourhood **) name_b)->name;
    return strcmp(str1, str2);
}


int compare_Ward(const void *name_a, const void *name_b) {
    char *str1, *str2;
    str1 = *(char **) name_a;
    str2 = *(char **) name_b;
    return strcmp(str1, str2);
}


int countTableEntries(char *value, Table *table, int opt) {
	int count = 0;
	int idx = 0;

	// If invalid option is chosen
	if (opt < 0 || opt > 3) {
		printf("**********************************************\n");
	    fprintf(stderr, "| Invalid option chosen in countTableEntries |\n");
        printf("**********************************************\n");
		exit(EXIT_FAILURE);
	}
	
	// For every Table type
	for (int i = 0; i < table->load; i++) {
		if (strcmp(value, table->type[i]) == 0) {
			idx = i;
			break;
		}
	}
	
	// If the value is not an existing type
	if (strcmp(value, table->type[idx]) != 0) {
		return 0;
	}
	
	// For every Picnic Table
	for (int i = 0; i < Db->load; i++) {
		// Increments count based on the option and its corresponding member to count
		if ((opt == 0 && Db->picnicTableTable[i]->type_id == idx) || \
			(opt == 1 && Db->picnicTableTable[i]->surface_id == idx) ||
			(opt == 2 && Db->picnicTableTable[i]->structure_id == idx)) {
			count++;
		}
	}
	return count;
}


int countNeighbourhoodIDEntries(char *value) {
	int count = 0;
	
	// For every Picnic Table
	for (int i = 0; i < Db->load; i++) {
		if (!strcmp(value, Db->picnicTableTable[i]->neighbourhood_id)) {
			count++;
		}
	}
	return count;
}


int countNeighbourhoodNameEntries(char *value) {
	int count = 0;
	int idx = 0;
	
	// For every neighbourhood
	for (int i = 0; i < Db->neighbourhoodTable->load; i++) {
		if (!strcmp(value, Db->neighbourhoodTable->neighbourhoods[i]->name)) {
			idx = i;
			break;
		}
	}
	
	// If the value is not an existing neighbourhood
	if (strcmp(value, Db->neighbourhoodTable->neighbourhoods[idx]->name) != 0) {
		return 0;	
	}

	// For every Picnic Table
	for (int i = 0; i < Db->load; i++) {
		if (!strcmp(value, Db->neighbourhoodTable->neighbourhoods[idx]->name) &&
			!strcmp(Db->picnicTableTable[i]->neighbourhood_id,
					Db->neighbourhoodTable->neighbourhoods[idx]->id)) {
			count++;
		}
	}
	return count;
}


int countWardEntries(char *value) {
	int count = 0;

	// For every Picnic Table
	for (int i = 0; i < Db->load; i++) {
		// If value and the picnic tables ward are the same
		if (!strcmp(value, Db->picnicTableTable[i]->ward)) {
			count++;
		}
	}
	return count;
}


int compareTableType(const void *id_a, const void *id_b) {
	PicnicTable *id1, *id2;
	
	id1 = *(PicnicTable **) id_a;
	id2 = *(PicnicTable **) id_b;
	
	return strcmp(Db->tableTypeTable->type[id1->type_id],
		          Db->tableTypeTable->type[id2->type_id]);
}


int compareSurfaceMaterial(const void *id_a, const void *id_b) {
	PicnicTable *id1, *id2;
	
	id1 = *(PicnicTable **) id_a;
	id2 = *(PicnicTable **) id_b;
	
	return strcmp(Db->surfaceMaterialTable->type[id1->surface_id],
		          Db->surfaceMaterialTable->type[id2->surface_id]);
}


int compareStructuralMaterial(const void *id_a, const void *id_b) {
	PicnicTable *id1, *id2;
	
	id1 = *(PicnicTable **) id_a;
	id2 = *(PicnicTable **) id_b;
	
	return strcmp(Db->structuralMaterialTable->type[id1->structure_id],
		          Db->structuralMaterialTable->type[id2->structure_id]);
}


int compareNeighbourhoodName(const void *name_a, const void *name_b) {
	Neighbourhood *name1, *name2;

	name1 = *(Neighbourhood **) name_a;
	name2 = *(Neighbourhood **) name_b;

	return strcmp(name1->name, name2->name);
}


int compareNeighbourhoodID(const void *id_a, const void *id_b) {
	PicnicTable *id1, *id2;

	id1 = *(PicnicTable **) id_a;
	id2 = *(PicnicTable **) id_b;

	return strcmp(id1->neighbourhood_id, id2->neighbourhood_id);
}


int compareWard(const void *ward_a, const void *ward_b) {
	PicnicTable *ward1, *ward2;

	ward1 = *(PicnicTable **) ward_a;
	ward2 = *(PicnicTable **) ward_b;

	return strcmp(ward1->ward, ward2->ward);
}


void writeBinaryString(char *st, FILE *fp) {
	unsigned short len = (unsigned short)strlen(st);
	fwrite(&len, sizeof(unsigned short), 1, fp);
	fwrite(st, sizeof(char), strlen(st), fp);
}


char *readBinaryString(FILE *fp) {
	unsigned short len[1];
	fread(len, sizeof(unsigned short), 1, fp);
	
	char *string_output = malloc(sizeof(char) * (*len + 1));
	fread(string_output, sizeof(char), *len, fp);
	string_output[*len] = '\0';
	return string_output;
}


void writeBinaryShortStrings(char **strings, unsigned char size, FILE *fp) {
	fwrite(&size, sizeof(unsigned char), 1, fp);		// record number of strings to be written, up to 255

	unsigned short lengths[3] = { 0 };
	int i = 0;
	while (i < (int)size) {
		lengths[i % 3] = (unsigned short)strlen(strings[i]);
		i++;

		if (!(i % 3)) {					// write the lengths of three strings as 2 bytes (5 bits each, 1 remainder at front; 0111 1122 2223 3333)
			unsigned short len = 0;
			len = (0x0000 | ((0x001f & lengths[0]) << 10) | ((0x001f & lengths[1]) << 5) | ((0x001f & lengths[2])));
			fwrite(&len, sizeof(unsigned short), 1, fp);
			lengths[0] = 0;
			lengths[1] = 0;
			lengths[2] = 0;
		}
	}

	if (lengths[0]) {					// write leftover lengths if present
		unsigned short len = 0;
		len = (0x0000 | ((0x001f & lengths[0]) << 10) | ((0x001f & lengths[1]) << 5) | ((0x001f & lengths[2])));
		fwrite(&len, sizeof(unsigned short), 1, fp);
	}

	for (int i = 0; i < size; i++) {	// write the strings sequentially
		fwrite(strings[i], sizeof(char), strlen(strings[i]), fp);
	}
}


char **readBinaryShortStrings(FILE *fp) {
	unsigned char read[1];
	fread(read, sizeof(unsigned char), 1, fp);	// find the number of strings to be read

	int size = (int)read[0];
	unsigned short *lengths = malloc(sizeof(unsigned short) * size);
	char **strings = malloc(sizeof(char *) * size);

	unsigned short len[1];
	int i = 0;
	while (i < size) {				// read and store all string lengths
		if (!(i % 3)) {
			fread(len, sizeof(unsigned short), 1, fp);
		}

		int shift = 10 - (5 * (i % 3));
		lengths[i] = ((*len >> shift) & 0x001f);

		i++;
	}		

	for (i = 0; i < size; i++) {	// read and store each string
		strings[i] = malloc(sizeof(char) * ((int)lengths[i] + 1));
		fread(strings[i], sizeof(char), (int)lengths[i], fp);
		strings[i][lengths[i]] = '\0';
	}

	free(lengths);
	return strings;
}


void writeBinaryNeighbourhood(Neighbourhood *nbh, FILE *fp) {
	char *strings[2] = {nbh->id, nbh->name};
	writeBinaryShortStrings(strings, 2, fp);
}


Neighbourhood *readBinaryNeighbourhood(FILE *fp) {
	char **read = readBinaryShortStrings(fp);

	Neighbourhood *nbh = newNeighbourhood(read[0], read[1]);
	free(read[0]);
	free(read[1]);
	free(read);

	return nbh;
}


void writeBinaryTable(Table *tbl, FILE *fp) {
	unsigned char size = (unsigned char)tbl->load;
	fwrite(&size, sizeof(unsigned char), 1, fp);
	writeBinaryShortStrings(tbl->type, (unsigned char)tbl->load, fp);
}


Table *readBinaryTable(FILE *fp) {
	Table *table = malloc(sizeof(Table));

	unsigned char read[1];
	fread(read, sizeof(unsigned char), 1, fp);
	table->load = (int)read[0];

	table->type = readBinaryShortStrings(fp);

	table->capacity = INIT_SIZE;
	while (table->capacity <= table->load) { table->capacity *= 2; }

	table->type = realloc(table->type, (sizeof(char *) * table->capacity));
	for (int i = table->load; i < table->capacity; i++) {
		table->type[i] = NULL;
	}

	return table;
}


void writeBinaryNeighbourhoodTable(NeighbourhoodTable *nb, FILE *fp) {
	unsigned short size = (unsigned short)nb->load; 
	fwrite(&size, sizeof(unsigned short), 1, fp);

	char **ids = malloc(sizeof(char *) * nb->load);
	char **names = malloc(sizeof(char *) * nb->load);

	for (int i = 0; i < nb->load; i++) {
		ids[i] = nb->neighbourhoods[i]->id;
		names[i] = nb->neighbourhoods[i]->name;
	}

	writeBinaryShortStrings(ids, (unsigned char)nb->load, fp);
	writeBinaryShortStrings(names, (unsigned char)nb->load, fp);

	free(ids);
	free(names);
}


NeighbourhoodTable *readBinaryNeighbourhoodTable(FILE *fp) {
	NeighbourhoodTable *nbt = malloc(sizeof(NeighbourhoodTable));
	unsigned short size[1];

	fread(size, sizeof(unsigned short), 1, fp);
	nbt->load = (int)size[0];
	nbt->capacity = INIT_SIZE;
	while (nbt->capacity <= nbt->load) { nbt->capacity *= 2; }		// table size can be extrapolated from table load at time of read

	char **ids = readBinaryShortStrings(fp);
	char **names = readBinaryShortStrings(fp);

	nbt->neighbourhoods = malloc(sizeof(Neighbourhood *) * nbt->capacity);
	for (int i = 0; i < nbt->capacity; i++) {
		if (i < nbt->load) {
			nbt->neighbourhoods[i] = newNeighbourhood(ids[i], names[i]);
			free(ids[i]);
			free(names[i]);
		} else {
			nbt->neighbourhoods[i] = NULL;
		}
	}

	free(ids);
	free(names);
	return nbt;
}


void writeBinaryPicnicTable(PicnicTable *table, FILE *fp) {
	unsigned long site_id, type_id, surface_id, structure_id, pack = 0;
	unsigned short table_id;

	site_id = (unsigned long)table->site_id;
	type_id = (unsigned long)table->type_id;
	surface_id = (unsigned long)table->surface_id;
	structure_id = (unsigned long)table->structure_id;

	site_id = (site_id & 0x3fff) << 18;
	type_id = (type_id & 0x3f) << 12;
	surface_id = (surface_id & 0x3f) << 6;
	structure_id = structure_id & 0x3f;
	pack = pack | site_id | type_id | surface_id | structure_id;
	
	table_id = (unsigned short)table->table_id;

	fwrite(&pack, sizeof(unsigned long), 1, fp);
	fwrite(&table_id, sizeof(unsigned short), 1, fp);

	char *strings[4] = {table->neighbourhood_id,
						table->ward + 5,
						table->latitude,
						table->longitude};
	writeBinaryShortStrings(strings, 4, fp);
	writeBinaryString(table->streetAve, fp);
}


PicnicTable *readBinaryPicnicTable(FILE *fp) {
	PicnicTable *table = malloc(sizeof(PicnicTable));
	unsigned long pack[1];
	unsigned short table_id[1];

	fread(pack, sizeof(unsigned long), 1, fp);
	fread(table_id, sizeof(unsigned short), 1, fp);
	
	char **strings = readBinaryShortStrings(fp);
	char *streetAve = readBinaryString(fp);

	table->site_id = (int) (pack[0] >> 18) & 0x3fff;
	table->type_id = (int) (pack[0] >> 12) & 0x3f;
	table->surface_id = (int) (pack[0] >> 6) & 0x3f;
	table->structure_id = (int) pack[0] & 0x3f;
	table->table_id = (int) *table_id;
	table->streetAve = streetAve;
	table->neighbourhood_id = strings[0];
	table->ward = malloc(sizeof(char) * (6 + strlen(strings[2])));
				strcpy(table->ward, "WARD ");
				strcat(table->ward, strings[1]);
				free(strings[1]);
	table->latitude = strings[2];
	table->longitude = strings[3];

	free(strings);
	return table;
}


void writeBinaryDB(char *fileName) {
	FILE *fp = fopen(fileName, "wb");
	isNullExit(fp);

	char header[300];
	int load = Db->load;
	fwrite(&load, sizeof(int), 1, fp);

	copyHeader(header, Db->header);
	writeBinaryString(header, fp);
	writeBinaryTable(Db->tableTypeTable, fp);
	writeBinaryTable(Db->surfaceMaterialTable, fp);
	writeBinaryTable(Db->structuralMaterialTable, fp);
	writeBinaryNeighbourhoodTable(Db->neighbourhoodTable, fp);
	
	for (int i = 0; i < Db->load; i++) {
		writeBinaryPicnicTable(Db->picnicTableTable[i], fp);
	}

	fclose(fp);
}


void readBinaryDB(char *fileName) {
	FILE *fp = fopen(fileName, "rb");
	isNullExit(fp);

	Db = malloc(sizeof(DataBase));
	int load[1];
	fread(load, sizeof(int), 1, fp);
	Db->load = *load;

	Db->header = newHeader();				// header needs to be read separately so it can be freed
	char *header = readBinaryString(fp);
	setHeader(Db->header, header);
	free(header);

	Db->tableTypeTable = readBinaryTable(fp);
	Db->surfaceMaterialTable = readBinaryTable(fp);
	Db->structuralMaterialTable = readBinaryTable(fp);
	Db->neighbourhoodTable = readBinaryNeighbourhoodTable(fp);

	int size = Db->load;
	size++;

	while(size % INIT_SIZE) { size++; }		// picnicTableTable must be a multiple of INIT_SIZE for resize to work
	Db->picnicTableTable = malloc(sizeof(PicnicTable *) * size);

	for (int i = 0; i < size; i++) {
		if (i < Db->load) {
			Db->picnicTableTable[i] = readBinaryPicnicTable(fp);
		} else {
			Db->picnicTableTable[i] = NULL;
		}
	}

	fclose(fp);
}



