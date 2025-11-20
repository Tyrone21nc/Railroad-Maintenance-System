//UMBC - CSEE - CMSC 341 - Fall 2025 - Proj1
#include "railroad.h"

class Tester{ // Tester class to implement test functions
    public:

    /**************************************
    * Test function declarations go here! *
    **************************************/

    // testing constructor
    bool testConstructor(){
        Railroad r = Railroad();
        
        return (r.m_head == nullptr && r.m_tail == nullptr && r.m_numStations == 0);
    }
    // testing the function that deallocates all memory, I test this through the destructor
    bool testDestructor(){
        Railroad *r = new Railroad();
        if(r->m_head == nullptr && r->m_tail == nullptr && r->m_numStations == 0){
            delete  r;  // calling destructor
            r = nullptr;
            if(r == nullptr){
                return true;
            }
        }
        delete r;
        r = nullptr;
        return false;
    }
    // Valid head insertion function. I call this function when I need to insert a node valid or not, only used for testing 
    bool insertingStationAtHead(int code, int pass){
        Railroad r = Railroad();
        if(testConstructor()){
            bool isValid = r.extendAtHead(code, pass);
            return isValid;
        }
        return false;
    }
    // this function iterates through an array and checks to make sure all the values in the LL are the ones in the array, in that order
    // I use this for insertion at head specifically. Two seperate arrays, one for code and the other for pass
    // this is with the assumption they are all valid, we don't want any mem leaks
    bool codeAndPassCheckViaArrayAndLLAtHead(int arr1[], int arr2[], int size){
        Railroad r = Railroad();
        // we insert at head
        for(int i=0; i<size-1; i++){    // 0-8 if size is 10
            r.extendAtHead(arr1[i], arr2[i]);
        }
        // now we check values using the LL
        bool valid = true;
        Station *temp = r.m_head;
        int i = size-2;
        while(temp && i>=0){
            // cout << "WHILE LOOP code: " << temp->m_code << "\t\tpass: " << temp->m_passengers << endl;
            // cout << "FOR LOOP   code: " << arr1[i] << "\t\tpass: " << arr2[i] << endl;
            if(valid){
                if(temp->m_code != arr1[i] || temp->m_passengers != arr2[i]){
                    valid = false;
                }
            }
            // we iterate both for the array and the LL
            temp = temp->m_next;
            i -= 1;
        }
        return (valid && temp == nullptr);
    }
    // Valid Tail insertion, only used for testing
    bool insertingStationAtTail(int code, int pass){
        Railroad r = Railroad();
        if(testConstructor()){
            bool isValid = r.extendAtTail(code, pass);
            return isValid;
        }
        return false;
    }
    // Makes sure values inserted in LL are valid, meaning the code and pass. Checks to make sure code and passengers match the arrays; only used for testing
    bool codeAndPassCheckViaArrayAndLLAtTail(int arr1[], int arr2[], int size){
        Railroad r = Railroad();
        // we insert at head
        for(int i=0; i<size-1; i++){
            r.extendAtTail(arr1[i], arr2[i]);
        }
        // now we check values using the LL
        bool valid = true;
        Station *temp = r.m_head;
        int i = 0;
        while(temp && (i>=0 && i<=size-1)){
            // cout << "WHILE LOOP code: " << temp->m_code << "\t\tpass: " << temp->m_passengers << endl;
            // cout << "FOR LOOP   code: " << arr1[i] << "\t\tpass: " << arr2[i] << endl;
            if(valid){
                if(temp->m_code != arr1[i] || temp->m_passengers != arr2[i]){
                    valid = false;
                }
            }
            // we iterate both for the array and the LL
            temp = temp->m_next;
            i += 1;
        }
        return (valid && temp == nullptr);
    }
    // check if code exists using the helper function I made called stationAlreadyExists, use extendAtHead(...)
    // this is also with the assumption that the code and pass are valid. If either is not valid, it won't exist
    bool doesStationExist(int code, int pass){
        Railroad r = Railroad();

        if(testConstructor()){
            bool valid = r.extendAtHead(code, pass);
            if(valid){
                if(r.stationAlreadyExists(code)){
                    return true;
                }
            }
        }
        return false;
    }





