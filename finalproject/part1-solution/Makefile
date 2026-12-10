# Author: Prof. Matthew Morrison
# E-mail: matt.morrison@nd.edu
#
# This is the Makefile for Final Project Part 1 - Flight Readiness Review.

# bash is needed to load Cobra
SHELL := /bin/bash

# gcc is for the compiler for C
CC := gcc

# CFLAGS are the compiler flags for when we compile C code in this course
FLAGS := -O2 -g -Wall -Wextra -Wconversion -Wshadow -Werror
CFLAGS := -std=c2x $(FLAGS)

# CFLAGS_O0 is identical but unoptimized, so valgrind reports exact lines
CFLAGS_O0 := -std=c2x -O0 -g -Wall -Wextra -Wconversion -Wshadow -Werror

# The course installation of Cobra
COBRA_ENV := /escnfs/courses/fa26-cse-20133.01/public/cobra/cobra_env.sh

# Every source file except the backend
SRCS := hk_monitor.c frames.c io.c stats.c
HDRS := hk.h backend.h flight_assert.h

# F-14 (Rule 9): the backend is chosen at BUILD time, by linking exactly one
# file. The starter linked BOTH backends into every program and picked one at
# run time with a function pointer.
NAIVE := backend_naive.c
BLAS := backend_blas.c
BLAS_LIBS := -l:libopenblas.so.0

# Build with the naive backend and run every test
test: hk_monitor
	./run_tests.sh ./hk_monitor

hk_monitor: $(SRCS) $(NAIVE) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) $(NAIVE) -o hk_monitor -lm

# F-14 (Part 5): the new blas target builds with the BLAS backend and runs every test.
# Only this target links OpenBLAS; the naive build does not need it.
blas: $(SRCS) $(BLAS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) $(BLAS) -o hk_monitor_blas $(BLAS_LIBS) -lm
	./run_tests.sh ./hk_monitor_blas

# Build the way a "release" would be built, with NDEBUG defined
release: $(SRCS) $(NAIVE) $(HDRS)
	$(CC) $(CFLAGS) -DNDEBUG $(SRCS) $(NAIVE) -o hk_monitor_release -lm
	./run_tests.sh ./hk_monitor_release

# GCC's static analyzer
analyze: $(SRCS) $(NAIVE) $(BLAS) $(HDRS)
	$(CC) $(CFLAGS) -fanalyzer -c $(SRCS) $(NAIVE) $(BLAS)
	rm -f *.o

# AddressSanitizer and UndefinedBehaviorSanitizer on every input
sanitize: $(SRCS) $(NAIVE) $(HDRS)
	$(CC) $(CFLAGS) -fsanitize=address,undefined $(SRCS) $(NAIVE) -o hk_monitor_san -lm
	mkdir -p test_out
	-./hk_monitor_san nominal.txt limits.txt test_out/san.csv
	-./hk_monitor_san stale.txt limits.txt test_out/san.csv
	-./hk_monitor_san burst.txt limits.txt test_out/san.csv
	-./hk_monitor_san corrupt.txt limits.txt test_out/san.csv
	-./hk_monitor_san nominal.txt limits.txt /no_such_folder/out.csv

# valgrind on every input
valgrind: $(SRCS) $(NAIVE) $(HDRS)
	$(CC) $(CFLAGS_O0) $(SRCS) $(NAIVE) -o hk_monitor_O0 -lm
	mkdir -p test_out
	-valgrind --leak-check=full ./hk_monitor_O0 nominal.txt limits.txt test_out/vg.csv
	-valgrind --leak-check=full ./hk_monitor_O0 stale.txt limits.txt test_out/vg.csv
	-valgrind --leak-check=full ./hk_monitor_O0 burst.txt limits.txt test_out/vg.csv
	-valgrind --leak-check=full ./hk_monitor_O0 corrupt.txt limits.txt test_out/vg.csv
	-valgrind --leak-check=full ./hk_monitor_O0 nominal.txt limits.txt /no_such_folder/out.csv

# Cobra's Power of Ten rule set, on every .c file
p10:
	source $(COBRA_ENV) && p10check *.c

# Executable Names
executable_names := hk_monitor hk_monitor_blas hk_monitor_release hk_monitor_san hk_monitor_O0

# Make clean
clean:
	rm -rf *.o *.swp test_out _P10_.txt $(executable_names)
