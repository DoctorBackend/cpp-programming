
/**
 * @file ChessGame.h
 * @brief Declares the ChessGame class.
 */

#ifndef CHESSGAME_H
#define CHESSGAME_H

#include <string>
#include "pieces.h"

/**
 * @brief Manages the chessboard, game state, move validation and game flow.
 *
 * Maintains the board, tracks the active player, loads positions from FEN
 * strings, validates moves and determines check, checkmate and stalemate.
 * The game owns the dynamically allocated pieces on the board. Castling is
 * supported and is submitted as the King moving two squares
 * (for example, "E1" to "G1").
 */
class ChessGame
{
private:
    Colour activeColour;  // Colour of the player whose turn it is.
    Piece* board[8][8];   // Pieces on the board; empty squares hold nullptr.
    bool gameOver;        // Indicates whether the game has ended.

    bool whiteKingSide;   // True while White may still castle kingside.
    bool whiteQueenSide;  // True while White may still castle queenside.
    bool blackKingSide;   // True while Black may still castle kingside.
    bool blackQueenSide;  // True while Black may still castle queenside.

    /**
     * @brief Checks whether a board square is empty.
     *
     * @param row Row index of the square (0 to 7).
     * @param column Column index of the square (0 to 7).
     *
     * @pre row and column are valid board indices (0–7).
     *
     * @post The board remains unchanged.
     *
     * @return True if the square is empty; otherwise, false.
     */
    bool isSquareEmpty(int row, int column) const;

    /**
     * @brief Checks whether a square coordinate is within the chessboard.
     *
     * @param position Two-character square coordinate (for example, "E2").
     *
     * @pre position is either nullptr or points to a null-terminated
     *      C-style string.
     *
     * @post The board and game state remain unchanged.
     *
     * @return True if the coordinate represents a valid square from A1 to H8;
     *         otherwise, false.
     */
    bool isInsideBoard(const char* position) const;

    /**
     * @brief Checks whether a square contains an opponent's piece.
     *
     * @param row Row index of the square (0 to 7).
     * @param column Column index of the square (0 to 7).
     * @param colour Colour of the player whose opponent is being checked.
     *
     * @pre row and column are valid board indices (0–7).
     *
     * @post The board remains unchanged.
     *
     * @return True if the square contains a piece of the opposite colour;
     *         otherwise, false.
     */
    bool isOpponentPiece(int row, int column, Colour colour) const;

    /**
     * @brief Checks whether all squares between two positions are empty.
     *
     * The starting and destination squares are excluded from the check.
     *
     * @param initialRow Starting row index (0 to 7).
     * @param initialColumn Starting column index (0 to 7).
     * @param finalRow Destination row index (0 to 7).
     * @param finalColumn Destination column index (0 to 7).
     *
     * @pre All coordinates are valid board indices (0–7).
     * @pre The starting and destination positions are different.
     * @pre The starting and destination positions form a horizontal,
     *      vertical or diagonal path.
     * 
     * @post The board remains unchanged.
     * @return True if no pieces block the path; otherwise, false.
     */
    bool isPathClear(int initialRow, int initialColumn,
                     int finalRow, int finalColumn) const;

    /**
     * @brief Checks whether the specified player's King is under attack.
     *
     * @param colour Colour of the King being checked.
     *
     * @pre colour is a valid Colour enumeration value.
     *
     * @post The board and game state remain unchanged.
     *
     * @return True if the King is in check; otherwise, false.
     */
    bool isInCheck(Colour colour) const;

    /**
     * @brief Finds the position of the King belonging to the specified colour.
     *
     * @param colour Colour of the King to find.
     * @param kingRow Reference in which to store the King's row index.
     * @param kingColumn Reference in which to store the King's column index.
     *
     * @pre colour is a valid Colour enumeration value.
     *
     * @post If the King is found, kingRow and kingColumn contain its
     *       board coordinates. Otherwise, both references remain unchanged.
     * @post The board remains unchanged.
     *
     * @return True if the King is found; otherwise, false.
     */
    bool findKing(Colour colour, int& kingRow, int& kingColumn) const;

    /**
     * @brief Checks whether the specified player has at least one legal move.
     *
     * Castling is not tested separately: whenever castling is legal, the King
     * can also make an ordinary move to the square it would pass over.
     *
     * @param colour Colour of the player whose moves are being checked.
     *
     * @pre colour is a valid Colour enumeration value.
     * @pre The board contains a valid chess position.
     *
     * @post The original board position is restored after testing moves.
     *
     * @return True if at least one legal move exists; otherwise, false.
     */
    bool hasLegalMoves(Colour colour);

    /**
     * @brief Validates a move according to the piece's movement and board rules.
     *
     * Does not check whether the move leaves the player's own King in check
     * and does not handle castling.
     *
     * @param initialRow Starting row index (0 to 7).
     * @param initialColumn Starting column index (0 to 7).
     * @param finalRow Destination row index (0 to 7).
     * @param finalColumn Destination column index (0 to 7).
     * @param colour Colour of the player making the move.
     *
     * @pre All coordinates are valid board indices (0–7).
     * @pre colour is a valid Colour enumeration value.
     *
     * @post The board and game state remain unchanged.
     *
     * @return True if the move follows the piece's movement rules and
     *         applicable board restrictions; otherwise, false.
     */
    bool isValidMove(int initialRow, int initialColumn,
                     int finalRow, int finalColumn, Colour colour) const;

    /**
     * @brief Evaluates and updates the current game status.
     *
     * Prints a message if the active player is in check, checkmate or
     * stalemate, and sets gameOver to true if the game has ended.
     *
     * @pre activeColour contains a valid Colour value.
     * @pre The board represents a valid chess position.
     *
     * @post If the active player has no legal moves, gameOver is set to true.
     *      Otherwise, the previous value of gameOver is retained.
     * @post The board position and activeColour remain unchanged.
     */
    void updateGameStatus();

