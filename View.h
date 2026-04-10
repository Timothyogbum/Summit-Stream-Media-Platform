#ifndef VIEW_H
#define VIEW_H

#include <iostream>
#include <string>
#include <vector>
#include "Player.h"
#include "List.h"
#include "Talk.h"
#include "PlayerFactory.h"

using namespace std;

class View {
		
	public:
		//constructors
		View();
		~View();
		void menu(vector<string>&, int& choice);
		
		void printTalks(const List<Talk*>&);
		void playPlaylist(const List<Talk*>&);

		void toggleVideo(bool);


	private:
		
		Player* player;	
		
		PlayerFactory pf;
};
#endif