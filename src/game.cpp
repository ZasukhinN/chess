#include "game.h"
#include <oxygine/actor/ColorRectSprite.h>
#include <oxygine/tween/Tween.h>

using namespace oxygine;

Game::Game() : _isMoving(false), _moveStartTime(0) {
    setSize(getStage()->getSize());
    _selectedPos = {-1, -1};

    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            _pieces[y][x] = nullptr;
}

Game::~Game() {}

void Game::init() {
    // Клетки доски
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            spColorRectSprite cell = new ColorRectSprite();
            bool isWhite = (x + y) % 2 == 0;
            unsigned char val = isWhite ? 240 : 120;
            cell->setColor(oxygine::Color(val, val, val));
            cell->setSize(CELL_SIZE, CELL_SIZE);
            cell->setPosition(OFFSET_X + x * CELL_SIZE, OFFSET_Y + y * CELL_SIZE);
            addChild(cell);
        }
    }

    updateBoard();
    addEventListener(TouchEvent::TOUCH_DOWN, CLOSURE(this, &Game::onTouchEvent));
}
void Game::doUpdate(const UpdateState& us) {
    if (_isMoving && _moveStartTime == 0) {
        _moveStartTime = us.time;
    }

    if (_isMoving && _moveStartTime > 0 && us.time - _moveStartTime >= 300) {
        _isMoving = false;
        _moveStartTime = 0;
    }
}

Pos Game::screenToBoard(const Vector2& pos) {
    int x = (int)((pos.x - OFFSET_X) / CELL_SIZE);
    int y = (int)((pos.y - OFFSET_Y) / CELL_SIZE);
    return {x, y};
}

Vector2 Game::boardToScreen(const Pos& pos) {
    return Vector2((float)(OFFSET_X + pos.x * CELL_SIZE), (float)(OFFSET_Y + pos.y * CELL_SIZE));
}

void Game::updateBoard() {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece p = _logic.getPiece({x, y});
            if (p.type != PieceType::None) {
                if (!_pieces[y][x]) {
                    spColorRectSprite s = new ColorRectSprite();
                    oxygine::Color c = (p.color == ::Color::White) ?
                                           oxygine::Color(50, 50, 200) : oxygine::Color(200, 50, 50);
                    s->setSize(CELL_SIZE - 10, CELL_SIZE - 10);
                    s->setColor(c);
                    s->setPosition(boardToScreen({x, y}) + Vector2(5, 5));
                    addChild(s);
                    _pieces[y][x] = s;
                }
            } else {
                if (_pieces[y][x]) {
                    _pieces[y][x]->detach();
                    _pieces[y][x] = nullptr;
                }
            }
        }
    }
}
void Game::onTouchEvent(Event* event) {
    if (_isMoving) return;

    TouchEvent* te = safeCast<TouchEvent*>(event);
    if (!te || te->type != TouchEvent::TOUCH_DOWN) return;

    Pos boardPos = screenToBoard(te->localPosition);
    if (!boardPos.isValid()) return;

    if (!_selectedPiece) {
        Piece p = _logic.getPiece(boardPos);
        if (p.type != PieceType::None && p.color == _logic.getCurrentTurn()) {
            _selectedPos = boardPos;
            _selectedPiece = _pieces[boardPos.y][boardPos.x];
            _selectedPiece->setColor(oxygine::Color(255, 255, 0));
        }
    } else {
        Piece origPiece = _logic.getPiece(_selectedPos);
        oxygine::Color origColor = (origPiece.color == ::Color::White) ?
                                       oxygine::Color(50, 50, 200) : oxygine::Color(200, 50, 50);
        _selectedPiece->setColor(origColor);

        if (boardPos == _selectedPos) {
            _selectedPiece = nullptr;
            _selectedPos = {-1, -1};
        } else {
            if (_logic.canMove(_selectedPos, boardPos)) {
                _isMoving = true;
                spSprite movingPiece = _selectedPiece;
                Pos from = _selectedPos;
                Pos to = boardPos;

                spSprite capturedPiece = _pieces[to.y][to.x];
                Piece targetPiece = _logic.getPiece(to);

                _logic.move(from, to);

                _pieces[to.y][to.x] = movingPiece;
                _pieces[from.y][from.x] = nullptr;

                if (capturedPiece && targetPiece.type != PieceType::None) {
                    animateCapture(capturedPiece);
                }

                animateMove(movingPiece, to);

                _selectedPiece = nullptr;
                _selectedPos = {-1, -1};
            } else {
                _selectedPiece = nullptr;
                _selectedPos = {-1, -1};
            }
        }
    }
}

void Game::animateMove(spSprite piece, const Pos& to) {
    piece->removeTweens();
    piece->addTween(Sprite::TweenPosition(boardToScreen(to) + Vector2(5, 5)), 300, 1, false);
}

void Game::animateCapture(spSprite piece) {
    piece->removeTweens();

    spTween tween = piece->addTween(Sprite::TweenAlpha(0), 300);

    tween->setDoneCallback([piece](Event*) {
        piece->detach();
    });
}
