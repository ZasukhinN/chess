#include "chess_logic.h"
#include <cmath>
#include <algorithm>

ChessLogic::ChessLogic() { reset(); }

void ChessLogic::reset() {
    _currentTurn = ::Color::White;
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            _board[y][x] = {PieceType::None, ::Color::None};

    PieceType backRow[] = {PieceType::Rook, PieceType::Knight, PieceType::Bishop,
                           PieceType::Queen, PieceType::King, PieceType::Bishop,
                           PieceType::Knight, PieceType::Rook};

    for (int i = 0; i < 8; ++i) {
        _board[0][i] = {backRow[i], ::Color::Black};
        _board[1][i] = {PieceType::Pawn, ::Color::Black};
        _board[6][i] = {PieceType::Pawn, ::Color::White};
        _board[7][i] = {backRow[i], ::Color::White};
    }
}

Piece ChessLogic::getPiece(const Pos& pos) const {
    if (!pos.isValid()) return {PieceType::None, ::Color::None};
    return _board[pos.y][pos.x];
}

bool ChessLogic::isPathClear(const Pos& from, const Pos& to) const {
    int dx = to.x - from.x;
    int dy = to.y - from.y;
    int steps = std::max(std::abs(dx), std::abs(dy));
    if (steps == 0) return false;

    int stepX = (dx == 0) ? 0 : dx / std::abs(dx);
    int stepY = (dy == 0) ? 0 : dy / std::abs(dy);

    Pos cur = from;
    for (int i = 1; i < steps; ++i) {
        cur.x += stepX;
        cur.y += stepY;
        if (_board[cur.y][cur.x].type != PieceType::None) return false;
    }
    return true;
}

bool ChessLogic::canMove(const Pos& from, const Pos& to) const {
    if (!from.isValid() || !to.isValid() || from == to) return false;

    Piece p = _board[from.y][from.x];
    Piece target = _board[to.y][to.x];

    if (p.type == PieceType::None) return false;
    if (target.color == p.color) return false;
    if (p.color != _currentTurn) return false;

    int dx = std::abs(to.x - from.x);
    int dy = std::abs(to.y - from.y);

    switch (p.type) {
    case PieceType::Pawn: {
        int dir = (p.color == ::Color::White) ? -1 : 1;
        int startRow = (p.color == ::Color::White) ? 6 : 1;
        if (dx == 0 && to.y == from.y + dir && target.type == PieceType::None) return true;
        if (dx == 0 && from.y == startRow && to.y == from.y + 2 * dir &&
            target.type == PieceType::None && _board[from.y + dir][from.x].type == PieceType::None) return true;
        if (dx == 1 && to.y == from.y + dir && target.type != PieceType::None) return true;
        return false;
    }
    case PieceType::Rook:
        if (dx != 0 && dy != 0) return false;
        return isPathClear(from, to);
    case PieceType::Bishop:
        if (dx != dy) return false;
        return isPathClear(from, to);
    case PieceType::Queen:
        if (dx != dy && (dx != 0 && dy != 0)) return false;
        return isPathClear(from, to);
    case PieceType::Knight:
        return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
    case PieceType::King:
        return dx <= 1 && dy <= 1;
    default:
        return false;
    }
}

bool ChessLogic::move(const Pos& from, const Pos& to) {
    if (!canMove(from, to)) return false;
    bool captured = (_board[to.y][to.x].type != PieceType::None);
    _board[to.y][to.x] = _board[from.y][from.x];
    _board[from.y][from.x] = {PieceType::None, ::Color::None};
    switchTurn();
    return captured;
}

void ChessLogic::switchTurn() {
    _currentTurn = (_currentTurn == ::Color::White) ? ::Color::Black : ::Color::White;
}
