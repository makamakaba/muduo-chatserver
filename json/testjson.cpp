#include "json.hpp"
using json = nlohmann::json;

#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;


//json序列化示例一
string func1()
{
    json js;
    js["msg_type"]=2;
    js["from"]="zhangsan";
    js["to"]="lisi";
    js["msg"]="hello,what are you doing now?";

    string sendBuf=js.dump();
    // cout << sendBuf.c_str() << endl;
    return sendBuf;
}

//序列化示例二
string func2()
{
    json js;
    // 添加数组
    js["id"] = {1,2,3,4,5}; 
    // 添加key-value
    js["name"] = "zhang san"; 
    // 添加对象
    js["msg"]["zhang san"] = "hello world";
    js["msg"]["liu shuo"] = "hello china"; 
    // 上面等同于下面这句一次性添加数组对象
    js["msg"] = {{"zhang san", "hello world"}, {"liu shuo", "hello china"}};
    return js.dump();
}

//序列化实例三
string func3()
{
    json js;
    // 直接序列化一个vector容器
    vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(5);
    js["list"] = vec;
    // 直接序列化一个map容器
    map<int, string> m;
    m.insert({1, "黄山"});
    m.insert({2, "华山"});
    m.insert({3, "泰山"});
    js["path"] = m;
    string sendBuf=js.dump();
    return sendBuf;
}

int main()
{
    string rec = func3();
    //数据的反序列化    json字符串 =》反序列化 数据对象 （看做容器，方便访问）
    json buf = json::parse(rec);
    // cout<<buf["msg_type"]<<endl;
    // cout<<buf["from"]<<endl;
    // cout<<buf["to"]<<endl;
    // cout<<buf["msg"]<<endl;

    // auto msgjs = buf["msg"];
    // cout << msgjs["zhang san"] << endl;
    // cout << msgjs["liu shuo"] << endl;

    vector<int> vec = buf["list"];
    for(const int &v:vec)
    {
        cout << v << " ";
    }
    cout << endl;

    map<int,string> mmap=buf["path"];
    for(const auto &j:mmap)
    {
        cout << j.first << j.second << " ";
    }
    cout << endl;

    return 0;
}