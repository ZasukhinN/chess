#pragma once
#include "oxygine-framework.h"
#include "chess_logic.h"

using namespace oxygine;

DECLARE_SMART(Game, spGame)

class Game : public Actor {
public:
    Game();
    ~Game();
    void init();

protected:
    void doUpdate(const UpdateState& us);

private:
    void onTouchEvent(Event* event);
    void updateBoard();
    void animateMove(spSprite piece, const Pos& to);
    void animateCapture(spSprite piece);

    Pos screenToBoard(const Vector2& pos);
    Vector2 boardToScreen(const Pos& pos);

    ChessLogic _logic;
    spSprite _pieces[8][8];
    spSprite _selectedPiece;
    Pos _selectedPos;
    bool _isMoving;
    unsigned int _moveStartTime;

    const int CELL_SIZE = 64;
    const int OFFSET_X = 100;
    const int OFFSET_Y = 100;
};
