#!/bin/bash
wget -O Makefile https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/Makefile
wget -O run_tests.sh https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/run_tests.sh
wget -O mission_clock.h https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/mission_clock.h
wget -O clock_sim.c https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/clock_sim.c
wget -O clock_sim.h https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/clock_sim.h
wget -O limits.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/limits.txt
wget -O nominal.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/nominal.txt
wget -O sequence.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/sequence.txt
wget -O burst.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/burst.txt
wget -O corrupt.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/corrupt.txt
wget -O wrap.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/wrap.txt
wget -O age.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/age.txt
wget -O tear.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/tear.txt
wget -O review.txt https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/review.txt
chmod a+rx run_tests.sh
rm -rf expected
mkdir -p expected
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/age.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/badclock.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/badpath.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/burst.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/corrupt.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/future.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/nominal.csv
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/nominal.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/sequence.csv
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/sequence.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/tear.out
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/wrap.csv
wget -P expected https://raw.githubusercontent.com/mmorri22/cse20133/main/finalproject/part2/expected/wrap.out
rm setup.sh
