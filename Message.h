#ifndef MESSAGE_H //if the Meassage_h not defined yet, keep reading
#define MESSAGE_H //define it

#include <string>
using namespace std;

struct Message //A struct is a box that groups several variables under one name
//so each message here would have an messageId, senderId , reveiverId, and its text
{
    int messageID;
    int senderID;
    int receiverID;
    string text;
};

#endif //end the if
