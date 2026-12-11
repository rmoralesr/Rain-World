#ifndef UPDATE_HH
#define UPDATE_HH 1

#include "../tools/input.hh"
#include "../tools/asset_loader.hh"

#include "../entities/text.hh"
#include "../entities/slugcat.hh"

const unsigned int kUpdateQueueCapacity = 10;
extern QueuedUpdate g_update_queue[kUpdateQueueCapacity];

void QueueUpdate(kUpdateID id, long long int tick);
void ClearQueuedUpdates();
void EraseQueuedUpdate(kUpdateID id);
bool IsQueued(kUpdateID id);

void ExecuteQueuedUpdates();
void GameUpdate();

#endif // UPDATE_HH