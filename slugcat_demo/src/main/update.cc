#include "update.hh"

QueuedUpdate g_update_queue[kUpdateQueueCapacity] = {0};

void QueueUpdate(kUpdateID id, long long int tick){
    int n = 0;
    bool free_space = false;
    while(n < kUpdateQueueCapacity && !free_space){
        if (!g_update_queue[n].active) free_space = true;
        else n++;
    }
	if (free_space){
		g_update_queue[n].active = true;
		g_update_queue[n].id = id;
		g_update_queue[n].queued_tick = tick;
	} else {
        printf("UPDATE OVERFLOW!!! ID: %d\n", id);
    }
}

void ClearQueuedUpdates(){
	for (int i = 0; i < kUpdateQueueCapacity; i++){
		g_update_queue[i].active = false;
	}
}
void EraseQueuedUpdate(kUpdateID id){
	for (int i = 0; i < kUpdateQueueCapacity; i++){
		if (g_update_queue[i].id == id) g_update_queue[i].active = false;
	}
}

bool IsQueued(kUpdateID id) {
	for (int i = 0; i < kUpdateQueueCapacity; i++){
		if (g_update_queue[i].active && g_update_queue[i].id == id) return true;
	}
	return false;
}


void ExecuteQueuedUpdates(){
    for (int i = 0; i < kUpdateQueueCapacity; i++){
        if (g_update_queue[i].active && g_update_queue[i].queued_tick == g_tick){
            g_update_queue[i].active = false;
            switch(g_update_queue[i].id){
            }
        }
    }
}


void GameUpdate(){
    UpdateInput();

    if (g_input.pause) {
        if (g_game.paused){
            g_game.paused = false;
        } else {
            g_game.paused = true;
        }
    }

    if (!g_game.paused){

        g_tick++;

        Update(&g_game.slugcat);

        ExecuteQueuedUpdates();

    }
}











