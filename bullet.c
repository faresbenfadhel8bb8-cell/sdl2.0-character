#include "header.h"

void setPlayerState(Joueur *J, PlayerState state);

void tirerBullet(Bullet bullets[], int size, Joueur *shooter, int owner, Uint32 now)
{
    if (!shooter->alive || !shooter->visible || now - shooter->lastShotTime < FIRE_COOLDOWN) return;
    shooter->lastShotTime = now;
    setPlayerState(shooter, STATE_FIRE);

    for (int i = 0; i < size; i++)
    {
        if (!bullets[i].active)
        {
            bullets[i].active = 1;
            bullets[i].owner = owner;
            bullets[i].direction = shooter->facing;
            bullets[i].rect = (SDL_Rect){0, shooter->posScreen.y + shooter->posScreen.h / 2, BULLET_W, BULLET_H};
            bullets[i].rect.x = (shooter->facing == FACE_RIGHT) ? (shooter->posScreen.x + shooter->posScreen.w - 5) : (shooter->posScreen.x - BULLET_W + 5);
            return;
        }
    }
}

void gererBullets(SDL_Renderer *renderer, Bullet bullets[], int size, Joueur *J1, Joueur *J2, SDL_Rect camera, int doUpdate)
{
    SDL_SetRenderDrawColor(renderer, 255, 220, 50, 255);
    for (int i = 0; i < size; i++)
    {
        if (!bullets[i].active) continue;

        if (doUpdate)
        {
            bullets[i].rect.x += (bullets[i].direction == FACE_RIGHT) ? BULLET_SPEED : -BULLET_SPEED;
            if (bullets[i].rect.x > SCREEN_W || bullets[i].rect.x + bullets[i].rect.w < 0) { bullets[i].active = 0; continue; }

            Joueur *target = (bullets[i].owner == 1) ? J2 : J1;
            Joueur *shooter = (bullets[i].owner == 1) ? J1 : J2;

            if (target->alive && target->visible && SDL_HasIntersection(&bullets[i].rect, &target->posScreen))
            {
                bullets[i].active = 0;
                if (--target->vies <= 0)
                {
                    target->vies = 0; target->alive = 0;
                    setPlayerState(target, STATE_DIE);
                    shooter->score += 100;
                }
                continue;
            }
        }

        SDL_Rect dr = {bullets[i].rect.x - camera.x, bullets[i].rect.y - camera.y, bullets[i].rect.w, bullets[i].rect.h};
        SDL_RenderFillRect(renderer, &dr);
        SDL_Rect fl = { (bullets[i].direction == FACE_RIGHT) ? (dr.x + dr.w) : (dr.x - 4), dr.y - 2, 4, 10 };
        SDL_RenderFillRect(renderer, &fl);
    }
}