    /**
     * @brief Temporarily performs a move to check whether the player's King remains safe.
     *
     * Restores the original board position after checking the move.
     *
     * @param initialRow Starting row index (0 to 7).
     * @param initialColumn Starting column index (0 to 7).
     * @param finalRow Destination row index (0 to 7).
     * @param finalColumn Destination column index (0 to 7).
     * @param colour Colour of the player whose King must remain safe.
     *
     * @pre All coordinates are valid board indices (0–7).
     * @pre The starting square contains a piece.
     * @pre colour is a valid Colour enumeration value.
     * @pre The destination square is either empty or contains a piece.
     *
     * @post The original board position is restored, including the captured
     *       piece, which is not deleted.
     *
     * @return True if the move leaves the player's King safe;
     *         otherwise, false.
     */
    bool doesMoveKeepKingSafe(int initialRow, int initialColumn,
                              int finalRow, int finalColumn, Colour colour);

    /**
     * @brief Checks whether the specified player can castle.
     *
     * Castling is legal if the player still has the castling right, the King
     * and Rook are on their starting squares, the squares between them are
     * empty, and the King is not in check and does not pass through or land
     * on an attacked square.
     *
     * @param colour Colour of the player attempting to castle.
     * @param kingSide True for kingside castling; false for queenside.
     *
     * @pre colour is a valid Colour enumeration value.
     * @pre The board represents the current chess position.
     *
     * @post The board, activeColour and castling rights remain unchanged.
     *
     * @return True if castling is legal; otherwise, false.
     */
    bool canCastle(Colour colour, bool kingSide);

    /**
     * @brief Updates castling rights for a move that is about to be applied.
     *
     * A King move revokes both rights of its colour. A move from or to a
     * Rook's starting square revokes that Rook's right, because the Rook has
     * either moved or been captured.
     *
     * @param initialRow Starting row of the moving piece.
     * @param initialColumn Starting column of the moving piece.
     * @param finalRow Destination row of the moving piece.
     * @param finalColumn Destination column of the moving piece.
     *
     * @pre All coordinates are valid board indices (0–7).
     * @pre The starting square contains the moving piece.
     * @pre The move has not yet been applied to the board.
     *
     * @post Relevant castling rights are revoked when the King or a Rook
     *       moves, or when a Rook is captured on its original square.
     * @post The board position remains unchanged.
     */
    void updateCastlingRights(int initialRow, int initialColumn,
                              int finalRow, int finalColumn);

public:
    /**
     * @brief Constructs a ChessGame object.
     *
     * Initialises an empty board with White to move and no castling rights.
     *
     * @post Every board square contains nullptr.
     * @post activeColour is Colour::White.
     * @post gameOver is false.
     * @post All castling rights are false.
     */
    ChessGame();

    /**
     * @brief Destroys the ChessGame object.
     *
     * Releases all dynamically allocated chess pieces stored on the board.
     *
     * @post All dynamically allocated pieces owned by the board are deleted.
     */
    ~ChessGame();

    /**
     * @brief Prevents copy construction of ChessGame objects.
     *
     * Copying is disabled to prevent multiple objects from owning
     * and deleting the same dynamically allocated pieces.
     */
    ChessGame(const ChessGame&) = delete;

    /**
     * @brief Prevents copy assignment of ChessGame objects.
     *
     * Copy assignment is disabled to prevent shared ownership of
     * dynamically allocated pieces.
     */
    ChessGame& operator=(const ChessGame&) = delete;

    /**
     * @brief Loads a game position from a FEN string.
     *
     * Deletes the existing pieces, then sets up the chessboard according to
     * the piece placement field, active colour and optional castling rights,
     * and reports the status of the new position.
     *
     * @param fen FEN string containing the piece placement and active colour
     *            fields, with an optional castling rights field.
     *
     * @pre fen contains a valid FEN piece placement field and a valid
     *      active colour field ("w" or "b").
     * @pre The piece placement describes exactly eight valid chessboard ranks
     *      with valid piece symbols and square counts.
     * @pre If supplied, the castling field contains valid castling symbols
     *      or "-".
     *
     * @post The previous board pieces are deleted.
     * @post The board is populated according to the FEN piece placement.
     * @post activeColour is set according to the FEN active colour field.
     * @post Castling rights are set according to the FEN castling field,
     *       or revoked if the field is absent.
     * @post gameOver is reset to false before the new position is evaluated.
     *       It may become true if the loaded position is checkmate or stalemate.
     */
    void loadState(const std::string& fen);

    /**
     * @brief Validates and applies a move between two chessboard squares.
     *
     * Checks the move against the game rules and updates the game state
     * if the move is valid. Prints a message describing the move, or the
     * reason it was rejected. Castling is submitted as the King's
     * two-square move, and the Rook is moved automatically.
     *
     * @param source Source square coordinate (for example, "D2").
     * @param destination Destination square coordinate (for example, "D4").
     *
     * @pre source and destination are either nullptr or point to
     *      null-terminated C-style strings.
     * @pre Valid square coordinates must consist of exactly two characters:
     *      a file from A to H and a rank from 1 to 8.
     *
     * @post If the move is invalid, the board, activeColour and castling
     *       rights remain unchanged.
     * @post If the move is valid, the moving piece is transferred to the
     *       destination square and any captured piece is deleted.
     * @post After a valid move, activeColour changes to the other player.
     * @post Castling rights are updated when applicable.
     * @post The game status is evaluated after a valid move.
     */
    void submitMove(const char* source, const char* destination);
};

#endif
