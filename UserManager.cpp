#include "UserManager.h"
#include "Util.h"
#include <fstream>
#include <iostream>

//==================== 构造 / 析构 ====================
UserManager::UserManager() : dataFile("reader.txt") {}

UserManager::UserManager(const string& file) : dataFile(file) {}

UserManager::~UserManager()
{
    clear();
}

void UserManager::setDataFile(const string& file) { dataFile = file; }
string UserManager::getDataFile() const { return dataFile; }

//==================== 基本查询 ====================
int UserManager::count() const { return (int)readers.size(); }

bool UserManager::empty() const { return readers.empty(); }

const vector<Reader*>& UserManager::getAll() const { return readers; }

Reader* UserManager::findById(const string& id) const
{
    for (auto r : readers)
        if (r->getId() == id) return r;
    return nullptr;
}

//==================== 登录校验 ====================
Reader* UserManager::login(const string& id, const string& pwd) const
{
    Reader* r = findById(id);
    if (r == nullptr)
    {
        cout << "登录失败：账号 " << id << " 不存在！" << endl;
        return nullptr;
    }
    if (!r->checkPassword(pwd))
    {
        cout << "登录失败：密码错误！" << endl;
        return nullptr;
    }
    if (r->isInBlack())
    {
        cout << "提示：该账号在黑名单中，可以登录但不能借书。" << endl;
    }
    return r;
}

//==================== 创建用户 ====================
Reader* UserManager::createReader(int type, const string& id, const string& name,
    const string& pwd)
{
    if (type != 1 && type != 2)
    {
        cout << "创建失败：读者类型只能是 1(学生) 或 2(教师)！" << endl;
        return nullptr;
    }
    if (id.empty())
    {
        cout << "创建失败：账号不能为空！" << endl;
        return nullptr;
    }
    if (id == "admin")
    {
        cout << "创建失败：admin 是系统管理员专用账号，请换一个编号！" << endl;
        return nullptr;
    }
    if (findById(id) != nullptr)
    {
        cout << "创建失败：编号 " << id << " 已被占用！" << endl;
        return nullptr;
    }
    if (name.empty())
    {
        cout << "创建失败：姓名不能为空！" << endl;
        return nullptr;
    }
    if (pwd.empty())
    {
        cout << "创建失败：密码不能为空！" << endl;
        return nullptr;
    }
    if (pwd.find('|') != string::npos)
    {
        cout << "创建失败：密码不能包含字符 | " << endl;
        return nullptr;
    }

    Reader* r = nullptr;
    if (type == 1)
        r = new StudentReader(id, name, pwd, false);
    else
        r = new TeacherReader(id, name, pwd, false);

    readers.push_back(r);
    save();                 // 创建即落盘
    return r;
}

void UserManager::createReaderInteractive()
{
    cout << "\n----- 创建新用户（读者） -----" << endl;
    cout << "读者类型（1 学生 / 2 教师）：";

    int type;
    if (!(cin >> type))
    {
        cin.clear();
        string dummy;
        cin >> dummy;
        cout << "输入无效！" << endl;
        return;
    }

    string id, name, pwd, pwd2;
    cout << "登录账号（学号/工号）：";
    cin >> id;
    cout << "姓名：";
    cin >> name;
    cout << "设置登录密码：";
    cin >> pwd;
    cout << "再次确认密码：";
    cin >> pwd2;

    if (pwd != pwd2)
    {
        cout << "创建失败：两次输入的密码不一致！" << endl;
        return;
    }

    Reader* r = createReader(type, id, name, pwd);
    if (r != nullptr)
    {
        cout << "创建成功！" << r->getName()
            << "（账号 " << r->getId()
            << (dynamic_cast<StudentReader*>(r) ? "，学生" : "，教师")
            << "），可借上限 " << r->getMaxBorrow() << " 本。" << endl;
    }
}

//==================== 密码管理 ====================
bool UserManager::changePassword(const string& id, const string& oldPwd, const string& newPwd)
{
    Reader* r = findById(id);
    if (r == nullptr)
    {
        cout << "修改失败：用户不存在！" << endl;
        return false;
    }
    if (!r->checkPassword(oldPwd))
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

    r->setPassword(newPwd);
    save();
    cout << "密码修改成功，请牢记新密码！" << endl;
    return true;
}

bool UserManager::resetPassword(const string& id, const string& newPwd)
{
    Reader* r = findById(id);
    if (r == nullptr)
    {
        cout << "重置失败：用户不存在！" << endl;
        return false;
    }
    if (newPwd.empty())
    {
        cout << "重置失败：新密码不能为空！" << endl;
        return false;
    }

    r->setPassword(newPwd);
    save();
    cout << "已把用户 " << id << " 的密码重置为：" << newPwd << endl;
    return true;
}

//==================== 列出全部用户 ====================
void UserManager::showAll() const
{
    cout << "\n==== 全部用户（共 " << readers.size() << " 位）====" << endl;
    if (readers.empty())
    {
        cout << "暂无用户，请先创建用户。" << endl;
        return;
    }
    for (auto r : readers)
    {
        string type = (dynamic_cast<StudentReader*>(r) != nullptr) ? "学生" : "教师";
        cout << "账号:" << r->getId()
            << "  姓名:" << r->getName()
            << "  类型:" << type
            << "  在借:" << r->getBorrowNum() << "/" << r->getMaxBorrow()
            << "  状态:" << (r->isInBlack() ? "黑名单" : "正常") << endl;
    }
}

//==================== 存盘：类型|账号|姓名|黑名单|密码 ====================
bool UserManager::save()
{
    ofstream ofs(dataFile.c_str());
    if (!ofs.is_open()) return false;

    for (auto r : readers)
    {
        int type = (dynamic_cast<StudentReader*>(r) != nullptr) ? 0 : 1;
        ofs << type << "|" << r->getId() << "|" << r->getName() << "|"
            << (r->isInBlack() ? 1 : 0) << "|" << r->getPassword() << "\n";
    }
    ofs.close();
    return true;
}

//==================== 加载（兼容没有密码字段的旧数据）====================
bool UserManager::load()
{
    ifstream ifs(dataFile.c_str());
    if (!ifs.is_open()) return false;

    string line;
    while (getline(ifs, line))
    {
        if (line.empty()) continue;
        vector<string> f = splitLine(line, '|');
        if (f.size() < 4) continue;

        int type = toInt(f[0]);
        bool black = (toInt(f[3]) == 1);
        string pwd = (f.size() >= 5) ? f[4] : "123456";

        if (type == 0)
            readers.push_back(new StudentReader(f[1], f[2], pwd, black));
        else
            readers.push_back(new TeacherReader(f[1], f[2], pwd, black));
    }
    ifs.close();
    return true;
}

//==================== 清空 ====================
void UserManager::clear()
{
    for (auto r : readers) delete r;
    readers.clear();
}