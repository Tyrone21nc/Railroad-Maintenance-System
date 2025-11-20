//UMBC - CSEE - CMSC 341 - Fall 2025 - Proj1
#include "railroad.h"

// NOTE TO SELF:
//              The terms I use in this project might sound confusing, so to better understand,
//              try to draw it out. I know saying temp previous next or temp next next or 
//              whatever it may be is confusing, so just hang in there. (note made on 9/10/2025)


Railroad::Railroad(){
    // cout << "\033[44mCONSTRUCTOR CALLED\033[0m" << endl;
    m_numStations = 0;

    m_head = nullptr;   // no need to set their member variables to default values, b/c it is already done so in the Stations.cpp
    m_tail = nullptr;
}

Railroad::~Railroad(){
    // cout << "\033[41mDESTRUCTOR CALLED\033[0m" << endl;
    clearNetwork();
}

void Railroad::clearNetwork(){
    m_numStations = 0;
    Station *temp = m_head; // set it to the head
    Station *toDelete = nullptr;

    while(temp){    // if we have a temp, keep looping
        toDelete = temp;    // set toDelete to temp
        temp = temp->m_next;    // move temp to the next one
        delete toDelete;    // THEN delete temp
        toDelete = nullptr; // and set to nullptr
    }
    m_head = nullptr;
    m_tail = nullptr;
}

/*
    This function creates and inserts a new Station object at the head of the list. 
    If the insertion is successful the function returns true, otherwise it returns 
    false. Since the station codes must be unique in the list this function will 
    not insert the station if it already exists.
*/
bool Railroad::extendAtHead(int newCode, int passengers){
    // integer code needs to be greater than zero, so before even creating the object we need to account for this
    // can't add a station with no passengers
    // passengers needs to be the DEFNUMPASS
    // another note: it doesn't matter whether or not the LinkedList(LL) is empty
    if(validCode(newCode) && validPassengerValue(passengers) && !stationAlreadyExists(newCode)){
        // also we only insert a new Station if there isn't already another Station with the same code
        Station *newNode = new Station(newCode, passengers);    // we dynamically allocate memory for a new Station
        // we make newNode's next point to m_head
        newNode->m_next = m_head;
        // we make m_head's previos point to m_head, ONLY if m_head is not nullptr
        // if m_head doesn't exists how can we get it to point to something
        if(m_head){
            m_head->m_previous = newNode;
        }
        // now we make m_head be the newNode
        m_head = newNode;
        if(m_numStations == 0){ //if we have no objects
            m_tail = m_head;    // we make the tail equal to the head
        }

        int previousNumStations = m_numStations;
        m_numStations++;    // we increment the number of stations we have
        if(m_head == newNode && m_numStations == previousNumStations+1){
            return true;
        }
    }
    return false;
}

/*
    This function creates and inserts a new Station object at the tail of the list. 
    If the insertion is successful the function returns true, otherwise it returns 
    false. Since the station codes must be unique in the list this function will not 
    insert the station if it already exists.
*/
bool Railroad::extendAtTail(int newCode, int passengers){
    // cout << "outside of big if statement" << endl;
    // cout << newCode << " " << passengers << " " << boolalpha << stationAlreadyExists(newCode) << endl; 
    if(validCode(newCode) && validPassengerValue(passengers) && !stationAlreadyExists(newCode)){
        // cout << "I am here" << endl;
        Station *newNode = new Station(newCode, passengers);    // we dynamically allocate memory for a new Station
        // we make newNode's previous pointer point to m_tail
        newNode->m_previous = m_tail;
        // cout << "then here" << endl;
        // cout << "inside extendTail. code is: " << newCode << "  pass is: " << passengers << endl;
        if(m_tail == nullptr){
            m_tail = newNode;
            m_head = newNode;
        }
        else{
            // newNode->m_previous = m_tail;    // not needed
            // cout << "I enter here as well" << endl;
            m_tail->m_next = newNode;
            m_tail = newNode;
        }
        int previousNumStations = m_numStations;
        m_numStations++;    // we increment the number of stations we have
        if(m_tail == newNode && m_numStations == previousNumStations+1){
            return true;
        }
    }
    return false;
}

