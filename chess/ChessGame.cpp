
#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
#include "ChessGame.h"

// Initialise the board, active colour and game status.
ChessGame::ChessGame()
{
    activeColour = Colour::White;
    gameOver = false;

    blackKingSide = false;
    blackQueenSide = false;
    whiteKingSide = false;
    whiteQueenSide = false;

    // Initialise every board square as empty.
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            board[i][j] = nullptr;
        }
    }
}


// Delete all pieces when the ChessGame object is destroyed.
ChessGame::~ChessGame()
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            delete board[i][j];
        }
    }
}


// Check whether a square contains no piece.
bool ChessGame::isSquareEmpty(int row, int column) const
{
    return board[row][column] == nullptr;
}


// Validate a square coordinate, such as E2.
bool ChessGame::isInsideBoard(const char* position) const
{
    if (position == nullptr || position[0] == '\0' ||
        position[1] == '\0' || position[2] != '\0')
    {
        return false;
    }

    return !(position[0] < 'A' || position[0] > 'H' ||
             position[1] < '1' || position[1] > '8');
}


// Check whether a square contains an opponent's piece.
bool ChessGame::isOpponentPiece(int row, int column, Colour colour) const
{
    if (isSquareEmpty(row, column))
    {
        return false;
    }

    return board[row][column]->getColour() != colour;
}


// Check whether all squares between the starting and destination squares are empty.
bool ChessGame::isPathClear(int initialRow, int initialColumn,
                            int finalRow, int finalColumn) const
{
    // Each direction is -1, 0 or 1 along its axis.
    int rowDirection = (finalRow > initialRow) - (initialRow > finalRow);
    int columnDirection = (finalColumn > initialColumn) - (initialColumn > finalColumn);

    // Move one square forward to exclude the starting square.
    initialRow += rowDirection;
    initialColumn += columnDirection;

    // Check intermediate squares without including the destination.
    while (initialColumn != finalColumn || initialRow != finalRow)
    {
        if (board[initialRow][initialColumn] != nullptr)
        {
            return false;
        }

        initialColumn += columnDirection;
        initialRow += rowDirection;
    }

    return true;
}


// Find the position of the King belonging to the given colour.
bool ChessGame::findKing(Colour colour, int& kingRow, int& kingColumn) const
{
    for (int r = 0; r < 8; ++r)
    {
        for (int c = 0; c < 8; ++c)
        {
            if (!isSquareEmpty(r, c) &&
                board[r][c]->getColour() == colour &&
                dynamic_cast<King*>(board[r][c]) != nullptr)
            {
                kingRow = r;
                kingColumn = c;
                return true;
            }
        }
    }

    return false;
}


// Check whether a move follows the movement and board rules.
bool ChessGame::isValidMove(int initialRow, int initialColumn,
                            int finalRow, int finalColumn, Colour colour) const
{
    if (isSquareEmpty(initialRow, initialColumn))
        return false;

    Piece* movingPiece = board[initialRow][initialColumn];

    if (movingPiece->getColour() != colour)
        return false;

    // A piece cannot capture another piece of its own colour.
    if (!isSquareEmpty(finalRow, finalColumn) &&
        !isOpponentPiece(finalRow, finalColumn, colour))
        return false;

    // Capturing the opponent's King is not allowed.
    if (!isSquareEmpty(finalRow, finalColumn) &&
        dynamic_cast<King*>(board[finalRow][finalColumn]) != nullptr)
        return false;

    // Pawns move and capture differently, so they need to know which this is.
    bool isAttackingMovement = isOpponentPiece(finalRow, finalColumn, colour);

    if (!movingPiece->validateMove(initialRow, initialColumn,
                                   finalRow, finalColumn,
                                   isAttackingMovement))
        return false;

    if (movingPiece->requiresClearPath() &&
        !isPathClear(initialRow, initialColumn, finalRow, finalColumn))
        return false;

    return true;
}