    // *****Think about testing insertion of 300 nodes for insertAt"Head"/"Tail" *****
    bool testOneStationInsertionAtHeadNormalCode(){
        Railroad r = Railroad();
        int code = 5;   // needs to be at least 1
        int passenger = 20; // since we're testing code, we can make passenger valid
        // at this point all the preconditions must be true
        
        // here instead of writting that long if statement checking the head, tail, numStations, I can just call the function that does it for me for this exact scenatio
        if(testConstructor()){
            bool isInserted = r.extendAtHead(code, passenger);
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getStationCode() == code && r.m_tail->getStationCode() == code){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtHeadEdgeCode(){
        Railroad r = Railroad();
        int code = 1;   // needs to be at least 1, this becomes the edge case because it is just past the unallowed value
        int passenger = 20; // same, we're testing code so ignore passenger
        // at this point all the preconditions must be true

        // same thing, I just call the function that tests for it
        if(testConstructor()){
            bool isInserted = r.extendAtHead(code, passenger);
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getStationCode() == code && r.m_tail->getStationCode() == code){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtHeadErrorCode(){
        Railroad r = Railroad();
        int code = -5;   // needs to be at least 1, but we'll do -5
        int passenger = 20; // again, since we're not testing this we can make it valid
        // at this point all the preconditions must be true

        // same thing, I just call the function that tests for it
        if(testConstructor()){
            bool isInserted = r.extendAtHead(code, passenger);
            if(isInserted == false && r.m_head == nullptr && r.m_tail == nullptr && r.m_numStations == 0){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtHeadNormalPassenger(){
        Railroad r = Railroad();
        int code = 5;   // since we're testing passenger, we'll make this valid
        int passenger = 20;   // needs to be at least 0 to be valid (hence the DEFNUMPASS constant)
        
        // at this point all the preconditions must be true
        // we test them using the function
        if(testConstructor()){
            bool isInserted = r.extendAtHead(code, passenger);  // this should be inserted because normal case passenger
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getNumPassegers() == passenger && r.m_tail->getNumPassegers() == passenger){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtHeadEdgePassenger(){
        Railroad r = Railroad();
        int code = 5;   // valid code
        // we'll make it 10, the min, also should be valid
        int passenger = 10;   // needs to be at least 0 to be valid (hence the DEFNUMPASS constant)

        // at this point all the preconditions must be true
        // we test them using the function
        if(testConstructor()){
            bool isInserted = r.extendAtHead(code, passenger);  // this should be inserted because edge case passenger
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getNumPassegers() == passenger && r.m_tail->getNumPassegers() == passenger){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtHeadErrorPassenger(){
        Railroad r = Railroad();
        int code = 5;   // valid
        int passenger = -20;   // we'll make this -20 since we want an invalid value
        
        // at this point all the preconditions must be true
        // we test them using the function
        if(testConstructor()){
            bool isInserted = r.extendAtHead(code, passenger);  // this should not be inserted because invalid pass
            if(isInserted == false && r.m_head == nullptr && r.m_tail == nullptr && r.m_numStations == 0){
                return true;
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtHeadNormalCode(){
        // my definition of multiple in this case is 300 stations
        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtHead(code, pass);
            }
            if(r.m_numStations == size-1 && r.m_head->m_code == size-1 && r.m_tail->m_code == 1){   // we're testing code, so we don't need to worry abt passengers
                int arr1[300] = {0};
                int arr2[300] = {0};
                for(int i=0; i<size-1; i++){
                    arr1[i] = i+1;
                    arr2[i] = (i+1)*2;
                }
                // for(int i=0; i<size-1; i++){
                //     cout << "code: " << arr1[i] << "\t\tpass: " << arr2[i] << endl;
                // }

                // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
                // then the if statement below returns true 
                if(codeAndPassCheckViaArrayAndLLAtHead(arr1, arr2, size)){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtHeadErrorCode(){
        // no need for edge case because all code can't be the edge case, 1, this is because you can only have unique code values
        // so we'll ignore that case, and move to error, where some insertions will not work and some will work
        // NOTE, for error case, I don't need 300 stations


        // multiple means 5 nodes
        Railroad r = Railroad();
        int code1 = -1, code2 = 2, code3 = -3, code4 = 4, code5 = -5;   // here we have 3 invalid codes, which are the odd negative values
        int pass1 = 11, pass2 = 12, pass3 = 13, pass4 = 14, pass5 = 15; // we leave as valid, because we are not testing this

        if(testConstructor()){
            bool valid1 = r.extendAtHead(code1, pass1);
            bool valid2 = r.extendAtHead(code2, pass2);
            bool valid3 = r.extendAtHead(code3, pass3);
            bool valid4 = r.extendAtHead(code4, pass4);
            bool valid5 = r.extendAtHead(code5, pass5);
            // since we know code1, 3 and 5 are all invalid code, we make sure they return false meaning the new head and tail will be code4 and code2
            if(valid1 == false && valid2 && valid3 == false && valid4 && valid5 == false && r.m_head->getStationCode() == code4 && r.m_tail->getStationCode() == code2 && r.m_numStations == 2){
                // since only 2 nodes were inserted, I dont need a whole array and the codeAndPassCheck... function

                // since we already checked their code, we now check their pass
                if(r.m_head->getNumPassegers() == pass4 && r.m_tail->getNumPassegers() == pass2){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtHeadNormalPassenger(){
        // multiple is 300 stations

        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtHead(code, pass);
            }

            // I still check for code in the if statement below because it has to be unique and that is still important
            if(r.m_numStations == size-1 && r.m_head->m_code == size-1 && r.m_tail->m_code == 1 && r.m_head->m_passengers == (size-1)*2 && r.m_tail->m_passengers == 2){

                // the array and codeAndPassCheck... function stays the same because we still have 5 nodes
                int arr1[300] = {0};
                int arr2[300] = {0};
                for(int i=0; i<size-1; i++){
                    arr1[i] = i+1;
                    arr2[i] = (i+1)*2;
                }

                // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
                // then the if statement below returns true 
                if(codeAndPassCheckViaArrayAndLLAtHead(arr1, arr2, size)){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtHeadEdgePassenger(){
        // in this case I can make all the passengers the same thing cause it's not unique
        Railroad r = Railroad();

        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = 0;
                r.extendAtHead(code, pass);
            }
            // I still check for code in the if statement below because it has to be unique and that is still important
            if(r.m_numStations == size-1 && r.m_head->m_code == size-1 && r.m_tail->m_code == 1 && r.m_head->m_passengers == 0 && r.m_tail->m_passengers == 0){

                // the array and codeAndPassCheck... function stays the same because we still have 5 nodes that are still valid, for edge case or normal case
                int arr1[300] = {0};
                int arr2[300] = {0};
                for(int i=0; i<size-1; i++){
                    arr1[i] = i+1;
                    arr2[i] = (i+1)*2;
                }

                // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
                // then the if statement below returns true
                if(codeAndPassCheckViaArrayAndLLAtHead(arr1, arr2, size)){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtHeadErrorPassenger(){
        Railroad r = Railroad();
        int code1 = 1, code2 = 2, code3 = 3, code4 = 4, code5 = 5;  // we are not testing for code so we leave it valid
        int pass1 = -11, pass2 = 12, pass3 = -13, pass4 = 14, pass5 = -15;    // make 3 all invalid

        if(testConstructor()){
            // valid1, 3, and 5 should be false, cause invalid pass
            bool valid1 = r.extendAtHead(code1, pass1);
            bool valid2 = r.extendAtHead(code2, pass2);
            bool valid3 = r.extendAtHead(code3, pass3);
            bool valid4 = r.extendAtHead(code4, pass4);
            bool valid5 = r.extendAtHead(code5, pass5);

            // Only valid2 and valid4 should be true cause they are the only ones with valid passengers
            if(valid1 == false && valid2 && valid3 == false && valid4 && valid5 == false && r.m_numStations == 2 &&
                r.m_head->getStationCode() == code4 && r.m_head->getNumPassegers() == pass4 && 
                r.m_tail->getStationCode() == code2 && r.m_tail->getNumPassegers() == pass2
            ){
                // since we have alredy checked the code and passengers of the only inserted nodes, we then return true
                return true;
            }
        }
        return false;
    }

    bool testOneStationInsertionAtTailNormalCode(){
        Railroad r = Railroad();
        int code = 5;   // needs to be at least 1
        int passenger = 20; // since we're testing code, we can make passenger valid
        // at this point all the preconditions must be true
        
        // here instead of writting that long if statement checking the head, tail, numStations, I can just call the function that does it for me for this exact scenatio
        if(testConstructor()){
            bool isInserted = r.extendAtTail(code, passenger);
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getStationCode() == code && r.m_tail->getStationCode() == code){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtTailEdgeCode(){
        Railroad r = Railroad();
        int code = 1;   // needs to be at least 1, this becomes the edge case because it is just past the unallowed value
        int passenger = 20; // same, we're testing code so ignore passenger
        // at this point all the preconditions must be true

        // same thing, I just call the function that tests for it
        if(testConstructor()){
            bool isInserted = r.extendAtTail(code, passenger);
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getStationCode() == code && r.m_tail->getStationCode() == code){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtTailErrorCode(){
        Railroad r = Railroad();
        int code = -5;   // needs to be at least 1, but we'll do -5
        int passenger = 20; // again, since we're not testing this we can make it valid
        // at this point all the preconditions must be true

        // same thing, I just call the function that tests for it
        if(testConstructor()){
            bool isInserted = r.extendAtTail(code, passenger);
            if(isInserted == false && r.m_head == nullptr && r.m_tail == nullptr && r.m_numStations == 0){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtTailNormalPassenger(){
        Railroad r = Railroad();
        int code = 5;   // since we're testing passenger, we'll make this valid
        int passenger = 20;   // needs to be at least 0 to be valid (hence the DEFNUMPASS constant)
        
        // at this point all the preconditions must be true
        // we test them using the function
        if(testConstructor()){
            bool isInserted = r.extendAtTail(code, passenger);  // this should be inserted because normal case passenger
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getNumPassegers() == passenger && r.m_tail->getNumPassegers() == passenger){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtTailEdgePassenger(){
        Railroad r = Railroad();
        int code = 5;   // valid code
        // we'll make it 10, the min, also should be valid
        int passenger = 10;   // needs to be at least 0 to be valid (hence the DEFNUMPASS constant)

        // at this point all the preconditions must be true
        // we test them using the function
        if(testConstructor()){
            bool isInserted = r.extendAtTail(code, passenger);  // this should be inserted because edge case passenger
            if(isInserted && r.m_head && r.m_tail && r.m_numStations == 1 && r.m_head->getNumPassegers() == passenger && r.m_tail->getNumPassegers() == passenger){
                return true;
            }
        }
        return false;
    }
    bool testOneStationInsertionAtTailErrorPassenger(){
        Railroad r = Railroad();
        int code = 5;   // valid
        int passenger = -20;   // we'll make this -20 since we want an invalid value
        
        // at this point all the preconditions must be true
        // we test them using the function
        if(testConstructor()){
            bool isInserted = r.extendAtTail(code, passenger);  // this should not be inserted because invalid pass
            if(isInserted == false && r.m_head == nullptr && r.m_tail == nullptr && r.m_numStations == 0){
                return true;
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtTailNormalCode(){
        // my definition of multiple in this case is 5 stations
        Railroad r = Railroad();

        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                int arr1[300] = {0};
                int arr2[300] = {0};
                for(int i=0; i<size-1; i++){
                    arr1[i] = i+1;
                    arr2[i] = (i+1)*2;
                }
                // for(int i=0; i<size-1; i++){
                //     cout << "code: " << arr1[i] << "\t\tpass: " << arr2[i] << endl;
                // }

                // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
                // then the if statement below returns true 
                if(codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size)){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtTailErrorCode(){
        // no need for edge case because all code can't be the edge case, 1, this is because you can only have unique code values
        // so we'll ignore that case, and move to error, where some insertions will not work and some will work
        

        // multiple means 5 nodes
        Railroad r = Railroad();
        int code1 = -1, code2 = 2, code3 = -3, code4 = 4, code5 = -5;   // here we have 3 invalid codes, which are the odd negative values
        int pass1 = 11, pass2 = 12, pass3 = 13, pass4 = 14, pass5 = 15; // we leave as valid, because we are not testing this

        if(testConstructor()){
            bool valid1 = r.extendAtTail(code1, pass1);
            bool valid2 = r.extendAtTail(code2, pass2);
            bool valid3 = r.extendAtTail(code3, pass3);
            bool valid4 = r.extendAtTail(code4, pass4);
            bool valid5 = r.extendAtTail(code5, pass5);
            // since we know code1, 3 and 5 are all invalid code, we make sure they return false meaning the new head and tail will be code4 and code2
            if(valid1 == false && valid2 && valid3 == false && valid4 && valid5 == false && r.m_head->getStationCode() == code2 && r.m_tail->getStationCode() == code4 && r.m_numStations == 2){
                // since only 2 nodes were inserted, I dont need a whole array and the codeAndPassCheck... function

                // since we already checked their code, we now check their pass
                if(r.m_head->getNumPassegers() == pass2 && r.m_tail->getNumPassegers() == pass4){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtTailNormalPassenger(){
        // multiple is 5 stations

        Railroad r = Railroad();

        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            // I still check for code in the if statement below because it has to be unique and that is still important
            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1 && r.m_head->m_passengers == 2 && r.m_tail->m_passengers == (size-1)*2){

                // the array and codeAndPassCheck... function stays the same because we still have 300 nodes
                int arr1[300] = {0};
                int arr2[300] = {0};
                for(int i=0; i<size-1; i++){
                    arr1[i] = i+1;
                    arr2[i] = (i+1)*2;
                }
            
                // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
                // then the if statement below returns true 
                if(codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size)){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtTailEdgePassenger(){
        // in this case I can make all the passengers the same thing cause it's not unique


        Railroad r = Railroad();
        int code1 = 1, code2 = 2, code3 = 3, code4 = 4, code5 = 5;  // we are not testing for code so we leave it valid
        int pass1 = 0, pass2 = 0, pass3 = 0, pass4 = 0, pass5 = 0; // I make them all the default, 10 which is the edge case

        if(testConstructor()){
            // should all be true, cause valid pass
            bool valid1 = r.extendAtTail(code1, pass1);
            bool valid2 = r.extendAtTail(code2, pass2);
            bool valid3 = r.extendAtTail(code3, pass3);
            bool valid4 = r.extendAtTail(code4, pass4);
            bool valid5 = r.extendAtTail(code5, pass5);

            // I still check for code in the if statement below because it has to be unique and that is still important
            if(valid1 && valid2 && valid3 && valid4 && valid5 && 
                r.m_head->getStationCode() == code1 && r.m_tail->getStationCode() == code5 && r.m_numStations == 5 &&
                r.m_head->getNumPassegers() == pass1 && r.m_tail->getNumPassegers() == pass5
            ){

                // the array and codeAndPassCheck... function stays the same because we still have 5 nodes that are still valid, for edge case or normal case
                int arr1[] = {code1, code2, code3, code4, code5};
                int arr2[] = {pass1, pass2, pass3, pass4, pass5};
                int size = 5;   // since we're only inserting 5 nodes

                // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
                // then the if statement below returns true 
                if(codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size)){
                    return true;
                }
            }
        }
        return false;
    }
    bool testMultipleStationInsertionAtTailErrorPassenger(){
        Railroad r = Railroad();
        int code1 = 1, code2 = 2, code3 = 3, code4 = 4, code5 = 5;  // we are not testing for code so we leave it valid
        int pass1 = -11, pass2 = 12, pass3 = -13, pass4 = 14, pass5 = -15;    // make 3 all invalid

        if(testConstructor()){
            // valid1, 3, and 5 should be false, cause invalid pass
            bool valid1 = r.extendAtTail(code1, pass1);
            bool valid2 = r.extendAtTail(code2, pass2);
            bool valid3 = r.extendAtTail(code3, pass3);
            bool valid4 = r.extendAtTail(code4, pass4);
            bool valid5 = r.extendAtTail(code5, pass5);

            // Only valid2 and valid4 should be true cause they are the only ones with valid passengers
            if(valid1 == false && valid2 && valid3 == false && valid4 && valid5 == false && r.m_numStations == 2 &&
                r.m_head->getStationCode() == code2 && r.m_head->getNumPassegers() == pass2 && 
                r.m_tail->getStationCode() == code4 && r.m_tail->getNumPassegers() == pass4
            ){
                // since we have alredy checked the code and passengers of the only inserted nodes, we then return true
                return true;
            }
        }
        return false;
    }

    bool testDuplicateValidCodeNormal(){
        Railroad r = Railroad();
        if(testConstructor()){
            int code1 = 5, code2 = 5;   // make them valid, keep in mind, codes are unique, only the first code should be created not the second
            int pass1 = 10, pass2 = 20; // we make these valid cause we're not testing them

            // only one should be inserted so the head should be the tail
            if(r.extendAtHead(code1, pass1) && r.extendAtHead(code2, pass2) == false){  // since code1 already exists code2 should return false
                if(r.m_head->getStationCode() == code1 && r.m_head->getNumPassegers() == pass1 && 
                r.m_tail->getStationCode() == code1 && r.m_tail->getNumPassegers() == pass1 && r.m_numStations == 1
            ){
                return true;
                }
            }
        }
        return false;
    }
    bool testDuplicateValidCodeEdge(){
        Railroad r = Railroad();
        if(testConstructor()){
            int code1 = 1, code2 = 1;   // make them valid, keep in mind, codes are unique, only the first code should be created not the second
            int pass1 = 10, pass2 = 20; // we make these valid cause we're not testing them

            // only one should be inserted so the head should be the tail
            if(r.extendAtHead(code1, pass1) && r.extendAtHead(code2, pass2) == false){  // since code1 already exists code2 should return false
                if(r.m_head->getStationCode() == code1 && r.m_head->getNumPassegers() == pass1 && 
                r.m_tail->getStationCode() == code1 && r.m_tail->getNumPassegers() == pass1 && r.m_numStations == 1
            ){
                return true;
                }
            }
        }
        return false;
    }
    bool testDuplicateValidCodeError(){
        Railroad r = Railroad();
        if(testConstructor()){
            int code1 = -1, code2 = -1;   // make them invalid
            int pass1 = 10, pass2 = 20; // we make these valid cause we're not testing them

            // none should be inserted bc invalid codes
            if(r.extendAtHead(code1, pass1) == false && r.extendAtHead(code2, pass2) == false){
                if(r.m_head == nullptr && r.m_tail == nullptr && r.m_numStations == 0){
                    return true;
                }
            }
        }
        return false;
    }

    // test setNumPassengers(...). Use normal code and normal passenger, we also insert at head
    bool testSetNumPassNormalCase(){
        Railroad r = Railroad();
        if(testConstructor()){
            int code = 1, pass = 1;
            bool valid = r.extendAtHead(code, pass);
            if(valid){
                if(doesStationExist(code, pass)){   // now we call the helper test function, which goes in the LL and returns true if it finds the target node
                    return true;
                }
            }
        }
        return false;
    }
    bool testSetNumPassEdgeCase(){
        Railroad r = Railroad();
        if(testConstructor()){
            int code = 1, pass = 0;
            bool valid = r.extendAtHead(code, pass);
            if(valid){
                if(doesStationExist(code, pass)){   // now we call the helper test function, which goes in the LL and returns true if it finds the target node
                    return true;
                }
            }
        }
        return false;
    }
    bool testSetNumPassErrorCase(){
        Railroad r = Railroad();
        if(testConstructor()){
            int code = 1, pass = -1;
            bool valid = r.extendAtHead(code, pass);
            if(valid == false){
                // since we never actually added it to the LL, doesStationExist should return false
                if(doesStationExist(code, pass) == false){   // now we call the helper test function, which goes in the LL and returns true if it finds the target node
                    return true;
                }
            }
        }
        return false;
    }

    // testing makeRoute, with extendAtTail(...) insertion
    bool testMakeRouteNormal(){
        // testing makeRoute with multiple nodes

        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(1, NORTH);
                    pair <int, DIRECTION> pair2(10, WEST);
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4};
                    return (r.makeRoute(ls1));
                }
            }
        }
        return false;
    }
    bool testMakeRouteError1(){
        Railroad r = Railroad();
        // no insertions for this one
        if(testConstructor()){
            if(r.m_head == nullptr && r.m_tail == nullptr && r.m_numStations == 0){
                pair <int, DIRECTION> pair1(1, NORTH);
                pair <int, DIRECTION> pair2(10, WEST);
                pair <int, DIRECTION> pair3(12, EAST);
                pair <int, DIRECTION> pair4(6, NONE);
                list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4};
                // cout << "ENDED UP HERE" << endl;
                return (!r.makeRoute(ls1));
            }
        }
        return false;
    }    // no insertions
    bool testMakeRouteError2Part1(){
        // testing with multiple insertions as well, multple as in 300 Stations

        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(1, NORTH);
                    pair <int, DIRECTION> pair2(10, NONE);  // having NONE in the middle of the pairs is not allowed, because of this the makeRoute function should return false
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4};
                    // cout << "ENDED UP HERE" << endl;
                    return (!r.makeRoute(ls1));
                }
            }
        }
        return false;
    }    // insertions but invalid pair
    bool testMakeRouteError2Part2(){
        // testing with multiple insertions as well, multple as in 300 Stations

        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(500, NORTH);    // there is no station with the code of 500 in the LL (only 1-300 inclusive), therefore makeRoute returns false
                    pair <int, DIRECTION> pair2(10, WEST);
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4};
                    // cout << "ENDED UP HERE" << endl;
                    return (!r.makeRoute(ls1));
                }
            }
        }
        return false;

    }    // insertions but first pair is not in LL
    bool testMakeRouteError2Part3(){
        // testing makeRoute with multiple nodes

        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(1, NORTH);
                    pair <int, DIRECTION> pair2(10, WEST);
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4};
                    if(r.makeRoute(ls1)){
                        // I am testing to see what happens when I override a link
                        // i make sure it's the same m_codes
                        pair <int, DIRECTION> pair5(1, NORTH);
                        pair <int, DIRECTION> pair6(10, WEST);
                        pair <int, DIRECTION> pair7(12, EAST);
                        pair <int, DIRECTION> pair8(6, NONE);
                        list < pair<int, DIRECTION>> ls2 = {pair5, pair6, pair7, pair8};
                        // cout << "ENDED UP HERE" << endl;
                        return (!r.makeRoute(ls2));
                    }
                }
            }
        }
        return false;
    }    // insertions but overiding existing link

    // testing travel, with extendAtTail(...) insertion
    bool testTravelNormal(){
        // NOTE to programmer and tester(s): This function adds the total passengers for the ROUTES, not for the entire LL

        // travel with multiple nodes -> 300 stations
        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(1, NORTH);
                    pair <int, DIRECTION> pair2(10, WEST);
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4};
                    if(r.makeRoute(ls1)){
                        int passengersInLinks = r.travel(ls1);  // the score the travel function gives us
                        int actualPassengersInLinks = 0;
                        // we increment the number of passengers in those stations
                        actualPassengersInLinks += r.returnStation(1)->getNumPassegers();
                        actualPassengersInLinks += r.returnStation(10)->getNumPassegers();
                        actualPassengersInLinks += r.returnStation(12)->getNumPassegers();
                        actualPassengersInLinks += r.returnStation(6)->getNumPassegers();
                        // cout << "ENDED UP HERE" << endl;
                        return (passengersInLinks == actualPassengersInLinks);
                    }
                }
            }
        }
        return false;
    }
    bool testTravelError(){
        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(1, NORTH);
                    pair <int, DIRECTION> pair2(10, NONE);  // having NONE in the middle of the pairs is not allowed, because of this the makeRoute function should return false
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4};
                    // cout << "ENDED UP HERE" << endl;
                    if(!r.makeRoute(ls1)){
                        // since we know we never actually made the pairs, traveling should return -1 because th pair was never made
                        int passengersInLinks = r.travel(ls1);
                        if(passengersInLinks == -1){
                            // cout << "ENDED UP HERE" << endl;
                            return true;    // the expected value to be returned here is -1
                        }
                    }
                }
            }
        }
        return false;
    }


    // test removeStation(...). Use normal code and normal passenger, we also insert at tail
    bool testRemoveMultipleInsertionsNormal(){
        // my definition of multiple in this case is 300 stations
        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(1, NORTH);
                    pair <int, DIRECTION> pair2(10, WEST);
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(250, SOUTH);
                    pair <int, DIRECTION> pair5(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4, pair5};
                    if(r.makeRoute(ls1)){
                        // let's remove in the middle; let's remove node 250. This deletion will also remove the east link from node 12 to ndoe 250
                        bool isDeleted = r.removeStation(250);
                        // we now make sure node 250 doesn't exist and node12's east pointer now points to nullptr
                        // cout << "ENDED UP HERE" << endl;
                        if(isDeleted && r.stationAlreadyExists(250) == false && r.returnStation(12)->m_east == nullptr){
                            return true;
                        }
                    }
                }
            }
        }
        return false;
    }
    bool testRemoveMultipleInsertionsEdge(){
        // deleting the first node, m_head, this is an edge case and it should work
        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    pair <int, DIRECTION> pair1(1, NORTH);
                    pair <int, DIRECTION> pair2(10, WEST);
                    pair <int, DIRECTION> pair3(12, EAST);
                    pair <int, DIRECTION> pair4(250, SOUTH);
                    pair <int, DIRECTION> pair5(6, NONE);
                    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4, pair5};
                    if(r.makeRoute(ls1)){
                        // removing the head, there's nothing pointing to it so nothing else happens
                        bool isDeleted = r.removeStation(1);
                        // we now make sure node 250 doesn't exist and node12's east pointer now points to nullptr
                        // cout << "ENDED UP HERE" << endl;
                        if(isDeleted && r.stationAlreadyExists(1) == false){
                            return true;
                        }
                    }
                }
            }
        }
        return false;
    }   // the edge case will be removing the first node in the LL
    bool testRemoveMultipleInsertionsError(){
        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                if(testMultipleStationInsertionAtTailNormalCode()){
                    bool isDeleted = r.removeStation(400);  // a non existing station
                    // cout << "ENDED UP HERE" << endl;
                    if(isDeleted == false && r.m_numStations == size-1){    // isDeleted should be false and the number of stations should stil be the same
                        return true;
                    }
                }
            }
        }
        return false;
    }  // removing a non-existing Station
    
    // testing overloaded assignment operator (OAO), using tail insertion
    bool testOAONormal(){
        Railroad r = Railroad();
        Railroad r2 = Railroad();   // for r2's values you can start code at 1 as well but do pass = i*3, use arrays as well


        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            for(int i=1; i<size; i++){
                int code = i, pass = i*3;
                r2.extendAtTail(code, pass);
            }

            int arr1[300] = {0};
            int arr2[300] = {0};
            int arr3[300] = {0};
            int arr4[300] = {0};
            for(int i=0; i<size-1; i++){
                arr1[i] = i+1;
                arr2[i] = (i+1)*2;
            }
            for(int i=0; i<size-1; i++){
                arr3[i] = i+1;
                arr4[i] = (i+1)*3;
            }
            // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
            // then the if statement below returns true 
            if(codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size) && codeAndPassCheckViaArrayAndLLAtTail(arr3, arr4, size)){
                if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1 && 
                    r2.m_numStations == size-1 && r2.m_head->m_code == 1 && r.m_tail->m_code == size-1
                ){
                    // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                    // I make sure I call it on both sets of arrays
                    
                    // now I call the OAO
                    r2 = r; // I make the values of r2 the hold the values of r

                    // cout << "ENDED UP HERE" << endl;

                    // now I check the values again, this time both should be the same; more specifically, I check the passengers, cause that's what rlly changes
                    if(r2.m_head->m_passengers == r.m_head->m_passengers && r2.m_tail->m_passengers == r.m_tail->m_passengers && r2.m_numStations == r.m_numStations){
                        // now I need to check the pointers
                        Station *rTemp = r.m_head;
                        Station *r2Temp = r2.m_head;
                        bool alwaysValid = true;

                        while(rTemp && r2Temp){ // as long as both are true
                            if(alwaysValid){    // as long as this is always true
                                if((rTemp->m_code != r2Temp->m_code) || (rTemp->m_passengers != r2Temp->m_passengers) || 
                                (rTemp->m_north != r2Temp->m_north) || (rTemp->m_east != r2Temp->m_east) || 
                                (rTemp->m_south != r2Temp->m_south) || (rTemp->m_west != r2Temp->m_west) || 
                                (rTemp == r2Temp)
                                ){
                                    alwaysValid = false;
                                }
                            }
                            // if(rTemp == r2Temp){
                            //     cout << "rTemp memory: " << rTemp << "\t\tr2Temp: " << r2Temp << endl;
                            // }
                            rTemp = rTemp->m_next;
                            r2Temp = r2Temp->m_next;
                        }
                        if(!rTemp && !r2Temp && alwaysValid){
                            return true;
                        }
                    }
                }
                return true;
            }
        }
        return false;
    }
    bool testOAOEdge1(){
        Railroad r = Railroad();
        Railroad r2 = Railroad();   // for r2's values you can start code at 1 as well but do pass = i*3, use arrays as well


        if(testConstructor()){
            int size = 2;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            for(int i=1; i<size+1; i++){
                int code = i, pass = i*3;
                r2.extendAtTail(code, pass);
            }

            int arr1[1] = {0};
            int arr2[1] = {0};
            int arr3[2] = {0};
            int arr4[2] = {0};
            for(int i=0; i<size-1; i++){
                arr1[i] = i+1;
                arr2[i] = (i+1)*2;
            }
            for(int i=0; i<size; i++){
                arr3[i] = i+1;
                arr4[i] = (i+1)*3;
            }
            // cout << "ENDED UP HERE" << endl;
            // cout << "r passengers:\t" << r.m_head->m_passengers << " " << r.m_tail->m_passengers << endl <<
            //         "r2 passengers:\t" << r2.m_head->m_passengers << " " << r2.m_tail->m_passengers << endl <<
            //         "r numPass:\t" << r.m_numStations << " r2 numPass:\t" << r2.m_numStations << endl << 
            //         boolalpha << codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size) << "\t" << endl << 
            //         codeAndPassCheckViaArrayAndLLAtTail(arr3, arr4, size+1) << 
            // endl;
            if(r.m_head->m_passengers == r.m_tail->m_passengers && r.m_head->m_passengers == 2 && r.m_numStations == 1 && 
                r2.m_head->m_passengers == 3 && r2.m_tail->m_passengers == 6 && r2.m_numStations == 2 &&
                codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size) && codeAndPassCheckViaArrayAndLLAtTail(arr3, arr4, size+1)
            ){
                // calling OAO
                r = r2; // r should now have two stations
                // cout << "ENDED UP HERE TOO" << endl;
                if(r.m_numStations == r2.m_numStations && r.m_numStations == 2 && 
                    r.m_head->m_code == r2.m_head->m_code && r.m_head->m_code == 1 && 
                    r.m_tail->m_code == r2.m_tail->m_code && r.m_tail->m_code == 2 && 
                    r.m_head->m_passengers == r2.m_head->m_passengers && r.m_head->m_passengers == 3 && 
                    r.m_tail->m_passengers == r2.m_tail->m_passengers && r.m_tail->m_passengers == 6 &&
                    r.m_head != r2.m_head && r.m_tail != r2.m_tail
                ){
                    return true;
                }
            }
        }
        return false;
    }    // the edge case here is one Railroad with 1 station and another with 2
    bool testOAOEdge2(){
        Railroad r = Railroad();

        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            int arr1[300] = {0};
            int arr2[300] = {0};
            for(int i=0; i<size-1; i++){
                arr1[i] = i+1;
                arr2[i] = (i+1)*2;
            }
            // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
            // then the if statement below returns true 
            if(codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size)){
                if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1 && r.m_tail->m_code == size-1){
                    // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid
                    // I make sure I call it on both sets of arrays
                    
                    // now I call the OAO
                    r = r;  // self assignment

                    // cout << "ENDED UP HERE" << endl;

                    // now I check the values again, this time both should be the same; more specifically, I check the passengers, cause that's what rlly changes
                    if(r.m_numStations == 300){
                        // now I need to check the pointers
                        Station *rTemp = r.m_head;
                        Station *r2Temp = r.m_head;
                        bool alwaysValid = true;

                        while(rTemp && r2Temp){ // as long as both are true
                            if(alwaysValid){    // as long as this is always true
                                if((rTemp->m_code != r2Temp->m_code) || (rTemp->m_passengers != r2Temp->m_passengers) || 
                                (rTemp->m_north != r2Temp->m_north) || (rTemp->m_east != r2Temp->m_east) || 
                                (rTemp->m_south != r2Temp->m_south) || (rTemp->m_west != r2Temp->m_west) || 
                                (rTemp != r2Temp)   // the mem locations should be the same, cause self assignment
                                ){
                                    alwaysValid = false;
                                }
                            }
                            // if(rTemp != r2Temp){
                            //     cout << "rTemp memory: " << rTemp << "\t\tr2Temp: " << r2Temp << endl;
                            // }
                            rTemp = rTemp->m_next;
                            r2Temp = r2Temp->m_next;
                        }
                        // cout << "ENDED UP HERE TOO" << endl;
                        if(!rTemp && !r2Temp && alwaysValid){
                            return true;
                        }
                    }
                }
            }
        }
        return false;
    }   // testing for self assignment. There is no error case, 'cause the function always returns a pointer value, whether nullptr or actual memory location

