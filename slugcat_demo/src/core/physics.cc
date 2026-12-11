#include "physics.hh"

void Update(PhysicsObject_t *pho){
    pho->velocity = Sum(pho->velocity, pho->accel);
    if (pho->position.y + pho->velocity.y + pho->radius > kFloorY) pho->velocity.y = kFloorY - pho->position.y - pho->radius;
    pho->position = Sum(pho->position, pho->velocity);
}

void Pull(PhysicsObject_t *pho, Vector2f_t fix_v, float force){
    Vector2f_t delta = Sub(fix_v, pho->position);
    pho->velocity = Mult( Normalized(delta), Min(force, Length(delta)));
}

void SpringPull(PhysicsObject_t *pho, Vector2f_t fix_v, float k, float max_distance){
    if (Length(Sub(fix_v, pho->position)) > max_distance) pho->position = Sum(fix_v, Mult(Normalized(Sub(pho->position, fix_v)), max_distance) );
    Pull(pho, fix_v, k*Length(Sub(fix_v, pho->position)));
}
