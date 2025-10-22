//
// Created by richa on 22/10/2025.
//

#ifndef MY_RAYLIB_GAME_UPDATE_PLAYER_H
#define MY_RAYLIB_GAME_UPDATE_PLAYER_H

bool has_hit_obstacle(Env_Item *ei, Vector2 *pos, float delta, float speed);
void update_player(Player *player, Env_Item *envItems, int envItemsLength, float delta);
#endif //MY_RAYLIB_GAME_UPDATE_PLAYER_H