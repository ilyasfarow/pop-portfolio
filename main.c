#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "raylib.h"
#include <emscripten/emscripten.h>

/**
   raylib: WEB CHESS (RAYLIB + EMSCRIPTEN)

This program is a simple chess game rendered in the browser using Raylib.

Key ideas:
- The board is stored as a 2D array
- Mouse input is used to select and move pieces
- Each frame redraws everything (game loop)
- Movement logic is written manually for each piece

Important:
i are using Emscripten, so the browser controls the loop.
This means variables must be GLOBAL to persist between frames.
*/


// I renamed these to avoid breaking Raylib's built-in WHITE and BLACK colors
#define PLAYER_WHITE 0
#define PLAYER_BLACK 1

// Board settings
#define BOARD 8      // 8x8 chess board
#define TILE 80      // each square size in pixels


// CHESS BOARD DATA STRUCTURE

/*
Board stores integers:
Positive = white pieces
Negative = black pieces

Piece types:
1 = pawn
2 = bishop
3 = knight
4 = rook
5 = queen
6 = king
*/

int chess_board[8][8] =
{
    { -4, -3, -2, -5, -6, -2, -3, -4 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0,0,0,0,0,0,0,0 },
    { 0,0,0,0,0,0,0,0 },
    { 0,0,0,0,0,0,0,0 },
    { 0,0,0,0,0,0,0,0 },
    { 1,1,1,1,1,1,1,1 },
    { 4,3,2,5,6,2,3,4 }
};


// GAME STATE VARIABLES

// stores selected square (first click)
int selectedX = -1;
int selectedY = -1;

// tracks whose turn it is
int turn = PLAYER_WHITE;


// FUNCTION DECLARATIONS
void DrawBoard(void);
bool MovePiece(int fromX,int fromY,int toX,int toY);
void SwitchTurn(void);
char GetPieceChar(int piece);


// MAIN GAME LOOP (RUNS EVERY FRAME IN BROWSER)

void UpdateDrawFrame(void)
{
    // INPUT HANDLING

    // Detect mouse click
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        Vector2 mouse = GetMousePosition();

        // Convert pixel to board coordinates
        int x = mouse.x / TILE;
        int y = mouse.y / TILE;

        // Prevent crashes (VERY IMPORTANT)
        if (x < 0 || x >= 8 || y < 0 || y >= 8) return;

        // First click: select piece
        if (selectedX == -1)
        {
            if (chess_board[y][x] != 0)
            {
                selectedX = x;
                selectedY = y;
            }
        }
        else
        {
            // Second click: attempt move
            if (MovePiece(selectedX, selectedY, x, y))
            {
                SwitchTurn();
            }

            // reset selection
            selectedX = -1;
            selectedY = -1;
        }
    }

    // DRAWING

    BeginDrawing();

    // Always clear screen every frame
    // Without this, visuals break or smear
    ClearBackground(LIGHTGRAY);

    DrawBoard();

    // Debug text to confirm program is running
    DrawText("Chess Running", 10, 10, 20, RED);

    EndDrawing();
}


// MAIN FUNCTION

int main(void)
{
    // Create window
    InitWindow(BOARD*TILE, BOARD*TILE, "Chess Web");

    // Stabilises frame updates
    SetTargetFPS(60);

    // Register loop with browser
    emscripten_set_main_loop(UpdateDrawFrame, 0, 1);

    return 0;
}


// MOVEMENT LOGIC

/*
This function controls how pieces move.

Logic flow:
1. Validate move
2. Check turn
3. Check piece type
4. Apply movement rules
*/