// GIVEN FUNCTION
void Railroad::dump(){
    if (m_head != nullptr){
        int northCode, southCode, eastCode, westCode;
        Station *temp = m_head;
        while(temp != nullptr){
            if (temp->m_north != nullptr) northCode = temp->m_north->m_code;
            else northCode = -1;
            if (temp->m_south != nullptr) southCode = temp->m_south->m_code;
            else southCode = -1;
            if (temp->m_east != nullptr) eastCode = temp->m_east->m_code;
            else eastCode = -1;
            if (temp->m_west != nullptr) westCode = temp->m_west->m_code;
            else westCode = -1;
            cout << temp->m_code << 
                    " (" << 
                    "P: " << temp->m_passengers << 
                    ", N: " << northCode <<
                    ", S: " << southCode <<
                    ", E: " << eastCode <<
                    ", W: " << westCode <<
                    ")" << endl;
            temp = temp->m_next;
        }
    }
}
/*
This function allows for creating a route. The route parameter is a list of pair objects which are inserted
in the order that defines the route. Every pair contains a station code and a direction, e.g. (2, NORTH)
indicates that the route continues from station 2 in the north direction to the next station in route. If
the provided route is invalid the function returns false and the linked list remains unchanged. If the
route is valid and it is created successfully the function returns true. The route is considered invalid
in the following cases:
  If the first node of the route does not exist in the linked list.
  If the route tries to modify an existing link from a node to another node.
  
  If the provided list contains a valid route, we start from the first station
    in the list and set the links between stations. For example, if in the
    list we have (2, NORTH) followed by (5, SOUTH), the north direction of
    station 2 should point to the station 5 (for making links we use the
    pointers from the linked list, we do not create new pointers for making
    the links). We continue setting all links specified by the route. If a
    station in the route does not exist in the linked list, first we insert it
    as a new node in the linked list at tail (we create a new node in the
    linked list) then we set the link to it.
*/
/*
    1. route.size >= 2
    2. first node in the LL and dir != NONE
    3. all nodes exceot last shoyld not have direction ++ NONE
    4. node does not have something in direction

    NOTE:
        think about what it means to be a valid pair, 
        - what if the starting node is in the LL but the destination is not, can you still make a connection
        - you can't have same destination, I can't go from 3 to 3
        - <3, NORTH>
          <2, SOUTH>
            this is can work because we're moving from one to another
        - <3, NORTH>
          <2, NONE>
          <8, SOUTH>
            this can't work either because you can't go from none to south
        - we can't make a link to a node that already has a connection
    
    Assuming all the preonditions match, both routes are valid, what does it mean for a conenction/route to be made?
        <3, NORTH>
        <2, SOUTH>
        - say this is a valid direction based on a valid LL, to make it work we do this:
            Station *currentNode = returnStation(aCode)
            Station *pointerToStation2 = returnStation(anotherCode)
            currentNode->m_north = pointerToStation2;

*/
bool Railroad::makeRoute(list< pair<int,DIRECTION> > route){
    // cout << "\033[44mENTERING MakeRoute\033[0m" << endl;
    bool allValidLinks = true;
    // bool validP = false;
    if(!isEmpty() && route.size() >= 2){    // to make a link, we need at least 2 stations in the route
        // bool lastOne = false;
        // if we have a link that can't be made in the list, it's safe to proceed with the next set, correct?
        // cout << "the size is: " << route.size() << endl;
        if(stationAlreadyExists(route.front().first)){  // we need to check if the first node is already in the linked list. It makes this check with the m_code variable
            // cout << "the first node exists in the LL" << endl;
            for (std::list<std::pair<int, DIRECTION>>::iterator it = route.begin(); next(it) != route.end(); ++it){
                if (next(it) == prev(route.end())) {
                    // cout << endl;
                    allValidLinks = twoValidPairs(*it, *(next(it)), route.back());
                    // cout << "last pair" << endl;
                    // cout << it->first << " " << next(it)->first << endl << endl << endl;
                    break;
                }
                else{
                    allValidLinks = twoValidPairs(*it, *(next(it)), route.back());
                    // cout << it->first << " " << next(it)->first << endl << endl << endl;
                }

                if(allValidLinks == false){ // if at any point, we have an invalid pair, we just return false
                    return false;
                }
            }
            // if all pairs are valid, we then create the links
            if(allValidLinks){
                // now we create the links
                for (std::list<std::pair<int, DIRECTION>>::iterator it = route.begin(); next(it) != route.end(); ++it){
                    if (next(it) == prev(route.end())) {
                        createLinks(*it, *(next(it)));
                        break;
                    }
                    else{
                        createLinks(*it, *(next(it)));
                    }
                }
                // cout << (allValidLinks? "\033[32mVALID LINKS\033[0m": "\033[31mNOT VALID LINKS\033[0m") << endl;
                return allValidLinks;   // this should be true
            }
        }
    }
    // cout << "The number of Stations in the LL is: " << m_numStations << endl;
    return false;
}
/*
This function receives a list of pair objects. Every pair defines a station code and a direction. 
This function starts from the first station in the parameter route and follows all links to the 
next stations in the specified directions. 

If all links specified in the parameter route are valid the function returns the total number 
of passengers in all stations of the route. If any station in the route does not exist in the 
linked list or a link in the specified direction is not defined the function fails and 
returns -1 indicating an invalid route.
*/
int Railroad::travel(list< pair<int, DIRECTION> > route){
    // cout << "calling travel" << endl;
    bool makeRouteOutput = validPairForTravel(route);
    if(!isEmpty() && route.size()>=2 && stationAlreadyExists(route.front().first) && makeRouteOutput){
        // get the code of the first pair in the list, use it to retrive the station's memory address
        // and store that in the temp variable
        // out goal is to iterate through ALL the links (not by using m_next and m_previous)
        Station *temp = returnStation(route.front().first);
        Station *lastPair = returnStation(route.back().first);
        int totalPasengers = 0;
        
        while(temp != lastPair && &route.front() != &route.back()){
            // cout << "pass amount: " << temp->getNumPassegers() << "\t\tStation code: " << temp->m_code << endl;
            totalPasengers += temp->getNumPassegers();
            if(temp->m_north != nullptr){
                temp = temp->m_north;
            }
            else if(temp->m_east != nullptr){
                temp = temp->m_east;
            }
            else if(temp->m_south != nullptr){
                temp = temp->m_south;
            }
            else if(temp->m_west != nullptr){
                temp = temp->m_west;
            }
        }

        // if we are hear that means we still haven't travelled to the last pair of the route variable
        // cout << "pass amount: " << temp->getNumPassegers() << "\t\tStation code: " << temp->m_code << endl;
        totalPasengers += temp->getNumPassegers();
        temp = temp->m_east;    // this direction can be whatever because we're already at the end
        
        // cout << "the total number of pass is " << totalPasengers << endl;
        return totalPasengers;
    }
    return -1;
}

