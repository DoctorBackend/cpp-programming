
/**
 * @file pieces.h
 * @brief Declares the chess piece hierarchy and movement interfaces.
 */

#ifndef PIECE_H
#define PIECE_H

/**
 * @brief Represents the two sides in a chess game.
 */
enum class Colour
{
    White,
    Black
};

/**
 * @brief Returns the name of the specified colour.
 *
 * @param colour The colour whose name is required.
 *
 * @return The name of the colour as a C-style string.
 */
const char* colourPrinter(Colour colour);



/**
 * @brief Abstract base class for all chess pieces.
 *
 * Stores the colour shared by all chess pieces and defines the common
 * polymorphic interface for movement validation and path requirements.
 */
class Piece
{
protected:
    Colour colour;  // Colour of the piece.

public:
    /**
     * @brief Constructs a piece with the specified colour.
     *
     * @param colour The colour of the piece.
     *
     * @post The piece is initialised with the specified colour.
     */
    Piece(Colour colour);

    /**
    * @brief Provides a virtual destructor for safe polymorphic destruction.
    *
    * Ensures that derived chess pieces are properly destroyed when deleted
    * through a pointer to the base Piece class.
    */
    virtual ~Piece() = default;

    /**
     * @brief Returns the colour of the piece.
     *
     * @return The colour of the piece.
     */
    Colour getColour() const;

    /**
     * @brief Returns the name of the piece.
     *
     * @return The name of the piece as a C-style string.
     */
    virtual const char* getName() const = 0;

    /**
     * @brief Checks whether the piece follows its movement rules.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement follows the piece's movement rules;
     *         otherwise, false.
     */
    virtual bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn) const = 0;

    /**
     * @brief Checks whether the piece can move or attack the specified destination.
     *
     * The default implementation delegates to the four-parameter overload.
     * Derived classes can override this method when attacking movements
     * require different validation rules.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     * @param isAttacking True when validating an attacking movement;
     *                    otherwise, false.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement is valid; otherwise, false.
     */
    virtual bool validateMove(int initialRow, int initialColumn,  int finalRow, int finalColumn,  bool isAttacking) const
    {
        return validateMove(initialRow, initialColumn, finalRow, finalColumn);
    }

    /**
     * @brief Checks whether the piece requires an unobstructed path.
     *
     * @return True if the intermediate squares must be clear;
     *         otherwise, false.
     */
    virtual bool requiresClearPath() const = 0;
};




/**
 * @brief Represents a knight chess piece.
 */
class Knight : public Piece
{
public:

    using Piece::validateMove; // Make the base class overloads visible to prevent name hiding.

    /**
     * @brief Constructs a knight of the specified colour.
     *
     * @param colour The colour of the side owning the piece.
     *
     * @post The knight is initialised with the specified colour.
     */
    Knight(Colour colour);

    /**
     * @brief Checks whether the knight requires a clear path.
     *
     * @return False because knights can jump over other pieces.
     */
    bool requiresClearPath() const override;

    /**
     * @brief Validates the knight's movement.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement follows the knight's L-shaped movement rule;
     *         otherwise, false.
     */
    bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn) const override;

    /**
     * @brief Returns the name of the piece.
     *
     * @return "Knight".
     */
    const char* getName() const override;
};




/**
 * @brief Represents a rook chess piece.
 */
class Rook : public Piece
{
public:
    using Piece::validateMove; // Make the base class overloads visible to prevent name hiding.

    /**
     * @brief Constructs a rook of the specified colour.
     *
     * @param colour The colour of the side owning the piece.
     *
     * @post The rook is initialised with the specified colour.
     */
    Rook(Colour colour);

    /**
     * @brief Checks whether the rook requires a clear path.
     *
     * @return True because rooks cannot jump over other pieces.
     */
    bool requiresClearPath() const override;

    /**
     * @brief Validates the rook's movement.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement is horizontal or vertical;
     *         otherwise, false.
     */
    bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn) const override;

    /**
     * @brief Returns the name of the piece.
     *
     * @return "Rook".
     */
    const char* getName() const override;
};

