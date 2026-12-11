#ifndef PHYSICS_HH
#define PHYSICS_HH 1

#include "types.hh"
#include "math.hh"
#include "global.hh"

void Update(PhysicsObject_t *pho);

void Pull(PhysicsObject_t *pho, Vector2f_t fix_v, float force);
void SpringPull(PhysicsObject_t *pho, Vector2f_t fix_v, float k, float max_distance);

#endif // PHYSICS_HH