/*
muduo网络库给用户提供了两个主要的类
TcpServer:用于编写服务器程序的
TcpClient:用于编写客户端程序的

epoll + 线程池
好处：能够把网络I/O的代码和业务代码区分开

*/

#include <muduo/net/TcpServer.h>
#include <muduo/base/Timestamp.h>
#include <muduo/net/EventLoop.h>
#include <iostream>
#include <functional>
using namespace std;
using namespace muduo;
using namespace muduo::net;
using namespace placeholders;

class ChatServer
{
public:
    ChatServer(EventLoop* loop,const InetAddress &listenAddr,const string &nameArg):
    _server(loop,listenAddr,nameArg),_loop(loop)
    {
        _server.setConnectionCallback(std::bind(&ChatServer::onConnection,this,_1));

        _server.setMessageCallback(std::bind(&ChatServer::onMessage,this,_1,_2,_3));

        _server.setThreadNum(3);
    }

    void start()
    {   
        _server.start();
    }
private:
    void onConnection(const TcpConnectionPtr &conn)
    {
        if (conn->connected())
        {
            cout << conn->peerAddress().toIpPort() << " -> " << conn->localAddress().toIpPort() << endl;
        }
        else
        {
            cout << "outline" << endl;
            conn->shutdown();
        }
    }

    void onMessage(const TcpConnectionPtr &conn,Buffer *buffer,muduo::Timestamp time)
    {
        string buf=buffer->retrieveAllAsString();
        cout << "recv data:" << "time" << time.toString() << endl;
        conn->send(buf);
    }
    TcpServer _server;  //#1
    EventLoop *_loop;   //#2epoll



};

int main()
{
    EventLoop loop;
    InetAddress addr("127.0.0.1",6000);
    ChatServer server(&loop,addr,"chatserver");
    server.start();
    loop.loop();

    return 0;
}