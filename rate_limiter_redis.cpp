#include <iostream>
#include <string>
#include <hiredis/hiredis.h>
#include <thread>
#include <chrono>
using namespace std;

string call_api(string ipAddress, string route, redisContext *context, int max_allowed_requests, int time_to_live) {
    string redis_key = ipAddress + route;
    redisReply *reply = (redisReply *)redisCommand(context, "GET %s", redis_key.c_str());
    if(reply->type == REDIS_REPLY_STRING) {
        if(stoi(reply->str) >= max_allowed_requests) {
            freeReplyObject(reply);
            return "Oops! You are Rate limited.";
        } else {
            freeReplyObject(reply);
            reply = (redisReply *)redisCommand(context, "INCR %s", redis_key.c_str());
            freeReplyObject(reply);
            return "Welcome, your request is valid.";
        }
    } else {
        freeReplyObject(reply);
        redisReply *reply = (redisReply *)redisCommand(context, "SET %s %d EX %d", redis_key.c_str(), 1, time_to_live);
        freeReplyObject(reply);
        return "Welcome, your request is valid.";
    }
}
int main() {
    redisContext *context = redisConnect("127.0.0.1", 6379);

    if (context == nullptr || context->err) {
        if (context) {
            cout << "Connection error: " << context->errstr << endl;
            redisFree(context);
        } else {
            cout << "Connection error: can't allocate Redis context" << endl;
        }
        return 1;
    }
    int max_allowed_requests = 4, time_to_live = 60;
    for(int i = 0; i < 100; i++) {
        cout << call_api("same_ip_address", "/route", context, max_allowed_requests, time_to_live) << endl;
        this_thread::sleep_for(std::chrono::seconds(1));
    }

    redisFree(context);
    return 0;
}
