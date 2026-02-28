#include "oxygine-framework.h"
#include "game.h"

using namespace oxygine;

int main(int argc, char** argv) {
    ObjectBase::__startTracingLeaks();

    core::init_desc desc;
    desc.title = "Chess";
    desc.w = 800;
    desc.h = 700;

    core::init(&desc);

    Stage::instance = new Stage();
    Point size = core::getDisplaySize();
    getStage()->setSize(size);

    spGame game = new Game;
    game->attachTo(getStage());
    game->init();

    while (1) {
        bool done = core::update();
        getStage()->update();

        if (core::beginRendering()) {
            oxygine::Color clearColor(32, 32, 32, 255);
            Rect viewport(Point(0, 0), core::getDisplaySize());
            getStage()->render(clearColor, viewport);
            core::swapDisplayBuffers();
        }

        if (done) break;
    }

    game->detach();
    getStage()->detach();
    core::release();

    ObjectBase::dumpCreatedObjects();
    ObjectBase::__stopTracingLeaks();

    return 0;
}