    // testing copy constructor (CC) using tail insertion
    bool testCCNormal(){
        Railroad r = Railroad();


        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }

            int arr1[300] = {0};
            int arr2[300] = {0};
            for(int i=0; i<size-1; i++){
                arr1[i] = i+1;
                arr2[i] = (i+1)*2;
            }
            // if the first node in the LL has a code of code1 and the passenger of pass1, and second node in LL has code2 and pass2, ...
            // then the if statement below returns true 
            if(codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size)){
                // Railroad r2 = Railroad(r);    // calling CC
                Railroad r2 = r;    // this works too
                if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1 && 
                    r2.m_numStations == size-1 && r2.m_head->m_code == 1 && r.m_tail->m_code == size-1
                ){
                    // the if statement above checks basic stuff

                    // now I check the values again, this time both should be the same; more specifically, I check the passengers, cause that's what rlly changes
                    if(r2.m_head->m_passengers == r.m_head->m_passengers && r2.m_tail->m_passengers == r.m_tail->m_passengers && r2.m_numStations == r.m_numStations &&
                        r2.m_head->m_code == r.m_head->m_code && r2.m_tail->m_code == r.m_tail->m_code
                    ){
                        Station *rTemp = r.m_head;
                        Station *r2Temp = r2.m_head;
                        bool alwaysValid = true;

                        while(rTemp && r2Temp){ // as long as both are true
                            if(alwaysValid){    // as long as this is always true
                                if((rTemp->m_code != r2Temp->m_code) || (rTemp->m_passengers != r2Temp->m_passengers) || 
                                (rTemp->m_north != r2Temp->m_north) || (rTemp->m_east != r2Temp->m_east) || 
                                (rTemp->m_south != r2Temp->m_south) || (rTemp->m_west != r2Temp->m_west) || 
                                (rTemp == r2Temp)
                                ){
                                    alwaysValid = false;
                                }
                            }
                            // if(rTemp == r2Temp){
                            //     cout << "rTemp memory: " << rTemp << "\t\tr2Temp: " << r2Temp << endl;
                            // }
                            rTemp = rTemp->m_next;
                            r2Temp = r2Temp->m_next;
                        }
                        if(!rTemp && !r2Temp && alwaysValid){
                            return true;
                        }
                    }
                }
            }
        }
        return false;
    }
    bool testCCEdge(){
        // copying one lement
        Railroad r = Railroad();


        if(testConstructor()){
            int size = 2;
            for(int i=1; i<size; i++){  // adding one element
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            if(r.m_head->m_passengers == r.m_tail->m_passengers && r.m_head->m_passengers == 2 && r.m_numStations == 1){
                int arr1[1] = {0};
                int arr2[1] = {0};
                for(int i=0; i<size-1; i++){
                    arr1[i] = i+1;
                    arr2[i] = (i+1)*2;
                }
                if(codeAndPassCheckViaArrayAndLLAtTail(arr1, arr2, size)){
                    Railroad r2 = r;
                    Station *rTemp = r.m_head;
                    Station *r2Temp = r2.m_head;
                    bool alwaysValid = true;

                    while(rTemp && r2Temp){ // as long as both are true
                        if(alwaysValid){    // as long as this is always true
                            if((rTemp->m_code != r2Temp->m_code) || (rTemp->m_passengers != r2Temp->m_passengers) || 
                            (rTemp->m_north != r2Temp->m_north) || (rTemp->m_east != r2Temp->m_east) || 
                            (rTemp->m_south != r2Temp->m_south) || (rTemp->m_west != r2Temp->m_west) || 
                            (rTemp == r2Temp)
                            ){
                                alwaysValid = false;
                            }
                        }
                        // if(rTemp == r2Temp){
                        //     cout << "rTemp memory: " << rTemp << "\t\tr2Temp: " << r2Temp << endl;
                        // }
                        rTemp = rTemp->m_next;
                        r2Temp = r2Temp->m_next;
                    }
                    if(!rTemp && !r2Temp && alwaysValid){
                        return true;
                    }
                }

            }


        }



        return false;
    }

    bool f(){
        // my definition of multiple in this case is 300 stations
        Railroad r = Railroad();
        if(testConstructor()){
            int size = 301;
            for(int i=1; i<size; i++){
                int code = i, pass = i*2;
                r.extendAtTail(code, pass);
            }
            if(r.m_numStations == size-1 && r.m_head->m_code == 1 && r.m_tail->m_code == size-1){
                // call normal multiple tail insertion because that's exactly what I'll be doing here. I also call it to make sure the values are valid

                for(int i=1; i<size; i++){
                    r.removeStation(i);
                }
                
                cout << "The Number of stations: " << r.m_numStations << endl;

            }
        }
        return false;

        
    }


};



