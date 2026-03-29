# Chess Game (C + Raylib + Emscripten)

## Overview

This project is a simple chess game built in C using Raylib and compiled for the web using Emscripten.

The game allows players to move pieces using mouse input and follows basic chess movement rules.

## Features

* 8x8 chess board
* Mouse-based input
* Turn-based system (white vs black)
* Piece movement logic (pawn, rook, bishop, queen)
* Board stored as a 2D array

## Technical Details

* Written in C
* Uses Raylib for graphics
* Uses Emscripten to run in the browser
* Game loop handled per frame

## How It Works

* The board is represented as a 2D integer array
* Positive values = white pieces
* Negative values = black pieces
* Movement logic is handled manually in code

## How to Run

Compile with:
gcc main.c -o chess -lraylib

Or build using Emscripten for web deployment.
