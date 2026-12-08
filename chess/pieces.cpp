
#include <algorithm>
#include <cstdlib>
#include "pieces.h"

// Return a readable name for each colour.
// The fallback handles an invalid Colour value.
const char* colourPrinter(Colour colour)
{
    switch (colour)
    {
        case Colour::White:
            return "White";
        case Colour::Black:
            return "Black";
    }

    return "Unknown";
}

// Initialise the common colour property shared by all pieces.
Piece::Piece(Colour colour)
    : colour(colour) {}

// Return the colour stored by the base Piece class.
Colour Piece::getColour() const
{
    return colour;
}

// -------------------- King --------------------

King::King(Colour colour) : Piece(colour) {}

const char* King::getName() const
{
    return "King";
}

// The King moves only one square, so no intermediate squares
// need to be checked.
bool King::requiresClearPath() const
{
    return false;
}

bool King::validateMove(int initialRow, int initialColumn,
                        int finalRow, int finalColumn) const
{
    // Calculate the distance travelled along each board axis.
    int rowDifference = std::abs(initialRow - finalRow);
    int columnDifference = std::abs(initialColumn - finalColumn);

    // The King moves one square in any direction.
    // Taking the maximum ensures that neither difference exceeds one.
    return std::max(rowDifference, columnDifference) == 1;
}

// -------------------- Rook --------------------

Rook::Rook(Colour colour) : Piece(colour) {}

const char* Rook::getName() const
{
    return "Rook";
}

// The Rook cannot jump over other pieces.
bool Rook::requiresClearPath() const
{
    return true;
}

bool Rook::validateMove(int initialRow, int initialColumn,
                        int finalRow, int finalColumn) const
{
    int rowDifference = std::abs(initialRow - finalRow);
    int columnDifference = std::abs(initialColumn - finalColumn);

    // A Rook moves along exactly one axis, so either the row
    // or the column must remain unchanged, but not both.
    return (rowDifference == 0 && columnDifference > 0) ||
           (rowDifference > 0 && columnDifference == 0);
}

// -------------------- Bishop --------------------

Bishop::Bishop(Colour colour) : Piece(colour) {}

const char* Bishop::getName() const
{
    return "Bishop";
}

// The Bishop cannot jump over other pieces.
bool Bishop::requiresClearPath() const
{
    return true;
}

bool Bishop::validateMove(int initialRow, int initialColumn,
                          int finalRow, int finalColumn) const
{
    int rowDifference = std::abs(initialRow - finalRow);
    int columnDifference = std::abs(initialColumn - finalColumn);

    // A diagonal movement requires equal, non-zero changes
    // in both the row and column.
    return rowDifference != 0 && rowDifference == columnDifference;
}

// -------------------- Queen --------------------

Queen::Queen(Colour colour) : Piece(colour) {}

const char* Queen::getName() const
{
    return "Queen";
}

// The Queen cannot jump over other pieces.
bool Queen::requiresClearPath() const
{
    return true;
}

bool Queen::validateMove(int initialRow, int initialColumn,
                         int finalRow, int finalColumn) const
{
    int rowDifference = std::abs(initialRow - finalRow);
    int columnDifference = std::abs(initialColumn - finalColumn);

    // The Queen combines the Rook's horizontal and vertical
    // movements with the Bishop's diagonal movement.
    return (rowDifference == 0 && columnDifference > 0) ||
           (rowDifference > 0 && columnDifference == 0) ||
           (rowDifference != 0 && rowDifference == columnDifference);
}

// -------------------- Knight --------------------

Knight::Knight(Colour colour) : Piece(colour) {}

const char* Knight::getName() const
{
    return "Knight";
}

// Unlike sliding pieces, the Knight can jump over other pieces.
bool Knight::requiresClearPath() const
{
    return false;
}

bool Knight::validateMove(int initialRow, int initialColumn,
                          int finalRow, int finalColumn) const
{
    int rowDifference = std::abs(initialRow - finalRow);
    int columnDifference = std::abs(initialColumn - finalColumn);

    // An L-shaped movement consists of two squares along one axis
    // and one square along the other.
    return (rowDifference == 1 && columnDifference == 2) ||
           (rowDifference == 2 && columnDifference == 1);
}

// -------------------- Pawn --------------------

Pawn::Pawn(Colour colour) : Piece(colour) {}

const char* Pawn::getName() const
{
    return "Pawn";
}

// The Pawn's initial two-square move requires the intermediate
// square to be empty, which is checked separately by ChessGame.
bool Pawn::requiresClearPath() const
{
    return true;
}

bool Pawn::validateMove(int initialRow, int initialColumn,
                        int finalRow, int finalColumn) const
{
    // Delegate normal movement to the five-parameter overload,
    // which handles both forward movement and diagonal attacks.
    return validateMove(initialRow, initialColumn,
                        finalRow, finalColumn, false);
}

bool Pawn::validateMove(int initialRow, int initialColumn,
                        int finalRow, int finalColumn, bool isAttacking) const
{
    // Calculate forward movement relative to the Pawn's colour.
    // White moves towards increasing row indices, while Black
    // moves towards decreasing row indices.
    int rowDifference = (getColour() == Colour::White)
                            ? finalRow - initialRow
                            : initialRow - finalRow;

    int columnDifference = std::abs(initialColumn - finalColumn);

    // Pawns attack diagonally but move forward without capturing.
    if (isAttacking)
    {
        return rowDifference == 1 && columnDifference == 1;
    }

    // A normal forward move covers exactly one square.
    if (rowDifference == 1 && columnDifference == 0)
    {
        return true;
    }

    // A two-square forward move is allowed only from the Pawn's
    // initial rank. ChessGame separately checks the intermediate square.
    if (rowDifference == 2 && columnDifference == 0)
    {
        return (getColour() == Colour::White && initialRow == 1) ||
               (getColour() == Colour::Black && initialRow == 6);
    }

    // All other movements are invalid for a Pawn.
    return false;
}
