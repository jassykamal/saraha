#ifndef MESSAGE_H
#define MESSAGE_H

#include <string>
using namespace std;

struct Message
{
    int messageID;
    int senderID;
    int receiverID;
    string text;
};

#endif
