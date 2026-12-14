#ifndef ADMINMANAGER_H
#define ADMINMANAGER_H

#include <string>

using namespace std;

//=========================================================
// 管理员账号管理模块
// 管理员账号密码不写死在代码里，保存在 admin.txt 中
// 首次运行由用户自行设置，之后可在管理员菜单里修改
//=========================================================
class AdminManager
{
private:
    string id;          // 管理员账号
    string password;    // 管理员密码
    string dataFile;    // 账号文件，如 admin.txt
    bool configured;    // 是否已完成首次设置

public:
    AdminManager();
    AdminManager(const string& file);
    ~AdminManager();

    void setDataFile(const string& file);
    string getDataFile() const;
    string getId() const;
    bool isConfigured() const;

    // 首次运行：交互式设置管理员账号和密码
    void setupInteractive();

    // 文件读写，文件格式：账号|密码
    bool load();
    bool save();

    // 登录校验
    bool login(const string& id_, const string& pwd) const;

    // 修改密码 / 修改账号（都要校验原密码）
    bool changePassword(const string& oldPwd, const string& newPwd);
    bool changeAccount(const string& newId, const string& pwd);
};

#endif