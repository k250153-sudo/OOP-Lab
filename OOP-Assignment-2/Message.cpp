#pragma once
#include <iostream>
#include <string>
using namespace std;

class Message {
protected:
    string msgId, senderId, receiverId, content, timestamp;
    bool isRead;

public:
    Message() : msgId(""), senderId(""), receiverId(""), content(""), timestamp(""), isRead(false) {}
    Message(string mId, string sId, string rId, string c)
        : msgId(mId), senderId(sId), receiverId(rId), content(c), timestamp(""), isRead(false) {}
    Message(string mId, string sId, string rId, string c, string time)
        : msgId(mId), senderId(sId), receiverId(rId), content(c), timestamp(time), isRead(false) {}
    Message(const Message& m)
        : msgId(m.msgId), senderId(m.senderId), receiverId(m.receiverId),
          content(m.content), timestamp(m.timestamp), isRead(m.isRead) {}
    virtual ~Message() = default;
    virtual void readMessage() const = 0;

    string getMsgId()      const { return msgId;      }
    string getSenderId()   const { return senderId;   }
    string getReceiverId() const { return receiverId; }
    string getContent()    const { return content;    }
    bool   getIsRead()     const { return isRead;     }

    void   display() const {
        cout << "[" << timestamp << "] " << senderId << " -> " << receiverId << " : " << content << endl;
    }
    void   markAsRead()                        { isRead = true; }
    bool   isForUser(const string& uid)  const { return receiverId == uid; }
    string getPreview()                  const { return content.length() > 40 ? content.substr(0, 40) + "..." : content; }

    inline bool operator!() const { return content.empty(); }
};

class TextMessage : public Message {
public:
    TextMessage() : Message() {}
    TextMessage(string mId, string sId, string rId, string c) : Message(mId, sId, rId, c) {}
    TextMessage(string mId, string sId, string rId, string c, string time) : Message(mId, sId, rId, c, time) {}

    void readMessage() const override {
        cout << "[Msg " << msgId << " | " << senderId << " -> " << receiverId << "]: " << content << "\n";
    }
};

class VoiceMessage : public Message {
    int durationSecs;
public:
    VoiceMessage() : Message(), durationSecs(0) {}
    VoiceMessage(string mId, string sId, string rId, string c, int duration) : Message(mId, sId, rId, c), durationSecs(duration) {}

    void readMessage() const override {
        cout << "[Voice " << msgId << " | " << senderId << " -> " << receiverId << "]: " << durationSecs << " seconds.\n";
    }
};