// Check whether the King of the given colour is under attack.
bool ChessGame::isInCheck(Colour colour) const
{
    int kingRow = -1;
    int kingColumn = -1;

    if (!findKing(colour, kingRow, kingColumn))
        return false;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            Piece* attackingPiece = board[i][j];

            if (attackingPiece == nullptr ||
                !isOpponentPiece(i, j, colour))
                continue;

            // Passing true makes Pawns use their diagonal attack rule.
            if (!attackingPiece->validateMove(i, j, kingRow, kingColumn, true))
                continue;

            if (attackingPiece->requiresClearPath() &&
                !isPathClear(i, j, kingRow, kingColumn))
                continue;

            return true;
        }
    }

    return false;
}


// Temporarily perform a move to check whether it leaves the King safe.
bool ChessGame::doesMoveKeepKingSafe(int initialRow, int initialColumn,
                                     int finalRow, int finalColumn, Colour colour)
{
    Piece* movingPiece = board[initialRow][initialColumn];
    Piece* capturedPiece = board[finalRow][finalColumn];

    board[initialRow][initialColumn] = nullptr;
    board[finalRow][finalColumn] = movingPiece;

    bool kingIsSafe = !isInCheck(colour);

    // Restore the board; the captured piece is not deleted here.
    board[initialRow][initialColumn] = movingPiece;
    board[finalRow][finalColumn] = capturedPiece;

    return kingIsSafe;
}


// Check whether the given colour has at least one legal move.
bool ChessGame::hasLegalMoves(Colour colour)
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (isSquareEmpty(i, j) || isOpponentPiece(i, j, colour))
                continue;

            for (int r = 0; r < 8; r++)
            {
                for (int c = 0; c < 8; c++)
                {
                    if (isValidMove(i, j, r, c, colour) &&
                        doesMoveKeepKingSafe(i, j, r, c, colour))
                    {
                        return true;
                    }
                }
            }
        }
    }

    // Castling needs no separate test: if it is legal, the King can also move
    // one square to the square it passes over, which the search above finds.
    return false;
}


// Check whether the given colour can castle on the selected side.
bool ChessGame::canCastle(Colour colour, bool kingSide)
{
    // Check the castling right loaded from the FEN or kept up to date by moves.
    bool hasRight;

    if (colour == Colour::White)
        hasRight = kingSide ? whiteKingSide : whiteQueenSide;
    else
        hasRight = kingSide ? blackKingSide : blackQueenSide;

    if (!hasRight)
        return false;

    // Original King and Rook positions, and the squares the King uses.
    int row = (colour == Colour::White) ? 0 : 7;
    int kingColumn = 4;
    int rookColumn = kingSide ? 7 : 0;
    int transitColumn = kingSide ? 5 : 3;
    int destinationColumn = kingSide ? 6 : 2;

    if (isSquareEmpty(row, kingColumn) || isSquareEmpty(row, rookColumn))
        return false;

    Piece* king = board[row][kingColumn];
    Piece* rook = board[row][rookColumn];

    // The King and Rook must be the player's own pieces.
    if (dynamic_cast<King*>(king) == nullptr ||
        dynamic_cast<Rook*>(rook) == nullptr ||
        king->getColour() != colour ||
        rook->getColour() != colour)
    {
        return false;
    }

    // All squares between the King and the Rook must be empty.
    if (!isPathClear(row, kingColumn, row, rookColumn))
        return false;

    // The King cannot castle out of, through or into check.
    // Moving the Rook cannot change which squares are attacked: an attack on the
    // King's final square along the back rank must also pass the transit square.
    return !isInCheck(colour) &&
           doesMoveKeepKingSafe(row, kingColumn, row, transitColumn, colour) &&
           doesMoveKeepKingSafe(row, kingColumn, row, destinationColumn, colour);
}


