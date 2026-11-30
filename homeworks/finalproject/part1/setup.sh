#!/bin/bash
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/Makefile
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/backend.h
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/backend_blas.c
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/backend_naive.c
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/burst.txt
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/corrupt.txt
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/flight_assert.h
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/frames.c
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/hk.h
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/hk_monitor.c
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/io.c
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/limits.txt
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/nominal.txt
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/review.txt
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/run_tests.sh
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/stale.txt
wget https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/stats.c
chmod a+rx run_tests.sh
mkdir -p expected
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/expected/badpath.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/expected/burst.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/expected/corrupt.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/expected/nominal.csv
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/expected/nominal.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/expected/stale.csv
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part1/expected/stale.out
rm setup.sh
