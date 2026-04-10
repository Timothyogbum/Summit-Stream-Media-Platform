
#include "SummitStream.h"

SummitStream::SummitStream(){

}

SummitStream::~SummitStream(){
    for (int i = 0; i < talks.getSize(); ++i){
        delete talks[i];
    }
}

bool SummitStream::addTalk(Talk* m){
    if (talks.isFull()){
        return false;
    } 
    talks += m;
    return true;
}


void SummitStream::getTalks(const Search& search, List<Talk*>& results){
    for (int i = 0; i < talks.getSize(); ++i){
        if (search.matches(talks[i])){
            results += talks[i];
        }
    }
}

const List<Talk*>& SummitStream::getAllTalks(){
    return talks;
}

