
#include "TestControl.h"
#include <limits>
#include <vector>
#include <algorithm>
#include "Search.h"


using namespace std;

void TestControl::launch(){


    vector<string> menu ={
        "Test List2 template",
        "Test cout<< for Search classes",
        "Test add and print Talks",
        "Test get Talks by speaker",
        "Test get Talks by keyword",
        "Test get Talks by speaker or keyword",
        "Test play current talk list with video",
        "Test 2-7 and get mark (use if segfault in test 1)",
        "Test 1-7 and get mark"
    };

    int choice = -1;

    while (choice!= 0){
        // change to long menu if you prefer
        view.menu(menu, choice);
        tester.clearInputBuffer();
        switch(choice){
            case 1: tester.recordMark(1, testListTemplate()); break;
            case 2: tester.recordMark(2, testPrintSearch()); break;
            case 3: tester.recordMark(3, testAddTalks()); break;
            case 4: tester.recordMark(4, testGetTalksBySpeaker()); break;
            case 5: tester.recordMark(5, testGetTalksByKeyword()); break;
            case 6: tester.recordMark(6, testGetTalksBySpeakerOrKeyword()); break;
            case 7: tester.recordMark(7, testPlayCurrentTalks()); break;
            case 8: tester.recordMark(8, test2to7AndMark(), 16); break;
            case 9: tester.recordMark(8, test1to7AndMark(), 16); break;
        }
    }
    std::cout<<"exiting program!!!"<<endl;
}



void TestControl::initWithTalks(SummitStream& summitStream, vector<string>& titleList, vector<string>& speakerList,
                                vector<string>& keywordsList, vector<string>& audioList){

    // add the talks from the file
    ifstream talkFile;
    talkFile.open("media/media2.txt");
    string title, speaker, keywords;
    string audio, video;

    while( true ){
        if(!getline(talkFile, title))break;
        cout<<"Adding talk: \""<<title<<"\""<<endl;
        getline(talkFile, speaker);
        getline(talkFile, keywords);
        getline(talkFile, audio);
        getline(talkFile, video);

        Talk* talk = new Talk(title, speaker, keywords, audio, "videos/"+video);

        if (!summitStream.addTalk(talk)){
            cout<<"***Error adding talk "<<title<<" to SummitStream"<<endl;
            delete talk;
        }

        titleList.push_back(title);
        speakerList.push_back(speaker);
        keywordsList.push_back(keywords);
        audioList.push_back(audio);
        
    }
    talkFile.close();
    
}


int TestControl::testConstList(const List2<int>& list){
    cout<<"Testing const List2 template class"<<endl;
    cout<<"List should contain integers from 0 to 9: "<<endl;
    for (int i = 0; i < list.getSize(); ++i){
        cout<<list[i]<<" ";
    }
    return 1;
}

int TestControl::testListTemplate(){
    cout<<"Testing List template class"<<endl;
    List2<int> list;
    for (int i = 0; i < 10; i+=2){
        (list+= i) += i+1;
    }

    cout<<"List should contain integers from 0 to 9: "<<endl;
    tester.initCapture();
    for (int i = 0; i < list.getSize(); ++i){
        cout<<list[i]<<" ";
    }
    tester.endCapture();

    int mark = 0;

     vector<string> expected = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};
     int errors = 0;
     tester.find(expected, errors);
     if (errors>0){
         cout<<"Error: "<<errors<<" integers not found in List2"<<endl;
         return 0;
     }else{
        cout<<"All integers found in List2"<<endl;
        mark += 1;
     }

     cout<<"Checking const version of []"<<endl;

     mark += testConstList(list);

    List2<string> list2;
    for (int i = 0; i < 10; ++i){
        list2+= "string"+to_string(i);
    }
    cout<<"List should contain strings string0 to string9: "<<endl;

    tester.initCapture();
     for (int i = 0; i < list2.getSize(); i+=2){
         cout<<list2[i]<<" ";
     }
     tester.endCapture();

    vector<string> expected2 = {"string0", "string2", "string4", "string6", "string8"};
    errors = 0;
    tester.find(expected2, errors);
    if (errors>0){
        cout<<"Error: "<<errors<<" strings not found in List2"<<endl;
    }else{
        cout<<"All strings found in List2"<<endl;
        mark += 1;
    }

    cout<<"Out of bounds test: should throw exception"<<endl;
    try{
        cout<<list2[10]<<endl;
        cout<<"Error: no exception thrown for out of bounds access"<<endl;}
    catch (...){
        cout<<"Exception correctly thrown for out of bounds access."<<endl;
        mark += 1;
    }   
    cout<<"Test complete, mark: "<<mark<<"/4"<<endl;

    return mark;
}

