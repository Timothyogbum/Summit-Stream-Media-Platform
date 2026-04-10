#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include <fstream>
#include "Talk.h"

using namespace std;

class Player {
		
	public:
		virtual void play(const Talk&, ostream&) const = 0;
		virtual ~Player(){}
	
};

class AudioPlayer: virtual public Player{
	public:
		virtual void play(const Talk& m, ostream& ost) const;

};

class VideoPlayer: virtual public AudioPlayer{
	public:
		virtual void play(const Talk& m, ostream& ost) const;

};



#endif