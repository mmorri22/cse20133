# Author: Prof. Matthew Morrison
# E-mail: matt.morrison@nd.edu
#
# This is the Makefile for Final Project Part 2 - Mission Time.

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
SRCS := hk_monitor.c frames.c io.c stats.c mission_clock.c clock_sim.c
HDRS := hk.h backend.h flight_assert.h mission_clock.h clock_sim.h

# Rule 9: the backend is chosen at BUILD time, by linking exactly one file
NAIVE := backend_naive.c
BLAS := backend_blas.c
BLAS_LIBS := -l:libopenblas.so.0

# Build with the naive backend and run every test
test: hk_monitor
	./run_tests.sh ./hk_monitor

hk_monitor: $(SRCS) $(NAIVE) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) $(NAIVE) -o hk_monitor -lm

# Build with the BLAS backend and run every test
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

# The arguments for every test case, the same ones run_tests.sh uses
CASES := "nominal.txt limits.txt test_out/x.csv 1250000" \
	"sequence.txt limits.txt test_out/x.csv 2200000" \
	"burst.txt limits.txt test_out/x.csv 3075000" \
	"corrupt.txt limits.txt test_out/x.csv 4200000" \
	"nominal.txt limits.txt /no_such_folder/out.csv 1250000" \
	"wrap.txt limits.txt test_out/x.csv 4295092296" \
	"age.txt limits.txt test_out/x.csv 8825000" \
	"nominal.txt limits.txt test_out/x.csv 1165000" \
	"tear.txt limits.txt test_out/x.csv 4294967295 tear" \
	"nominal.txt limits.txt test_out/x.csv 1250000 broken"

# AddressSanitizer and UndefinedBehaviorSanitizer on every test case
sanitize: $(SRCS) $(NAIVE) $(HDRS)
	$(CC) $(CFLAGS) -fsanitize=address,undefined $(SRCS) $(NAIVE) -o hk_monitor_san -lm
	mkdir -p test_out
	for args in $(CASES); do echo "=== ./hk_monitor_san $$args"; ./hk_monitor_san $$args > /dev/null; done; true

# valgrind on every test case
valgrind: $(SRCS) $(NAIVE) $(HDRS)
	$(CC) $(CFLAGS_O0) $(SRCS) $(NAIVE) -o hk_monitor_O0 -lm
	mkdir -p test_out
	for args in $(CASES); do echo "=== valgrind ./hk_monitor_O0 $$args"; valgrind -q --leak-check=full --error-exitcode=9 ./hk_monitor_O0 $$args > /dev/null; done; true

# Cobra's Power of Ten rule set, on every .c file
p10:
	source $(COBRA_ENV) && p10check *.c

# Executable Names
executable_names := hk_monitor hk_monitor_blas hk_monitor_release hk_monitor_san hk_monitor_O0

# Make clean
clean:
	rm -rf *.o *.swp test_out _P10_.txt $(executable_names)
