#-------------------------------------------------------------------------------
# Written by: Aiden Lumley, Andrew Dool & Jordan Beaubien
# For: CMPT 201, X01L, Assignment 3
# Lab instructor: Dr. Philip Mees
# Lecture instructor: Dr. Philip Mees
# Program purpose: To implement a database in C with user interatction to 
# query the database. This program is designed to store picnic tables in
# Edmonton, AB.
# ------------------------------------------------------------------------------

CC = gcc
CFLAGS = -Wall -std=c99

#--------------RUN_PROGRAM--------------#

all: dashboard


#---------------DASHBOARD---------------#

dashboard: dashboard.o DB.o DB_impl.o
	$(CC) $^ -o $@
	@ mkdir -p compress_database
	@ mkdir -p export_database
	@ mkdir -p export_sorted
	@ mkdir -p testing/testOUT

dashboard.o: dashboard.c dashboard.h
	@ $(CC) $(CFLAGS) -g -c $<

DB.o: DB.c DB.h 
	@ $(CC) $(CFLAGS) -g -c $<

DB_impl.o: DB_impl.c DB_impl.h
	@ $(CC) $(CFLAGS) -g -c $<

dbTest: dbTest.o DB.o DB_impl.o
	@ $(CC) $^ -o $@
	@ mkdir -p compress_database
	@ mkdir -p export_database
	@ mkdir -p export_sorted
	@ mkdir -p testing/testOUT

dbTest.o: dbTest.c 
	@ $(CC) $(CFLAGS) -g -c $<


#-----------------TESTS-----------------#

tests: testDash testDash_bin2csv testDash_csv2bin testDash_count testDash_sort testDash_edit testDash_report

testDash: dashboard
	$(info ** Testing dashboard **)
	@ ./dashboard -c testing/PicnicTableSmall.csv < testing/testIN/testIN_dashboardTest.txt > testing/testOUT/testOUT_dashboardTest.txt
	@ diff testing/testOUT/testOUT_dashboardTest.txt testing/testCORRECT/testCORRECT_dashboardTest.txt

testDash_bin2csv: dashboard
	$(info ** Testing .bin -> .csv **)
	@ ./dashboard -b PicnicTable.bin < testing/testIN/testIN_bin2csv.txt > testing/testOUT/testOUT_export.txt
	@ diff testing/testOUT/testOUT_export.txt testing/testCORRECT/testCORRECT_export.txt
	@ diff export_database/testOUT_bin2csv.csv testing/PicnicTableSmall.csv

testDash_csv2bin: dashboard
	$(info ** Testing .csv -> .bin **)
	@ ./dashboard -c testing/PicnicTableSmall.csv < testing/testIN/testIN_csv2bin.txt > testing/testOUT/testOUT_compress.txt
	@ diff testing/testOUT/testOUT_compress.txt testing/testCORRECT/testCORRECT_compress.txt
	@ diff compress_database/testOUT_csv2bin.bin PicnicTable.bin

testDash_count: dashboard
	$(info ** Testing chooseCount **)
	@ ./dashboard -c testing/PicnicTableSmall.csv < testing/testIN/testIN_chooseCount.txt > testing/testOUT/testOUT_chooseCount.txt
	@ diff testing/testOUT/testOUT_chooseCount.txt testing/testCORRECT/testCORRECT_chooseCount.txt

testDash_sort: dashboard
	$(info ** Testing chooseSort **)
	@ ./dashboard -c testing/PicnicTableGENERIC.csv < testing/testIN/testIN_chooseSort.txt > testing/testOUT/testOUT_chooseSort.txt
	@ diff testing/testOUT/testOUT_chooseSort.txt testing/testCORRECT/testCORRECT_chooseSort.txt
	@ diff export_sorted testing/testCORRECT/testCORRECT_sortedExport

testDash_edit: dashboard
	$(info ** Testing chooseEdit **)
	@ ./dashboard -c testing/PicnicTableSmall.csv  < testing/testIN/testIN_chooseEdit.txt > testing/testOUT/testOUT_chooseEdit.txt
	@ diff testing/testOUT/testOUT_chooseEdit.txt testing/testCORRECT/testCORRECT_chooseEdit.txt

testDash_report: dashboard
	$(info ** Testing chooseReport **)
	@ ./dashboard -c testing/PicnicTableSmall.csv < testing/testIN/testIN_chooseReport.txt > testing/testOUT/testOUT_chooseReport.txt
	@ diff testing/testOUT/testOUT_chooseReport.txt testing/testCORRECT/testCORRECT_chooseReport.txt


#-------------MEMORY_CHECKS-------------#

# LinuxOS memory leak testing
valgrind_dbTest: dbTest
	valgrind --leak-check=yes ./dbTest

valgrind_dashboard_test: dashboard
	valgrind --leak-check=yes ./dashboard -c testing/PicnicTableSmall.csv
#	valgrind --leak-check=yes ./dashboard -c testing/PicnicTable.csv

# MacOS memory leak testing
leaks_dbTest_test: dbTest
	leaks --atExit --list -- ./dbTest

leaks_dashboard_test: dashboard
	leaks --atExit --list -- ./dashboard -c testing/PicnicTableSmall.csv
#	leaks --atExit --list -- ./dashboard -c testing/PicnicTable.csv


#--------------CLEAN_&_TAR--------------#

.PHONY: tests clean tar

clean: clean_tests
	$(info Cleaning objects and executables)
	@ rm -f dashboard
	@ rm -f -r export_sorted
	@ rm -f -r export_database
	@ rm -f -r compress_database
	@ rm -f *.o

clean_tests:
	$(info Cleaning Test Files)
	@ rm -f dbTest
	@ rm -f testing/testOUT/*

tar: 
	tar -czvf ../A3.tar.gz -C ../ A3
