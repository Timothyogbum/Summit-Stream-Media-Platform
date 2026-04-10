
#include "Search.h"

S_Search::S_Search(const string& speaker): speaker(speaker){}

bool S_Search::matches(const Talk* talk) const{
    if (speaker == talk->getSpeaker()){
        return true;
    }
    return false;
}

void S_Search::print(ostream&  ost) const{
	ost<<"Matching speaker: "<<speaker<<endl;
}


// TODO implement the K_Search class
K_Search::K_Search(const string& kw) : keyword(kw){

}

bool K_Search::matches(const Talk* talk) const{
    if (talk->contains(keyword)){
        return true;
    }
    return false;
}


// TODO implement the SK_Search class
SK_Search::SK_Search(const string& s, const string& kw) : Search(), S_Search(s), K_Search(kw){

}


ostream& operator<<(ostream& ost, const Search& c){
    c.print(ost);
    return ost;
}

void K_Search::print(ostream& ost) const {
    ost << "Matching keyword: " << keyword << endl;
}

void SK_Search::print(ostream& ost) const {
    ost << "Matching speaker: " << speaker << " OR keyword: " << keyword << endl;
}

bool SK_Search::matches(const Talk* talk) const {
    if (talk->getSpeaker() == speaker || talk->contains(keyword)) {
        return true;
    }
    return false; 
}