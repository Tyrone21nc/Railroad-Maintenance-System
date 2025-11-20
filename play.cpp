#include "railroad.h"


int main(){
    Railroad r1 = Railroad();

    // r1.extendAtHead(1, 20);
    // r1.extendAtHead(10, 20);
    // r1.extendAtHead(12, 40);
    // r1.extendAtHead(6, 18);
    // r1.extendAtHead(20, 14);
    // r1.extendAtHead(14, 19);
    // r1.extendAtHead(7, 99);
    // r1.dump();
    // extendAtHead() works fine, it inserts at the head
    r1.extendAtTail(10, 20);
    r1.extendAtTail(12, 40);
    r1.extendAtTail(6, 18);
    r1.extendAtTail(20, 14);
    r1.extendAtTail(14, 19);
    r1.extendAtTail(7, 99);
    r1.extendAtTail(1, 999);
    // r1.dump();
    // extendAtTail() works fine, it inserts at the tail as well
    // **good job**
    // cout << "ALL have been added" << endl;
    // cout << boolalpha << r1.removeStation(10) << endl;
    // r1.dump();
    // cout << boolalpha << r1.removeStation(6) << endl;
    // r1.dump();
    // cout << boolalpha << r1.removeStation(7) << endl;
    // r1.dump();
    // cout << boolalpha << r1.removeStation(14) << endl;
    // r1.dump();
    // cout << boolalpha << r1.removeStation(20) << endl;
    // r1.dump();
    // cout << boolalpha << r1.removeStation(12) << endl;
    // r1.dump();
    // remove function is good

    
    pair <int, DIRECTION> pair1(1, NORTH);   // station code and a direction
    pair <int, DIRECTION> pair2(10, SOUTH);
    pair <int, DIRECTION> pair3(12, SOUTH);
    pair <int, DIRECTION> pair4(6, SOUTH);
    pair <int, DIRECTION> pair5(20, NORTH);
    pair <int, DIRECTION> pair6(14, SOUTH);
    pair <int, DIRECTION> pair7(7, NORTH);
    pair <int, DIRECTION> pair8(9, EAST);
    pair <int, DIRECTION> pair9(11, NORTH);
    pair <int, DIRECTION> pair10(15, EAST);
    pair <int, DIRECTION> pair11(8, NONE);


    list < pair<int, DIRECTION>> ls1 = {pair1, pair2, pair3, pair4, pair5, pair6, pair7, pair8, pair9, pair10, pair11};
    cout << boolalpha << "The output of the function: " << r1.makeRoute(ls1) << endl;
    cout << "\n\n\n\n\n\n\n\n\n\n" << endl;
    r1.makeRoute(ls1);
    // r1.dump();
    cout << "total passengers: " << r1.travel(ls1);
    cout << "memory pair1: " << &pair1 << "  memory pair2: " << &pair2 << endl;

    // Railroad r2 = Railroad();
    // r2.extendAtTail(99, 99);
    // r2.extendAtTail(100, 99);
    // r2.extendAtTail(101, 99);
    // r2.extendAtTail(102, 99);
    // r2.extendAtTail(103, 99);
    // r2.extendAtTail(104, 99);
    // r2.extendAtTail(105, 99);

    



    return 0;
}