// Update castling rights for a move that has not yet been applied.
void ChessGame::updateCastlingRights(int initialRow, int initialColumn,
                                     int finalRow, int finalColumn)
{
    Piece* movingPiece = board[initialRow][initialColumn];

    // A King moving revokes both castling rights for its colour.
    if (dynamic_cast<King*>(movingPiece) != nullptr)
    {
        if (movingPiece->getColour() == Colour::White)
        {
            whiteKingSide = false;
            whiteQueenSide = false;
        }
        else
        {
            blackKingSide = false;
            blackQueenSide = false;
        }
    }

    // A move from or to a Rook's original square means that Rook has either
    // moved or been captured, so its castling right is revoked.
    auto involvesSquare = [&](int row, int column)
    {
        return (initialRow == row && initialColumn == column) ||
               (finalRow == row && finalColumn == column);
    };

    if (involvesSquare(0, 0))
        whiteQueenSide = false;

    if (involvesSquare(0, 7))
        whiteKingSide = false;

    if (involvesSquare(7, 0))
        blackQueenSide = false;

    if (involvesSquare(7, 7))
        blackKingSide = false;
}


// Evaluate and update the current game status.
void ChessGame::updateGameStatus()
{
    bool inCheck = isInCheck(activeColour);

    if (!hasLegalMoves(activeColour))
    {
        // With no legal move, the player is in checkmate if the King is
        // attacked and in stalemate otherwise.
        std::cout << colourPrinter(activeColour)
                  << (inCheck ? " is in checkmate" : " is in stalemate")
                  << std::endl;
        gameOver = true;
    }
    else if (inCheck)
    {
        std::cout << colourPrinter(activeColour)
                  << " is in check" << std::endl;
    }
}


// Validate and apply a move submitted by the player.
void ChessGame::submitMove(const char* source, const char* destination)
{
    if (gameOver)
    {
        std::cout << "The game is over!" << std::endl;
        return;
    }

    if (!isInsideBoard(source) || !isInsideBoard(destination))
    {
        std::cout << "Invalid position!" << std::endl;
        return;
    }

    // Convert chess coordinates into board array indices.
    int initialRow = source[1] - '1';
    int initialColumn = source[0] - 'A';
    int finalRow = destination[1] - '1';
    int finalColumn = destination[0] - 'A';

    if (isSquareEmpty(initialRow, initialColumn))
    {
        std::cout << "There is no piece at position "
                  << source << "!" << std::endl;
        return;
    }

    if (isOpponentPiece(initialRow, initialColumn, activeColour))
    {
        std::cout << "It is not "
                  << colourPrinter(board[initialRow][initialColumn]->getColour())
                  << "'s turn to move!" << std::endl;
        return;
    }

    Piece* movingPiece = board[initialRow][initialColumn];

    // Castling is the King moving two squares from its starting square.
    int homeRow = (activeColour == Colour::White) ? 0 : 7;

    bool isCastling = dynamic_cast<King*>(movingPiece) != nullptr &&
                      initialRow == homeRow &&
                      initialColumn == 4 &&
                      finalRow == homeRow &&
                      (finalColumn == 2 || finalColumn == 6);

    bool kingSide = (finalColumn == 6);

    // Castling has its own rules; every other move must follow the piece's
    // movement rules and leave the moving player's King safe.
    bool isLegal = isCastling
        ? canCastle(activeColour, kingSide)
        : isValidMove(initialRow, initialColumn,
                      finalRow, finalColumn, activeColour) &&
          doesMoveKeepKingSafe(initialRow, initialColumn,
                               finalRow, finalColumn, activeColour);

    if (!isLegal)
    {
        std::cout << colourPrinter(movingPiece->getColour())
                  << "'s " << movingPiece->getName()
                  << " cannot move to " << destination << "!" << std::endl;
        return;
    }

    // Save the destination piece in case it needs to be captured.
    Piece* capturedPiece = board[finalRow][finalColumn];

    // Update castling rights before the board changes.
    updateCastlingRights(initialRow, initialColumn, finalRow, finalColumn);

    board[initialRow][initialColumn] = nullptr;
    board[finalRow][finalColumn] = movingPiece;

    if (isCastling)
    {
        // The Rook jumps over the King to the square the King passed over.
        int rookInitialColumn = kingSide ? 7 : 0;
        int rookFinalColumn = kingSide ? 5 : 3;

        board[initialRow][rookFinalColumn] = board[initialRow][rookInitialColumn];
        board[initialRow][rookInitialColumn] = nullptr;

        std::cout << colourPrinter(activeColour)
                  << "'s King castles "
                  << (kingSide ? "kingside" : "queenside")
                  << "!" << std::endl;
    }
    else
    {
        std::cout << colourPrinter(activeColour) << "'s "
                  << movingPiece->getName() << " moves from "
                  << source << " to " << destination;

        if (capturedPiece != nullptr)
        {
            std::cout << " taking "
                      << colourPrinter(capturedPiece->getColour())
                      << "'s " << capturedPiece->getName();
        }

        std::cout << std::endl;
    }

    // The captured piece is no longer on the board, so release it.
    delete capturedPiece;

    activeColour = (activeColour == Colour::Black)
                       ? Colour::White : Colour::Black;

    updateGameStatus();
}


