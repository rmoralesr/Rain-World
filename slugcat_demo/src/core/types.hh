#ifndef TYPES_HH
#define TYPES_HH 1

#include <stdio.h>

enum kUpdateID{
	kUpdateID_StartRound,
    kUpdateID_NextRound,
	kUpdateID_StartToPlay,
	kUpdateID_GameOver,

	kUpdateID_ShroomRegen,
	kUpdateID_BugsInit,
	kUpdateID_SpiderGen,
	kUpdateID_SpiderDir,
};

struct QueuedUpdate{
	bool active = false;
	kUpdateID id;
	long long int queued_tick;
};

struct Vector2_t{
    int x, y;
};
struct Vector2f_t{
    float x, y;
};

struct Rect_t{
    Vector2_t position, size;
};

struct Color_t{
    unsigned char r, g, b, a;
};

struct PhysicsObject_t{
    Vector2f_t position = {0,0}, accel = {0,0}, velocity = {0,0};
    float radius;
};

const int kMaxISpriteData = 500;
struct ISprite_t{
    Vector2_t size;
    unsigned char data[kMaxISpriteData];
};
const int kFontDepth = 40;
struct Font_t{
    Vector2_t char_size;
    int spacing = 1;
    ISprite_t sprites[kFontDepth] = {0};
};


struct Slugcat_t{
    Vector2f_t anchor;
    PhysicsObject_t body, hips;  
    PhysicsObject_t tail[4];
};


#endif // TYPES_HH