/**
 * @brief Represents a bishop chess piece.
 */
class Bishop : public Piece
{
public:
    using Piece::validateMove;// Make the base class overloads visible to prevent name hiding.

    /**
     * @brief Constructs a bishop of the specified colour.
     *
     * @param colour The colour of the side owning the piece.
     *
     * @post The bishop is initialised with the specified colour.
     */
    Bishop(Colour colour);

    /**
     * @brief Checks whether the bishop requires a clear path.
     *
     * @return True because bishops cannot jump over other pieces.
     */
    bool requiresClearPath() const override;

    /**
     * @brief Validates the bishop's movement.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement is diagonal; otherwise, false.
     */
    bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn) const override;

    /**
     * @brief Returns the name of the piece.
     *
     * @return "Bishop".
     */
    const char* getName() const override;
};

/**
 * @brief Represents a queen chess piece.
 */
class Queen : public Piece
{
public:
    using Piece::validateMove; // Make the base class overloads visible to prevent name hiding.

    /**
     * @brief Constructs a queen of the specified colour.
     *
     * @param colour The colour of the side owning the piece.
     *
     * @post The queen is initialised with the specified colour.
     */
    Queen(Colour colour);

    /**
     * @brief Checks whether the queen requires a clear path.
     *
     * @return True because queens cannot jump over other pieces.
     */
    bool requiresClearPath() const override;

    /**
     * @brief Validates the queen's movement.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement is horizontal, vertical or diagonal;
     *         otherwise, false.
     */
    bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn) const override;

    /**
     * @brief Returns the name of the piece.
     *
     * @return "Queen".
     */
    const char* getName() const override;
};

/**
 * @brief Represents a king chess piece.
 */
class King : public Piece
{
public:
    using Piece::validateMove;// Make the base class overloads visible to prevent name hiding.

    /**
     * @brief Constructs a king of the specified colour.
     *
     * @param colour The colour of the side owning the piece.
     *
     * @post The king is initialised with the specified colour.
     */
    King(Colour colour);

    /**
     * @brief Checks whether the king requires a clear path.
     *
     * @return False because the king moves only one square at a time.
     */
    bool requiresClearPath() const override;

    /**
     * @brief Validates the king's movement.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the king moves one square in any direction;
     *         otherwise, false.
     */
    bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn) const override;

    /**
     * @brief Returns the name of the piece.
     *
     * @return "King".
     */
    const char* getName() const override;
};

/**
 * @brief Represents a pawn chess piece.
 */
class Pawn : public Piece
{
public:
    /**
     * @brief Constructs a pawn of the specified colour.
     *
     * @param colour The colour of the side owning the piece.
     *
     * @post The pawn is initialised with the specified colour.
     */
    Pawn(Colour colour);

    /**
     * @brief Checks whether the pawn requires a clear path.
     *
     * @return True so that the intermediate square of a two-square move
     *         is checked.
     */
    bool requiresClearPath() const override;

    /**
     * @brief Validates the pawn's ordinary forward movement.
     *
     * This overload does not validate diagonal attacks. It is used for
     * non-attacking pawn movements.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement follows the pawn's forward movement rules;
     *         otherwise, false.
     */
    bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn) const override;

    /**
     * @brief Validates the pawn's movement according to whether it is attacking.
     *
     * When isAttacking is true, diagonal pawn attacks are checked.
     * Otherwise, ordinary forward movement is checked.
     *
     * @param initialRow The starting row.
     * @param initialColumn The starting column.
     * @param finalRow The destination row.
     * @param finalColumn The destination column.
     * @param isAttacking True when checking an attacking movement;
     *                    otherwise, false.
     *
     * @pre All coordinates are valid board indices (0–7).
     *
     * @return True if the movement follows the applicable pawn movement
     *         rules; otherwise, false.
     */
    bool validateMove(int initialRow, int initialColumn, int finalRow, int finalColumn, bool isAttacking) const override;

    /**
     * @brief Returns the name of the piece.
     *
     * @return "Pawn".
     */
    const char* getName() const override;
};

#endif
