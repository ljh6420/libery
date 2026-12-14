#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "Reader.h"
#include <string>
#include <vector>

using namespace std;

//=========================================================
// 用户（读者）管理模块
// 职责：创建用户、登录校验、密码管理、查找与列出、存盘与加载
// 与主程序解耦，main.cpp 只调用本模块接口
//=========================================================
class UserManager
{
private:
    vector<Reader*> readers;    // 全部读者
    string dataFile;            // 读者数据文件，如 reader.txt

public:
    UserManager();
    UserManager(const string& file);
    ~UserManager();

    void setDataFile(const string& file);
    string getDataFile() const;

    int count() const;
    bool empty() const;
    const vector<Reader*>& getAll() const;

    Reader* findById(const string& id) const;

    // ---------- 登录校验 ----------
    // 账号密码正确返回读者对象，否则返回 nullptr
    Reader* login(const string& id, const string& pwd) const;

    // ---------- 创建用户 ----------
    // type：1 学生 / 2 教师；成功返回新读者对象指针，失败返回 nullptr
    Reader* createReader(int type, const string& id, const string& name,
        const string& pwd = "123456");

    // 交互式创建（键盘读取类型/编号/姓名/密码并二次确认）
    void createReaderInteractive();

    // ---------- 密码管理 ----------
    bool changePassword(const string& id, const string& oldPwd, const string& newPwd);
    bool resetPassword(const string& id, const string& newPwd);   // 管理员重置

    // 列出全部用户
    void showAll() const;

    // ---------- 文件读写 ----------
    bool save();
    bool load();

    // 清空并释放全部读者对象
    void clear();
};

#endif