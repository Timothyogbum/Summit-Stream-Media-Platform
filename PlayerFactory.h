#ifndef PLAYERFACTORY_H
#define PLAYERFACTORY_H

#include "Player.h"

using namespace std;

class PlayerFactory {
		
	public:
		Player* createPlayer(const string& type) const{
			if (type == "audio"){
				return new AudioPlayer();
			}else if (type == "video"){
				return new VideoPlayer();
			}
			return nullptr;
		}
	
};

#endif