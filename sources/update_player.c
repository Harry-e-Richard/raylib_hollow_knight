#include "raylib.h"
#include "env_item.h"
#include "player.h"
#include "config.h"

bool has_hit_obstacle(Env_Item *ei, Vector2 *pos, float delta, float speed)
{
    return (ei->blocking &&
            ei->rect.x <= pos->x &&
            ei->rect.x + ei->rect.width >= pos->x &&
            ei->rect.y >= pos->y &&
            ei->rect.y <= pos->y + speed * delta);
}

void update_player(Player *player, Env_Item *envItems, int envItemsLength, float delta)
{
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        player->position.x -= PLAYER_HOR_SPD * delta;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        player->position.x += PLAYER_HOR_SPD * delta;
    if (IsKeyDown(KEY_SPACE) && player->canJump)
    {
        player->speed = -PLAYER_JUMP_SPD;
        player->canJump = false;
    }

    bool hit_obstacle = false;
    for (int i = 0; i < envItemsLength; i++)
    {
        Env_Item *ei = envItems + i;
        Vector2 *pos = &(player->position);
        if (has_hit_obstacle(ei, pos, delta, player->speed))
        {
            hit_obstacle = true;
            player->speed = 0.0f;
            pos->y = ei->rect.y;
            break;
        }
    }

    if (!hit_obstacle)
    {
        player->position.y += player->speed * delta;
        player->speed += G * delta;
        player->canJump = false;
    }
    else
        player->canJump = true;
}

