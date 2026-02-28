#pragma once

enum class Color { None, White, Black };

enum class PieceType { None, Pawn, Rook, Knight, Bishop, Queen, King };

struct Piece {
    PieceType type = PieceType::None;
    ::Color color = ::Color::None;
};

struct Pos {
    int x, y;
    bool operator==(const Pos& other) const { return x == other.x && y == other.y; }
    bool isValid() const { return x >= 0 && x < 8 && y >= 0 && y < 8; }
};

class ChessLogic {
public:
    ChessLogic();
    void reset();
    Piece getPiece(const Pos& pos) const;
    bool canMove(const Pos& from, const Pos& to) const;
    bool move(const Pos& from, const Pos& to);
    ::Color getCurrentTurn() const { return _currentTurn; }
    void switchTurn();

private:
    Piece _board[8][8];
    ::Color _currentTurn;
    bool isPathClear(const Pos& from, const Pos& to) const;
};