int main(){
    /*
    Railroad aNetwork;
    for (int i=1;i<10;i++)
        aNetwork.extendAtTail(i,i*2);
    cout << "Create a route [(2,NORTH),(5,SOUTH),(8,NONE)]\n\n";
    list<pair<int,DIRECTION>> aRoute;
    aRoute.push_back(pair<int,DIRECTION>(2,NORTH));
    aRoute.push_back(pair<int,DIRECTION>(5,SOUTH));
    aRoute.push_back(pair<int,DIRECTION>(8,NONE));
    aNetwork.makeRoute(aRoute);
    cout << "Total travellers: " << aNetwork.travel(aRoute) << endl;
    cout << "\nDump of the list:\n\n";
    aNetwork.dump();
    cout << "\n\nRemove node 5.\n\n";
    aNetwork.removeStation(5);
    cout << "Removing node 5 invalidates the route passing through 5.\n\n";
    cout << "Total travellers: " << aNetwork.travel(aRoute) << endl;
    cout << "\nDump of the list:\n\n";
    aNetwork.dump();
    */

    /*
    Tester t;
    cout << "testConstructor ----- \033[45m" << boolalpha << t.testConstructor() << "\033[0m" << endl;
    cout << "testDestructor ----- \033[45m" << boolalpha << t.testDestructor() << "\033[0m" << endl << endl;

    cout << "testOneStationInsertionAtHeadNormalCode ----- \033[45m" << boolalpha << t.testOneStationInsertionAtHeadNormalCode() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtHeadEdgeCode ----- \033[45m" << boolalpha << t.testOneStationInsertionAtHeadEdgeCode() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtHeadErrorCode ----- \033[45m" << boolalpha << t.testOneStationInsertionAtHeadErrorCode() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtHeadNormalPassenger ----- \033[45m" << boolalpha << t.testOneStationInsertionAtHeadNormalPassenger() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtHeadEdgePassenger ----- \033[45m" << boolalpha << t.testOneStationInsertionAtHeadEdgePassenger() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtHeadErrorPassenger ----- \033[45m" << boolalpha << t.testOneStationInsertionAtHeadErrorPassenger() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtHeadNormalCode ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtHeadNormalCode() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtHeadErrorCode ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtHeadErrorCode() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtHeadNormalPassenger ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtHeadNormalPassenger() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtHeadEdgePassenger ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtHeadEdgePassenger() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtHeadErrorPassenger ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtHeadErrorPassenger() << "\033[0m" << endl << endl;
    
    cout << "testOneStationInsertionAtTailNormalCode ----- \033[45m" << boolalpha << t.testOneStationInsertionAtTailNormalCode() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtTailEdgeCode ----- \033[45m" << boolalpha << t.testOneStationInsertionAtTailEdgeCode() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtTailErrorCode ----- \033[45m" << boolalpha << t.testOneStationInsertionAtTailErrorCode() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtTailNormalPassenger ----- \033[45m" << boolalpha << t.testOneStationInsertionAtTailNormalPassenger() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtTailEdgePassenger ----- \033[45m" << boolalpha << t.testOneStationInsertionAtTailEdgePassenger() << "\033[0m" << endl;
    cout << "testOneStationInsertionAtTailErrorPassenger ----- \033[45m" << boolalpha << t.testOneStationInsertionAtTailErrorPassenger() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtTailNormalCode ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtTailNormalCode() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtTailErrorCode ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtTailErrorCode() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtTailNormalPassenger ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtTailNormalPassenger() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtTailEdgePassenger ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtTailEdgePassenger() << "\033[0m" << endl;
    cout << "testMultipleStationInsertionAtTailErrorPassenger ----- \033[45m" << boolalpha << t.testMultipleStationInsertionAtTailErrorPassenger() << "\033[0m" << endl << endl;
    
    cout << "testSetNumPassNormalCase ----- \033[45m" << boolalpha << t.testSetNumPassNormalCase() << "\033[0m" << endl;
    cout << "testSetNumPassEdgeCase ----- \033[45m" << boolalpha << t.testSetNumPassEdgeCase() << "\033[0m" << endl;
    cout << "testSetNumPassErrorCase ----- \033[45m" << boolalpha << t.testSetNumPassErrorCase() << "\033[0m" << endl << endl;
    
    cout << "testMakeRouteNormal ----- \033[45m" << boolalpha << t.testMakeRouteNormal() << "\033[0m" << endl;
    cout << "testMakeRouteError1 ----- \033[45m" << boolalpha << t.testMakeRouteError1() << "\033[0m" << endl;
    cout << "testMakeRouteError2Part1 ----- \033[45m" << boolalpha << t.testMakeRouteError2Part1() << "\033[0m" << endl;
    cout << "testMakeRouteError2Part2 ----- \033[45m" << boolalpha << t.testMakeRouteError2Part2() << "\033[0m" << endl;
    cout << "testMakeRouteError2Part3 ----- \033[45m" << boolalpha << t.testMakeRouteError2Part3() << "\033[0m" << endl << endl;
    
    cout << "testTravelNormal ----- \033[45m" << boolalpha << t.testTravelNormal() << "\033[0m" << endl;
    cout << "testTravelError ----- \033[45m" << boolalpha << t.testTravelError() << "\033[0m" << endl << endl;
    
    cout << "testRemoveMultipleInsertionsNormal ----- \033[45m" << boolalpha << t.testRemoveMultipleInsertionsNormal() << "\033[0m" << endl;
    cout << "testRemoveMultipleInsertionsEdge ----- \033[45m" << boolalpha << t.testRemoveMultipleInsertionsEdge() << "\033[0m" << endl;
    cout << "testRemoveMultipleInsertionsError ----- \033[45m" << boolalpha << t.testRemoveMultipleInsertionsError() << "\033[0m" << endl << endl;
    
    cout << "testOAONormal ----- \033[45m" << boolalpha << t.testOAONormal() << "\033[0m" << endl;
    cout << "testOAOEdge1 ----- \033[45m" << boolalpha << t.testOAOEdge1() << "\033[0m" << endl;
    cout << "testOAOEdge2 ----- \033[45m" << boolalpha << t.testOAOEdge2() << "\033[0m" << endl << endl;

    cout << "testCCNormal ----- \033[45m" << boolalpha << t.testCCNormal() << "\033[0m" << endl;
    cout << "testCCEdge ----- \033[45m" << boolalpha << t.testCCEdge() << "\033[0m" << endl;

*/
    Tester t;
    cout << "TESTING: " << t.f() << endl;

    return 0;
}




