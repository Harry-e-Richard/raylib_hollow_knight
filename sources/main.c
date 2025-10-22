#include "raylib.h"
#include "player.h"
#include "env_item.h"
#include "config.h"
#include "update_player.h"
#include "update_camera_center.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
  // Initialization
  //--------------------------------------------------------------------------------------
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, NAME);

  Player player = {0};
  player.position = (Vector2){400, 280};
  player.speed = 0;
  player.canJump = false;

  Env_Item env_items[] = {
      {{0, 400, 1000, 200}, 1, GRAY},
      {{300, 200, 400, 10}, 1, GRAY},
      {{250, 300, 100, 10}, 1, GRAY},
      {{650, 300, 100, 10}, 1, GRAY}};

  int env_items_length = sizeof(env_items) / sizeof(env_items[0]);

  Camera2D camera = {0};
  camera.target = player.position;
  camera.offset = (Vector2){SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
  camera.rotation = 0.0f;
  camera.zoom = 1.0f;

  SetTargetFPS(60);
  //--------------------------------------------------------------------------------------

  // Main game loop
  while (!WindowShouldClose())
  {
    // Update
    //----------------------------------------------------------------------------------
    float delta_time = GetFrameTime();

    update_player(&player, env_items, env_items_length, delta_time);
    update_camera_center(&camera, &player, SCREEN_WIDTH, SCREEN_HEIGHT);
    //----------------------------------------------------------------------------------

    // Draw
    //----------------------------------------------------------------------------------
    BeginDrawing();
    ClearBackground(LIGHTGRAY);
    BeginMode2D(camera);

    for (int i = 0; i < env_items_length; i++)
      DrawRectangleRec(env_items[i].rect, env_items[i].color);

    Rectangle player_rect = {player.position.x - 20, player.position.y - 40, 40.0f, 40.0f};
    DrawRectangleRec(player_rect, RED);

    EndMode2D();
    EndDrawing();
    //----------------------------------------------------------------------------------
  }

  // De-Initialization
  //--------------------------------------------------------------------------------------
  CloseWindow(); // Close window and OpenGL context
  //--------------------------------------------------------------------------------------

  return 0;
}