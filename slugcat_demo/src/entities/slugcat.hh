#ifndef SLUGCAT_HH
#define SLUGCAT_HH 1

#include "../core/math.hh"
#include "../core/physics.hh"

#include "../core/global.hh"
#include "../core/draw.hh"

#include "../tools/asset_loader.hh"
#include "../tools/input.hh"

void Initialize(Slugcat_t *slugcat);

void Update(Slugcat_t *slugcat);
void Draw(Slugcat_t *slugcat);


#endif // SLUGCAT_HH