float TestControl::testPrintSearch(){
    cout<<"Testing print function of Search classes"<<endl;
    int speakerIndex = tester.ran(0, allSpeakers.size()-1);
    int keywordIndex = tester.ran(0, allKeywords.size()-1);

    string speaker = allSpeakers[speakerIndex];
    string keyword = allKeywords[keywordIndex];
    Search* search1 = pf.createSearch("speaker", speaker);
    Search* search2 = pf.createSearch("keyword", keyword);
    Search* search3 = pf.createSearch("speaker or keyword", speaker, keyword);
    
    int errors = 0;
    float mark = 0;
    cout<<"Printing search1 (should print matching speaker "<<speaker<<")"<<endl;

    tester.initCapture();
    cout<<*search1<<endl;
    tester.endCapture();

    tester.find({speaker}, errors);
    if (errors>0){
        cout<<"Error: speaker did not print correctly for search1"<<endl;
    }else{
        cout<<"Search1 printed correctly"<<endl;
        mark += 0.5;
    }

    cout<<"Printing search2 (should print matching keyword "<<keyword<<")"<<endl;
    tester.initCapture();
    cout<<*search2<<endl;
    tester.endCapture();
    tester.find({keyword}, errors);
    if (errors>0){
        cout<<"Error: keyword did not print correctly for search2"<<endl;
    }else{
        cout<<"Search2 printed correctly"<<endl;
        mark += 0.5;
    }

    cout<<"Printing search3 (should print matching speaker "<<speaker<<" and keyword "<<keyword<<")"<<endl;
    tester.initCapture();
    cout<<*search3<<endl;
    tester.endCapture();
    tester.find({speaker, keyword}, errors);
    if (errors>0){
        cout<<"Error: speaker or keyword did not print correctly for search3"<<endl;
    }else{
        cout<<"Search3 printed correctly"<<endl;
        mark += 1;
    }

    delete search1;
    delete search2;
    delete search3;

    return mark;
}   

int TestControl::testAddTalks(){
    cout<<"Testing addTalks()"<<endl;
    SummitStream summitStream;
    vector<string> speakers;
    vector<string> titles;
    vector<string> keywords;
    vector<string> audio;
    initWithTalks(summitStream, titles, speakers, keywords, audio);

    cout<<endl<<"Printing all talks"<<endl<<endl;
    int errors = 0;
    int index = 0;

    tester.initCapture();
    view.printTalks(summitStream.getAllTalks());
    tester.endCapture();

    tester.find(titles, errors);

    int mark = 0;
    if (errors>0){
        cout<<"Error: "<<errors<<" talk titles not found"<<endl;
    }else{
        cout<<"All talks found"<<endl;
        mark += 1;
    }

    tester.find(speakers, errors);
    if (errors>0){
        cout<<"Error: "<<errors<<" talk speakers not found"<<endl;
    }else{
        cout<<"All talk speakers found"<<endl;
        mark += 1;
    }

    
    cout<<"Test complete, mark: "<<mark<<"/2"<<endl;
    return mark;
   
}