/*
    This function allows for setting the number of passengers in a specific station 
    indicated by code.
*/
bool Railroad::setNumPassengers(int code, int passengers){
    if(!isEmpty() && validCode(code) && validPassengerValue(passengers) && stationAlreadyExists(code)){  // if there are no passengers (I am refering to the isEmpty() function), we shouldn't be able to add any passengers
        Station *temp = m_head;
        while(temp){
            if(temp->m_code == code){   // if the codes are the same
                temp->m_passengers = passengers;    // we then alter the passengers
                return true;    // returning true since we just made the change
            }
            temp = temp->m_next;
        }
    }
    return false;
}

/*
    This function removes the node aCode from the linked list. If there is any link 
    (as in a route) from another station to the removed one the link must be removed 
    (reset). If removal is successful the function returns true otherwise it returns 
    false. If the node does not exist the function returns false.
*/
bool Railroad::removeStation(int aCode){
    if(!isEmpty() && stationAlreadyExists(aCode)){  // we can check if the station exists and then we can actually remove it
        Station *toRemove = nullptr;
        int oldNumStations = m_numStations;
        
        // if the first node is the target
        if(m_head->m_code == aCode){
            // cout << "entering head" << endl;
            toRemove = m_head;
            m_head = m_head->m_next;
            if(m_head){ // when we move m_head to the next node, we then check if the current m_head is not nullptr
                m_head->m_previous = nullptr;   // if it isn't then we set its previous to nptr
            }
            removeLink(toRemove);
            delete toRemove;
            toRemove = nullptr;
            m_numStations--;
            cout << "\033[32mDELETION of head\033[0m" << endl;
        }
        else if(m_tail->m_code == aCode){
            // cout << "entering tail" << endl;
            toRemove = m_tail;
            m_tail = m_tail->m_previous;
            // since we just moved the tail one back, we need to make sure the new m_tail exists
            // if it does then we set its next to npr 
            if(m_tail){
                m_tail->m_next = nullptr;
            }
            removeLink(toRemove);
            delete toRemove;
            toRemove = nullptr;
            m_numStations--;
            cout << "\033[32mDELETION of tail\033[0m" << endl;
        }
        else{
            Station *temp = m_head;
            // cout << "entering middle" << endl;
            while(temp){
                if(temp->m_code == aCode){
                    toRemove = temp;
                    temp->m_previous->m_next = temp->m_next;
                    temp->m_next->m_previous = temp->m_previous;
                    // this line below is VERY important
                    // it is important because if I delete toDelete, since it still holds the value of temp
                    // I am deleting temp, and so I CANNOT go to temp's next
                    // so I have to move temp to its next and then I delte toRemove
                    temp = temp->m_next;
                    removeLink(toRemove);
                    delete toRemove;
                    toRemove = nullptr;
                    m_numStations--;
                    cout << "\033[32mDELETION of middle\033[0m" << endl;
                }
                else{
                    temp = temp->m_next;
                }
            }
        }
        if(!stationAlreadyExists(aCode) && m_numStations == oldNumStations-1){
            return true;
        }
    }
    return false;
}
/*
This function clears all routes that have been created previously.
*/
void Railroad::clearAllRoutes(){
    if(isEmpty() == false){ // if LL is not empty
        Station *temp = m_head;

        // iterate the LL and set all the appropriate pointers to nullptr
        while(temp){
            if(temp->getNorth()){
                temp->setNext(nullptr);
            }
            else if(temp->getEast()){
                temp->setEast(nullptr);
            }
            else if(temp->getSouth()){
                temp->setSouth(nullptr);
            }
            else if(temp->getWest()){
                temp->setWest(nullptr);
            }

            temp = temp->m_next;
        }
    }
}
/*
The assignment operator, creates a deep copy of rhs. Reminder: a deep copy means the current object 
has the same information as rhs object, however, it has its own memory allocated. Moreover, an 
assignment operator needs protection against self-assignment.
*/
const Railroad & Railroad::operator=(const Railroad & rhs){
    // cout << "\033[32mENTERING OAO\033[0m" << endl;
    if(&rhs != this){   // check to make sure it's not self assignment

        // dynamically allocate memory for the new object using a deep copy
        if(rhs.m_head != nullptr){
            // clear the network
            clearNetwork();

            // deep copy below
            Station *temp = rhs.m_head;
            while(temp){
                extendAtTail(temp->m_code, temp->m_passengers);
                // create a function that takes care of the direction pointers
                temp = temp->m_next;
            }
            // cout << "done copying" << endl;
        }
    }
    return *this;
}
/*
The copy constructor creates a deep copy of rhs.
- one difference between a copy constructor and an overloaded assignment operator (OAO) is the fact that
    for OAO you are assuming the current object(this) currently has data and it's own memory location 
    which you then have to delete and create dynamic memory again this time with the data from the other guy.
    For copy constructor, you are assuming that the current object doesn't have any data. As a matter of fact, 
    assume you just create an empty object and so there is nothing to delete so you don't have to delete 
    anything and all you have to do is dynamically create memory with data from the other object, the one 
    passed in parameters in the function
*/
Railroad::Railroad(const Railroad & rhs){
    // cout << "\033[32mENTERING CC\033[0m" << endl;
    if(rhs.m_head != nullptr){
        
        // we set our values to their default values again
        m_head = nullptr;
        m_tail = nullptr;
        m_numStations = 0;

        // deep copy below
        Station *temp = rhs.m_head;
        while(temp){
            extendAtTail(temp->m_code, temp->m_passengers);
            // create a function that takes care of the direction pointers
            temp = temp->m_next;
        }
        // cout << "done copying" << endl;
    }


    // copy constructor doesn't return anything
}