// Load a new board position from a FEN string.
void ChessGame::loadState(const std::string& fen)
{
    gameOver = false;

    // Delete all existing pieces.
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            delete board[i][j];
            board[i][j] = nullptr;
        }
    }

    // Extract the FEN fields.
    std::istringstream fenStream(fen);

    std::string piecePlacement;
    std::string activeColourString;
    std::string castlingString = "-";

    fenStream >> piecePlacement >> activeColourString;
    fenStream >> castlingString;

    // Set the active colour.
    activeColour = (activeColourString == "w")
                       ? Colour::White : Colour::Black;

    // Load castling rights from the FEN; "-" leaves them all revoked.
    whiteKingSide = false;
    whiteQueenSide = false;
    blackKingSide = false;
    blackQueenSide = false;

    for (char right : castlingString)
    {
        switch (right)
        {
            case 'K':
                whiteKingSide = true;
                break;

            case 'Q':
                whiteQueenSide = true;
                break;

            case 'k':
                blackKingSide = true;
                break;

            case 'q':
                blackQueenSide = true;
                break;
        }
    }

    // Populate the board from the piece placement field.
    // FEN lists rank 8 first, while board row 0 is rank 1.
    int row = 7;
    int column = 0;

    for (char symbol : piecePlacement)
    {
        if (symbol == '/')
        {
            row--;
            column = 0;
        }
        else if (std::isdigit(static_cast<unsigned char>(symbol)))
        {
            // Convert the digit character into its integer value.
            // For example, '3' becomes 3 empty squares.
            column += symbol - '0';
        }
        else
        {
            // FEN uses uppercase letters for White and lowercase for Black.
            // Convert to unsigned char before calling the cctype functions.
            // This avoids undefined behaviour for negative signed char values.
            Colour colour = std::isupper(static_cast<unsigned char>(symbol))
                                ? Colour::White : Colour::Black;

            // Convert the piece symbol to lowercase so that one switch
            // statement can handle both White and Black pieces.
            switch (std::tolower(static_cast<unsigned char>(symbol)))
            {
                case 'p':
                    board[row][column] = new Pawn(colour);
                    break;

                case 'n':
                    board[row][column] = new Knight(colour);
                    break;

                case 'b':
                    board[row][column] = new Bishop(colour);
                    break;

                case 'r':
                    board[row][column] = new Rook(colour);
                    break;

                case 'q':
                    board[row][column] = new Queen(colour);
                    break;

                case 'k':
                    board[row][column] = new King(colour);
                    break;
            }

            column++;
        }
    }

    std::cout << "A new board state is loaded!" << std::endl;

    updateGameStatus();
}