bool MovePiece(int fromX,int fromY,int toX,int toY)
{
    int piece = chess_board[fromY][fromX];
    int target = chess_board[toY][toX];

    if (piece == 0) return false;

    bool white = piece > 0;
    bool black = piece < 0;

    // turn system
    if (turn==PLAYER_WHITE && black) return false;
    if (turn==PLAYER_BLACK && white) return false;

    // prevent capturing own piece
    if (target!=0 &&
       ((target>0 && white) ||
        (target<0 && black)))
        return false;

    int type = abs(piece);
    int direction = white ? -1 : 1;


    // PAWN LOGIC

    /*
    Pawns:
    - Move forward 1 square
    - Capture diagonally
    - Direction depends on colour
    */

    if(type==1)
    {
        // forward move
        if(toX==fromX && target==0 && toY==fromY+direction)
        {
            chess_board[toY][toX]=piece;
            chess_board[fromY][fromX]=0;
            return true;
        }

        // diagonal capture
        if(toY==fromY+direction &&
           (toX==fromX+1||toX==fromX-1) &&
           target!=0)
        {
            chess_board[toY][toX]=piece;
            chess_board[fromY][fromX]=0;
            return true;
        }

        return false;
    }


    // ROOK LOGIC

    /*
    Rook:
    - Moves in straight lines
    - Cannot jump over pieces
    */

    if(type==4)
    {
        if(fromX!=toX && fromY!=toY) return false;

        int stepX=(toX>fromX)-(toX<fromX);
        int stepY=(toY>fromY)-(toY<fromY);

        int x=fromX+stepX;
        int y=fromY+stepY;

        // check path is clear
        while(x!=toX || y!=toY)
        {
            if(chess_board[y][x]!=0) return false;
            x+=stepX;
            y+=stepY;
        }

        chess_board[toY][toX]=piece;
        chess_board[fromY][fromX]=0;
        return true;
    }


    // BISHOP LOGIC

    /*
    Bishop:
    - Moves diagonally
    - Must have equal x and y movement
    */

    if(type==2)
    {
        if(abs(toX-fromX)!=abs(toY-fromY)) return false;

        int stepX=(toX>fromX)?1:-1;
        int stepY=(toY>fromY)?1:-1;

        int x=fromX+stepX;
        int y=fromY+stepY;

        while(x!=toX)
        {
            if(chess_board[y][x]!=0) return false;
            x+=stepX;
            y+=stepY;
        }

        chess_board[toY][toX]=piece;
        chess_board[fromY][fromX]=0;
        return true;
    }


    // QUEEN LOGIC

    /*
    Queen:
    - Combination of rook + bishop
    */

    if(type==5)
    {
        // rook movement
        if(fromX==toX || fromY==toY)
        {
            int stepX=(toX>fromX)-(toX<fromX);
            int stepY=(toY>fromY)-(toY<fromY);

            int x=fromX+stepX;
            int y=fromY+stepY;

            while(x!=toX || y!=toY)
            {
                if(chess_board[y][x]!=0) return false;
                x+=stepX;
                y+=stepY;
            }

            chess_board[toY][toX]=piece;
            chess_board[fromY][fromX]=0;
            return true;
        }

        // bishop movement
        if(abs(toX-fromX)==abs(toY-fromY))
        {
            int stepX=(toX>fromX)?1:-1;
            int stepY=(toY>fromY)?1:-1;

            int x=fromX+stepX;
            int y=fromY+stepY;

            while(x!=toX)
            {
                if(chess_board[y][x]!=0) return false;
                x+=stepX;
                y+=stepY;
            }

            chess_board[toY][toX]=piece;
            chess_board[fromY][fromX]=0;
            return true;
        }

        return false;
    }

    return false;
}


// SWITCH TURN

void SwitchTurn(void)
{
    turn = (turn==PLAYER_WHITE) ? PLAYER_BLACK : PLAYER_WHITE;
}


// PIECE DISPLAY

char GetPieceChar(int piece)
{
    switch(abs(piece))
    {
        case 1:return 'P';
        case 2:return 'B';
        case 3:return 'N';
        case 4:return 'R';
        case 5:return 'Q';
        case 6:return 'K';
    }
    return '?';
}


// DRAW BOARD

void DrawBoard(void)
{
    for(int y=0;y<8;y++)
    {
        for(int x=0;x<8;x++)
        {
            // alternating squares
            Color square = ((x+y)%2==0) ? BEIGE : BROWN;

            DrawRectangle(x*TILE,y*TILE,TILE,TILE,square);

            int piece = chess_board[y][x];

            if(piece != 0)
            {
                char text[2] = { GetPieceChar(piece), '\0' };

                // white pieces = black text, black pieces = white text
                Color color = (piece > 0) ? BLACK : WHITE;

                DrawText(text,
                         x*TILE + TILE/2 - 10,
                         y*TILE + TILE/2 - 20,
                         40,
                         color);
            }
        }
    }
}
