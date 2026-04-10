
#include "View.h"
#include <limits>
#include <vector>

View::View(){
  player = pf.createPlayer("audio");
}

View::~View(){
  delete player;
}

void View::menu(vector<string>& menu, int& choice)
{
  cout << endl;
  cout << "Please make a selection:"<< endl<<endl;
  for (int i = 0; i < menu.size(); ++i){
    cout<<"  ("<<i+1<<") "<<menu[i]<<endl;
  }
  cout << "  (0) Exit" << endl<<endl;

  cout << "Enter your selection: ";
  cin >> choice;
  if (choice == 0)
    return;

  while (choice < 0 || choice > menu.size()) {
    cout << "Enter your selection: ";
    cin >> choice;
  }
}


void View::printTalks(const List<Talk*>& talks){
  for (int i = 0; i < talks.getSize(); ++i){
        // talks[i] is a Talk*, so we use '->'
        talks[i]->print(cout); 
    }
}


// This should use the Player class to "play" the talks.
void View::playPlaylist(const List<Talk*>& talks){
  for (int i = 0; i < talks.getSize(); ++i){
    player->play(*talks[i], cout);
  }
}

// Get a new Player object from the PlayerFactory, depending on whether video is true or false.
void View::toggleVideo(bool video){
  delete player;

  if (video){
    player = pf.createPlayer("video");
  } else {
    player = pf.createPlayer("Audio");
  }
}

