# Chess Engine - Ryan Allgeier

## About: 
This is a UCI engine coded in C which makes use of bitboards to represent the chess board.

## Features: 
Engine searches for best move by iterating through different depths based on time left. Determines best move by valuing resulting boards based on piece values and positions. In order to speed up searches, alpha and beta values are used to determine when a search is no longer worth looking into. Hashing is also used to store previously seen positions and quickly get information about what happens at those positions.

Search Features include: move ordering, quiescence, time management, repetition detection, 50 move rule

## Requirements:
Linux/WSL , gcc , make
```
git clone https://github.com/RyanAllgeier/Chess-Engine
cd Chess-Engine
```

## Build and Test:
In order to make chess file run "make". To reset files run "make clean". To run tests run "make test".

## Play Against: 
First create the bat file by:
```
@wsl.exe {Linux path to chess engine}
```
Make sure to save as .bat

Games are played on Cute Chess. 

To add the engine as an option to play against, go to Cute Chess -> tools -> settings -> engines -> add button in bottom left -> input name, location of bat file, location of folder to run within, and change protocol to uci.

There is also a bot account on lichess.com called ChessterBot101, WARNING bot account linked to my computer and engine needs to be running.

## Results:
Estimated ELO rating of 1686 +- 48. This calculated from 200 games against stockfish1700 at 60+1. (93-101-6)
perft checked to depth 5 on starting position and "Kiwipete" giving correct possibilities of 4,865,609 and 193,690,690.
perft_test went from 2.229 s to 0.603 s after optimizing attack detection.
Scores of Iterations against each other: (win-loss-draw) 20 games each
- Negamax vs random mover	20-0-0
- Move ordering vs without	13-1-6
- Quiescence vs without	6-0-14
- Transposition table vs without	12-2-6
- Positional eval vs material only 17-1-2

## Limits:
Bad inputs will trigger asserts and doesn't support UCI commands: stop, go depth, go movetime. Quiescence also doesn't detect a stalemate or checkmate.

## How it was built: 
All code was typed by me. I was guided through this project with the help of Claude as I had never touched C before or anything of this caliber. Claude was instructed to provide hints and review code as well as give explanations for what I was doing wrong. Being able to play a legal game of chess was the first step before actually implementing the engine, then I added features one at a time iteratively to ensure each version could beat the last.