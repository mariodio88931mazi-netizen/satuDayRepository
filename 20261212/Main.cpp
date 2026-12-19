#include "DxLib.h"
#include "Game.h"
#include "GameDefine.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    ChangeWindowMode(TRUE);
    SetGraphMode(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT, 32);

    if (DxLib_Init() == -1)
        return -1;

    SetDrawScreen(DX_SCREEN_BACK);

    Game game;
    game.Initialize();

    // 実時間を蓄積し、一定間隔（60Hz）でゲームを更新する
    int previousTime = GetNowCount();
    float accumulator = 0.0f;

    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        int currentTime = GetNowCount();
        float frameTime = (currentTime - previousTime) / 1000.0f;
        previousTime = currentTime;

        // ブレークポイント復帰などで時間が飛びすぎないように制限する
        if (frameTime > 0.25f)
            frameTime = 0.25f;

        accumulator += frameTime;

        while (accumulator >= Config::FIXED_DELTA_TIME)
        {
            game.Update(Config::FIXED_DELTA_TIME);
            accumulator -= Config::FIXED_DELTA_TIME;
        }

        ClearDrawScreen();
        game.Draw();
        ScreenFlip();
    }

    DxLib_End();
    return 0;
}