int TestControl::testGetTalksBySpeaker(){
    cout<<"Testing get talks by speaker and playPlaylist"<<endl;
    SummitStream summitStream;
    vector<string> speakers;
    vector<string> titles;
    vector<string> keywords;
    vector<string> audio;
    initWithTalks(summitStream, titles, speakers, keywords, audio);

    vector<int> speakersToFind;

    // generate 2 random indices from 0 to numGenres
    tester.ran(speakersToFind, 2, allSpeakers.size());

    int errors = 0;

    int mark = 0;

    for (vector<int>::iterator it = speakersToFind.begin(); it != speakersToFind.end(); ++it){
        
        int speaker = *it;
        Search* search = pf.createSearch("speaker", allSpeakers[speaker]);

        cout<<"Search class print: "<<*search<<endl;

        vector<string> talksByGenre;
        vector<string> missingTalks;
        for (int i = 0; i < titles.size(); ++i){
            if (speakers[i] == allSpeakers[speaker]){
                talksByGenre.push_back(titles[i]);
            }else{
                missingTalks.push_back(titles[i]);
            }
        }

        cout<<"Search for talks by speaker "<<allSpeakers[speaker]<<", should find: "<<endl;
        for (string talk: talksByGenre){
            cout<<"   "<<talk<<endl;
        }

        cout<<"Search: "<<*search<<endl;
        List<Talk*> talks;
        summitStream.getTalks(*search, talks);
        delete search;
        cout<<"Printing talks by speaker "<<allSpeakers[speaker]<<endl;
        tester.initCapture();
        view.playPlaylist(talks);
        tester.endCapture();
    
    
        tester.find(talksByGenre, errors);
        if (errors>0){
            cout<<"Error: "<<errors<<" talks not found"<<endl;
        }else{
            cout<<"All talks found for "<<allSpeakers[speaker]<<endl;
            mark += 1;
    
            tester.confirmAbsent(missingTalks, errors);
            if (errors>0){
                cout<<"Error: "<<errors<<" talks found for absent speaker"<<endl; 
                mark -= 1; 
            }else{
                cout<<"No talks found for absent speaker"<<endl;
            }
        }
        
    }

    cout<<"Test complete, mark: "<<mark<<"/2"<<endl;
    return mark;
}

int TestControl::testGetTalksByKeyword(){
    cout<<"Testing get talks by keyword - choosing 2 keywords at random"<<endl;
    SummitStream summitStream;
    vector<string> speakers;
    vector<string> titles;
    vector<string> keywords;
    vector<string> audio;
    initWithTalks(summitStream, titles, speakers, keywords, audio);

    vector<int> keywordsToFind;

    // generate 2 random indices from 0 to numGenres
    tester.ran(keywordsToFind, 2, allKeywords.size());

    int errors = 0;
    float mark = 0;

    for (int i = 0; i < keywordsToFind.size(); ++i){
        
        int keyword = keywordsToFind[i];
        Search* search = pf.createSearch("keyword", allKeywords[keyword]);

        vector<string> talksByKeyword;
        vector<string> missingTalks;
        for (int i = 0; i < titles.size(); ++i){
            if (keywords[i].find(allKeywords[keyword]) != string::npos){
                talksByKeyword.push_back(titles[i]);
            }else{
                missingTalks.push_back(titles[i]);
            }
        }

        cout<<"Search for talks by keyword "<<allKeywords[keyword]<<", should find: "<<endl;
        for (string talk: talksByKeyword){
            cout<<"   "<<talk<<endl;
        }

        List<Talk*> talks;
        summitStream.getTalks(*search, talks);
        delete search;
        cout<<"Printing talks by keyword \""<<allKeywords[keyword]<<"\""<<endl;
        tester.initCapture();
        view.playPlaylist(talks);
        tester.endCapture();
    
    
        tester.find(talksByKeyword, errors);
        if (errors>0){
            cout<<"Error: "<<errors<<" talks not found"<<endl;
        }else{
            cout<<"All talks found for \""<<allKeywords[keyword]<<"\""<<endl;
            mark += 1;
              

            tester.confirmAbsent(missingTalks, errors);
            if (errors>0){
                cout<<"Error: "<<errors<<" talks found that should not be"<<endl;   
                mark -= 1;
            }else{
                cout<<"No extra talks found"<<endl;
            }
        }
        
    }

    cout<<"Test complete, mark: "<<mark<<"/2"<<endl;
    return mark;
}

