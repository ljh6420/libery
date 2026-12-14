#include "AdminManager.h"
#include "Util.h"
#include <fstream>
#include <iostream>

// 默认账号密码（仅用于首次运行时的默认值提示）
static const string DEFAULT_ADMIN_ID = "admin";
static const string DEFAULT_ADMIN_PWD = "admin123";

AdminManager::AdminManager()
    : id(""), password(""), dataFile("admin.txt"), configured(false)
{
}

AdminManager::AdminManager(const string& file)
    : id(""), password(""), dataFile(file), configured(false)
{
}

AdminManager::~AdminManager() {}

void AdminManager::setDataFile(const string& file) { dataFile = file; }
string AdminManager::getDataFile() const { return dataFile; }
string AdminManager::getId() const { return id; }
bool AdminManager::isConfigured() const { return configured; }

//==================== 首次运行：设置管理员账号 ====================
void AdminManager::setupInteractive()
{
    cout << "\n===== 首次运行：设置管理员账号 =====" << endl;
    cout << "（管理员账号用于管理图书和用户，请妥善保管）" << endl;

    string line;

    cout << "管理员账号（直接回车使用默认 " << DEFAULT_ADMIN_ID << "）：";
    getline(cin, line);
    id = line.empty() ? DEFAULT_ADMIN_ID : line;

    cout << "管理员密码（直接回车使用默认 " << DEFAULT_ADMIN_PWD << "）：";
    getline(cin, line);

    if (line.empty())
    {
        password = DEFAULT_ADMIN_PWD;
    }
    else
    {
        string p1 = line;
        while (p1.find('|') != string::npos)
        {
            cout << "密码不能包含字符 | ，请重新输入：";
            getline(cin, p1);
        }

        cout << "再次确认密码：";
        string p2;
        getline(cin, p2);
        while (p1 != p2)
        {
            cout << "两次输入的密码不一致！" << endl;
            cout << "管理员密码：";
            getline(cin, p1);
            cout << "再次确认密码：";
            getline(cin, p2);
        }
        password = p1;
    }

    configured = true;
    save();
    cout << "管理员账号设置完成：账号 " << id << endl;
}

//==================== 文件读写 ====================
bool AdminManager::load()
{
    ifstream ifs(dataFile.c_str());
    if (!ifs.is_open())
    {
        configured = false;
        return false;
    }

    string line;
    if (!getline(ifs, line) || line.empty())
    {
        ifs.close();
        configured = false;
        return false;
    }
    ifs.close();

    vector<string> f = splitLine(line, '|');
    if (f.size() < 2 || f[0].empty() || f[1].empty())
    {
        configured = false;
        return false;
    }

    id = f[0];
    password = f[1];
    configured = true;
    return true;
}

bool AdminManager::save()
{
    ofstream ofs(dataFile.c_str());
    if (!ofs.is_open()) return false;

    ofs << id << "|" << password << "\n";
    ofs.close();
    return true;
}

//==================== 登录校验 ====================
bool AdminManager::login(const string& id_, const string& pwd) const
{
    if (!configured)
    {
        cout << "管理员账号尚未设置！" << endl;
        return false;
    }
    if (id_ != id)
    {
        cout << "登录失败：管理员账号不存在！" << endl;
        return false;
    }
    if (pwd != password)
    {
        cout << "登录失败：管理员密码错误！" << endl;
        return false;
    }
    return true;
}

//==================== 修改密码 ====================
bool AdminManager::changePassword(const string& oldPwd, const string& newPwd)
{
    if (oldPwd != password)
    {
        cout << "修改失败：原密码不正确！" << endl;
        return false;
    }
    if (newPwd.empty())
    {
        cout << "修改失败：新密码不能为空！" << endl;
        return false;
    }
    if (newPwd.find('|') != string::npos)
    {
        cout << "修改失败：密码不能包含字符 | " << endl;
        return false;
    }

    password = newPwd;
    save();
    cout << "管理员密码修改成功！" << endl;
    return true;
}

//==================== 修改账号 ====================
bool AdminManager::changeAccount(const string& newId, const string& pwd)
{
    if (pwd != password)
    {
        cout << "修改失败：密码不正确！" << endl;
        return false;
    }
    if (newId.empty())
    {
        cout << "修改失败：账号不能为空！" << endl;
        return false;
    }
    if (newId.find('|') != string::npos)
    {
        cout << "修改失败：账号不能包含字符 | " << endl;
        return false;
    }

    id = newId;
    save();
    cout << "管理员账号已改为：" << id << endl;
    return true;
}