
#include "Player.h"

using namespace std;

	
void AudioPlayer::play(const Talk& m, ostream& ost) const{
	ost << m.getAudio() << endl;
}

// TODO implement the VideoPlayer class, which inherits from AudioPlayer.
// The VideoPlayer's play function play the "audio",
// then open a file based on Talk::getVideoFile() and print the contents
// to ost.

void VideoPlayer::play(const Talk& m, ostream& ost) const {
	AudioPlayer::play(m, ost);

	ifstream file(m.getVideoFile());

	if (!file){
		ost << "Error Could Not Open video file: " << m.getVideoFile() << endl;

		return;
	}

	string line;
	while (getline(file, line)){
		ost << line << endl;
	}
	file.close();
}