int TestControl::testGetTalksBySpeakerOrKeyword(){
    cout<<"Testing get talks by speaker or keyword - choosing 2 speakers and 2 keywords at random"<<endl;
    SummitStream summitStream;
    vector<string> speakers;
    vector<string> titles;
    vector<string> keywords;
    vector<string> audio;
    initWithTalks(summitStream, titles, speakers, keywords, audio);


    vector<int> keywordsToFind;

    // generate 2 random indices from 0 to numGenres
    tester.ran(keywordsToFind, 2, allKeywords.size());


    vector<int> speakersToFind;

    // generate 2 random indices from 0 to numGenres
    tester.ran(speakersToFind, 2, allSpeakers.size());

    int errors = 0;
    int mark = 0;

    for (int i = 0; i < keywordsToFind.size(); ++i){
        
        int keyword = keywordsToFind[i];
        int speaker = speakersToFind[i];
        Search* search = pf.createSearch("speaker or keyword", allSpeakers[speaker], allKeywords[keyword]);

        // Quick inheritance test
        S_Search* speakerSearch = dynamic_cast<S_Search*>(search);
        K_Search* keywordSearch = dynamic_cast<K_Search*>(search);

        if (speakerSearch == nullptr || keywordSearch == nullptr){
            cout<<"Error: GenreOrKeywordSearch does not inherit from GenreSearch and KeywordSearch correctly"<<endl;
            return 0;
        }else{
            cout<<"GenreOrKeywordSearch inherits from GenreSearch and KeywordSearch correctly"<<endl;
        }

        vector<string> talksFound;
        vector<string> missingTalks;
        for (int i = 0; i < titles.size(); ++i){
            if (keywords[i].find(allKeywords[keyword]) != string::npos){
                talksFound.push_back(titles[i]);
            }else if (speakers[i] == allSpeakers[speaker]){
                talksFound.push_back(titles[i]);
            }else{
                missingTalks.push_back(titles[i]);
            }
        }

        cout<<"Search for talks by speaker "<<allSpeakers[speaker]<<" or keyword "<<allKeywords[keyword]<<", should find: "<<endl;
        for (string talk: talksFound){
            cout<<"   "<<talk<<endl;
        }

        // cout<<"Search: "<<*search<<endl;
        List<Talk*> talks;
        summitStream.getTalks(*search, talks);
        delete search;
        cout<<"Printing talks by speaker speaker "<<allSpeakers[speaker]<<" or keyword "<<allKeywords[keyword]<<endl;
        tester.initCapture();
        view.playPlaylist(talks);
        tester.endCapture();
    
    
        tester.find(talksFound, errors);
        if (errors>0){
            cout<<"Error: "<<errors<<" talks not found"<<endl;
        }else{
            cout<<"All talks found for speaker "<<allSpeakers[speaker]<<" or keyword "<<allKeywords[keyword]<<endl;
            mark += 1;
        

        

            tester.confirmAbsent(missingTalks, errors);
            if (errors>0){
                cout<<"Error: "<<errors<<" talks found that should not be"<<endl;  
                mark -= 1; 
            }else{
                cout<<"No extra talks found"<<endl;
            }
        }
        
    }

    cout<<"Test complete, mark: "<<mark<<"/2"<<endl;
    return mark;
}

int TestControl::testPlayCurrentTalks(){
    vector<string> toFind = {"`.  ,' `:::/ |::::::`. ,'/", "-c==]\"\"______ |,,,,,,.....", "_/.--'[[[[]'--.\\"};

    cout<<"Testing playPlaylist with video"<<endl;
    SummitStream summitStream;
    vector<string> speakers;
    vector<string> titles;
    vector<string> keywords;
    vector<string> audio;
    initWithTalks(summitStream, titles, speakers, keywords, audio);

    string speaker= "Thriller";

    
    Search* search = pf.createSearch("speaker", speaker);
    List<Talk*> lessons;
    summitStream.getTalks(*search, lessons);
    delete search;
    for (int i = 0; i < lessons.getSize(); ++i){
        cout<<lessons[i]->getVideoFile()<<endl;
    }
    view.toggleVideo(true);
    cout<<"Playing talks (with video) by speaker "<<speaker<<endl;
    tester.initCapture();
    // view.playPlaylist(lessons);
    view.playPlaylist(summitStream.getAllTalks());
    tester.endCapture();
    view.toggleVideo(false);
    int errors = 0;

    tester.find(toFind, errors);

    if (errors>0){
        cout<<"Error: "<<errors<<" videos not found"<<endl;   
    }else{
        cout<<"Evidence of videos found"<<endl;
    }    

    int mark = 2 - errors;
    if (mark < 0)mark = 0;

    cout<<"Test complete, mark: "<<mark<<"/2"<<endl;
    return mark;
}

int TestControl::test2to7AndMark(){
    int mark = 0;
    mark += testPrintSearch();
    mark += testAddTalks();
    mark += testGetTalksBySpeaker();
    mark += testGetTalksByKeyword();
    mark += testGetTalksBySpeakerOrKeyword();
    mark += testPlayCurrentTalks();
    return mark;
}

int TestControl::test1to7AndMark(){
    int mark = 0;
    mark += testListTemplate();
    mark += testPrintSearch();
    mark += testAddTalks();
    mark += testGetTalksBySpeaker();
    mark += testGetTalksByKeyword();
    mark += testGetTalksBySpeakerOrKeyword();
    mark += testPlayCurrentTalks();
    return mark;
}