/*
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*****$$$$$*****$$$$$ helper functions start here *****$$$$$*****$$$$$
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*/
bool Railroad::isEmpty(){
    // if m_head is nptr and the tail is equal to nullptr then it is empty
    return (m_head == nullptr && m_head == m_tail && m_numStations == 0);
}
bool Railroad::stationAlreadyExists(int stationCode){
    if(isEmpty() == false){ // this means it's not empty
        Station *temp = m_head;
        bool isThere = false;
        while(temp){
            if(temp->m_code == stationCode && isThere == false){
                isThere = true;
            }
            temp = temp->m_next;
        }
        if(isThere){
            return isThere;
        }
    }
    return false;
}
bool Railroad::validCode(int code){
    return (code >= 1);
}
bool Railroad::validPassengerValue(int passenger){
    return(passenger >= 0);
}
bool Railroad::printContentsOfAStation(int code){
    if(!isEmpty() && stationAlreadyExists(code)){
        Station *temp = m_head;
        int northCode, southCode, eastCode, westCode;

        while(temp){
            if(temp->m_code == code){
                if (temp->m_north != nullptr) northCode = temp->m_north->m_code;
                else northCode = -1;
                if (temp->m_south != nullptr) southCode = temp->m_south->m_code;
                else southCode = -1;
                if (temp->m_east != nullptr) eastCode = temp->m_east->m_code;
                else eastCode = -1;
                if (temp->m_west != nullptr) westCode = temp->m_west->m_code;
                else westCode = -1;
                cout << temp->m_code << 
                        " (" << 
                        "P: " << temp->m_passengers << 
                        ", N: " << northCode <<
                        ", S: " << southCode <<
                        ", E: " << eastCode <<
                        ", W: " << westCode <<
                        ")" << endl;
                return true;  // just return true
            }
            temp = temp->m_next;
        }
    }
    return false;
}
Station* Railroad::returnStation(int aCode){
    if(!isEmpty() && stationAlreadyExists(aCode)){ // if it's not empty
        Station *temp = m_head;

        while(temp){
            if(temp->m_code == aCode){    // if the current station's m_code is the same as the Station code, then we return true
                return temp;
            }
            temp = temp->m_next;
        }
    }
    return nullptr;
}
/*
    think about what it means to be a valid pair, 
    - what if the starting node is in the LL but the destination is not, can you still make a connection
    - you can't have same destination, I can't go from 3 to 3
    - <3, NORTH>
      <2, SOUTH>
        this can work because we're moving from one to another
    - <3, NORTH>
        <2, NONE>
        <8, SOUTH>
        this can't work either because you can't go from none to south
    - we can't make a link to a node that already has a connection

Assuming all the preonditions match, both routes are valid, what does it mean for a conenction/route to be made?
    <3, NORTH>
    <2, SOUTH>
    - say this is a valid direction based on a valid LL, to make it work we do this:
        Station *currentNode = returnStation(aCode)
        Station *pointerToStation2 = returnStation(anotherCode)
        currentNode->m_north = pointerToStation2;
*/
//  pair <m_code, direction>
bool Railroad::twoValidPairs(pair<int, DIRECTION> pair1, pair<int, DIRECTION> pair2, pair<int, DIRECTION> lastPair){
    if(validCode(pair1.first) && validCode(pair2.first)){   // if each have a valid code
        //  if pair2 is the last list, then pair2 has to be NONE, also it's okay if it doesn't equal none, because it won't make the link anyways
        // cout << "both are valid codes" << endl;
        if(((lastPair == pair2 && pair2.second == NONE) || (lastPair != pair2 && pair2.second != NONE)) && pair1.second != NONE){   // for us to go from pair1 to pair2, pair one has to point to a direction, cannot be NONE
            // if pair2 has a direction
            // NOTE: check the validity of the direction of pair 2 outside of this function
            //       because, if the second function is the last one in the pair it can be NONE,
            //       and this is because it doesnt't have to point to anything
            // cout << "either pair2 is the last one and it points to NONE and pair1 points to one of these N,S,E,W\tOR pair2 is not the last node and pair1 points to one of these N,S,E,W" << endl;

            
            //  if it's not the same code
            if(!checkForSameCode(pair1.first, pair2.first)){
                if(stationAlreadyExists(pair1.first) == false){ // if the station doesn't exist
                    extendAtTail(pair1.first, DEFNUMPASS);  // we insert it at the end with the default number of passengers, which is 10
                }
                if(stationAlreadyExists(pair2.first) == false){ // same thing for the second pair
                    extendAtTail(pair2.first, DEFNUMPASS);
                }
                // cout << "they don't have the same code" << endl;

                // if pair1 points to pair2 through north and pair1's directions are all nullptr, then we make the route
                // this should work for even if pair want to make a route going south to pair2, or west to pair2, ...
                if(checkIfAlreadyPointingAtSomething(pair1.first)){
                    // cout << "all of pair1's pointers are pointing to NOTHING" << endl;
                    return true;
                }
            }
        }
    }
    return false;
}
bool Railroad::twoValidPairsForTravel(pair<int, DIRECTION> pair1, pair<int, DIRECTION> pair2, pair<int, DIRECTION> lastPair){
    if(validCode(pair1.first) && validCode(pair2.first)){   // if each have a valid code
        //  if pair2 is the last list, then pair2 has to be NONE, also it's okay if it doesn't equal none, because it won't make the link anyways
        // cout << "both are valid codes" << endl;
        if(((lastPair == pair2 && pair2.second == NONE) || (lastPair != pair2 && pair2.second != NONE)) && pair1.second != NONE){   // for us to go from pair1 to pair2, pair one has to point to a direction, cannot be NONE
            // if pair2 has a direction
            // NOTE: check the validity of the direction of pair 2 outside of this function
            //       because, if the second function is the last one in the pair it can be NONE,
            //       and this is because it doesnt't have to point to anything
            // cout << "either pair2 is the last one and it points to NONE and pair1 points to one of these N,S,E,W\tOR pair2 is not the last node and pair1 points to one of these N,S,E,W" << endl;
            //  if it's not the same code
            if(!checkForSameCode(pair1.first, pair2.first)){
                Station *first = returnStation(pair1.first);
                Station *second = returnStation(pair2.first);
                if(first && second){    // if both of these nodes exist
                    if(first->m_north == second || first->m_east == second || first->m_south == second || first->m_west == second){
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
bool Railroad::checkForSameCode(int firstPairCode, int secondPairCode){
    return (firstPairCode == secondPairCode);   // keep in mind we don't want to have the same code for the pairs
}
bool Railroad::checkIfAlreadyPointingAtSomething(int aCode){
    if(stationAlreadyExists(aCode)){
        Station *node = returnStation(aCode);   // since the node exists, this can never be nullptr
        // if all the directions are not pointing to anything, nullptr, only then can we return true
        // cout << "east:" << node->m_east << " west:" << node->m_west << " north:" << node->m_north << " south:" << node->m_south  << endl;


        if(node->getNorth() == nullptr && node->getEast() == nullptr && node->getSouth() == nullptr && node->getWest() == nullptr){
            // cout << "all nptr" << endl;
            return true;
        }
    }
    return false;
}

/*
    If *****all links***** specified in the parameter route are valid the function returns the total number 
    of passengers in all stations of the route. If any station in the route does not exist in the 
    linked list or a link in the specified direction is not defined the function fails and 
    returns -1 indicating an invalid route.
*/
bool Railroad::validPairForTravel(list < pair<int, DIRECTION> > route){  // this specific function is used for travel
    if(!isEmpty() && route.size() >= 2 && stationAlreadyExists(route.front().first)){ // if the LL is not empty, the route has at least 2 nodes, and the first value in the pair is in the LL
        bool allValidLinks = true;
        // cout << "ahem" << endl;
        for (list<pair<int, DIRECTION>>::iterator it = route.begin(); next(it) != route.end(); ++it){
            if (next(it) == prev(route.end())) {
                allValidLinks = twoValidPairsForTravel(*it, *(next(it)), route.back());
                break;
            }
            else{
                allValidLinks = twoValidPairsForTravel(*it, *(next(it)), route.back());
            }

            if(allValidLinks == false){ // if at any point, we have an invalid pair, we just return false
                return false;
            }
        }
        // cout << "value of allValidLinks: " << allValidLinks << endl;
        return allValidLinks;
    }

    return false;
}

void Railroad::createLinks(pair<int, DIRECTION> pair1, pair<int, DIRECTION> pair2){
    Station *firstNode = returnStation(pair1.first);
    Station *secondNode = returnStation(pair2.first);
    if(pair1.second == NORTH){
        firstNode->setNorth(secondNode);    // we now make pair1's north point to pair2
        // cout << "pair made -> north" << endl;
    }
    else if(pair1.second == EAST){
        firstNode->setEast(secondNode);
        // cout << "pair made -> east" << endl;
    }
    else if(pair1.second == SOUTH){
        firstNode->setSouth(secondNode);
        // cout << "pair made -> south" << endl;
    }
    else if(pair1.second == WEST){
        firstNode->setWest(secondNode);
        // cout << "pair made -> west" << endl;
    }
}
DIRECTION Railroad::returnDirectionType(Station *station){
    if(station->m_north != nullptr){
        return NORTH;
    }
    else if(station->m_east != nullptr){
        return EAST;
    }
    else if(station->m_south != nullptr){
        return SOUTH;
    }
    else if(station->m_west != nullptr){
        return WEST;
    }
    return NONE;
}
void Railroad::removeLink(Station *station){
    Station *temp = m_head;

    // if there is a link, remove it, else do nothing
    while(temp){
        if(temp->m_north == station){
            temp->m_north = nullptr;    // I remove the link
        }
        else if(temp->m_east == station){
            temp->m_east = nullptr;
        }
        else if(temp->m_south == station){
            temp->m_south = nullptr;
        }
        else if(temp->m_west == station){
            temp->m_west = nullptr;
        }
        temp = temp->m_next;
    }
}



/*
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*****$$$$$*****$$$$$ helper functions end here *****$$$$$*****$$$$$
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$*****$$$$$
*/