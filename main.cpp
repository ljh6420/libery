#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include "Book.h"
#include "Reader.h"
#include "BorrowRecord.h"
#include "Library.h"
#include "UserManager.h"
#include "AdminManager.h"
#include "Util.h"

using namespace std;

//==================== 数据文件名 ====================
const string BOOK_FILE = "book.txt";
const string READER_FILE = "reader.txt";
const string RECORD_FILE = "record.txt";
const string RESERVE_FILE = "reserve.txt";
const string ADMIN_FILE = "admin.txt";

//==================== 判断文件是否存在 ====================
bool fileExists(const string& filename)
{
    ifstream ifs(filename.c_str());
    return ifs.is_open();
}

const double FINE_RATE = 0.5;        // 每天罚金 0.5 元

//==================== 获取当前日期 ====================
string todayStr()
{
    time_t t = time(nullptr);
    tm lt;
    localtime_s(&lt, &t);

    char buf[32];
    sprintf_s(buf, sizeof(buf), "%04d-%02d-%02d",
        lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday);
    return string(buf);
}

const int LOAN_DAYS = 30;            // 借期 30 天，超过即视为逾期

//==================== 日期工具：借出日期 -> 已借天数 ====================
// 把 "YYYY-MM-DD" 换算成"第几天"，两者相减就是天数差
long long dateToDays(const string& s)
{
    vector<string> p = splitLine(s, '-');
    if (p.size() < 3) return -1;

    tm t = {};
    t.tm_year = toInt(p[0]) - 1900;
    t.tm_mon = toInt(p[1]) - 1;
    t.tm_mday = toInt(p[2]);
    t.tm_hour = 12;                  // 设在正午，避免时区/夏令时把日期算偏

    time_t tt = mktime(&t);
    if (tt == (time_t)-1) return -1;
    return (long long)(tt / 86400);
}

// 返回 from 到 to 相差的天数，算不出来返回 -1
int daysBetween(const string& from, const string& to)
{
    long long a = dateToDays(from);
    long long b = dateToDays(to);
    if (a < 0 || b < 0) return -1;
    return (int)(b - a);
}

// 在给定日期上加 n 天，用来算"应还日期"
string dateAddDays(const string& base, int n)
{
    vector<string> p = splitLine(base, '-');
    if (p.size() < 3) return base;

    tm t = {};
    t.tm_year = toInt(p[0]) - 1900;
    t.tm_mon = toInt(p[1]) - 1;
    t.tm_mday = toInt(p[2]) + n;     // mktime 会自动进位处理跨月、跨年
    t.tm_hour = 12;

    time_t tt = mktime(&t);
    if (tt == (time_t)-1) return base;

    tm lt;
    localtime_s(&lt, &tt);
    char buf[32];
    sprintf_s(buf, sizeof(buf), "%04d-%02d-%02d",
        lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday);
    return string(buf);
}

//==================== 查找某条未归还记录 ====================
BorrowRecord* findUnreturned(vector<BorrowRecord>& recs, const string& rid, const string& isbn)
{
    for (auto& r : recs)
    {
        if (r.readerId == rid && r.isbn == isbn && !r.isReturned())
            return &r;
    }
    return nullptr;
}

//==================== 借阅记录存盘 ====================
bool saveRecords(const vector<BorrowRecord>& records, const string& filename)
{
    ofstream ofs(filename.c_str());
    if (!ofs.is_open()) return false;

    for (auto& r : records)
        ofs << r.toFileLine() << "\n";
    ofs.close();
    return true;
}

//==================== 借阅记录读取 ====================
vector<BorrowRecord> loadRecords(const string& filename)
{
    vector<BorrowRecord> records;
    ifstream ifs(filename.c_str());
    if (!ifs.is_open()) return records;

    string line;
    while (getline(ifs, line))
    {
        if (line.empty()) continue;
        BorrowRecord rec = BorrowRecord::fromFileLine(line);
        if (!rec.isbn.empty()) records.push_back(rec);
    }
    ifs.close();
    return records;
}

//==================== 统一保存 ====================
void saveAll(Library& lib, UserManager& users, const vector<BorrowRecord>& records)
{
    lib.saveAllBooks(BOOK_FILE);
    lib.saveReserve(RESERVE_FILE);
    bool ok1 = users.save();
    bool ok2 = saveRecords(records, RECORD_FILE);

    if (ok1 && ok2)
        cout << "全部数据保存成功（图书 / 用户 / 借阅记录 / 预约）。" << endl;
    else
        cout << "警告：部分数据保存失败，请检查文件是否被占用！" << endl;
}

//==================== 登录校验 ====================
// 返回 false 表示用户在登录界面选择了退出系统
bool doLogin(UserManager& users, AdminManager& admin, Reader*& current, bool& isAdmin)
{
    current = nullptr;
    isAdmin = false;

    while (current == nullptr && !isAdmin)
    {
        cout << "\n========== 用户登录 ==========" << endl;
        cout << "  1. 读者登录" << endl;
        cout << "  2. 注册新读者" << endl;
        cout << "  3. 管理员登录" << endl;
        cout << "  0. 退出系统" << endl;
        cout << "请选择：";

        int op;
        if (!(cin >> op))
        {
            cin.clear();
            string dummy;
            cin >> dummy;
            cout << "输入无效，请重新输入！" << endl;
            continue;
        }

        switch (op)
        {
        case 1:
        {
            string id, pwd;
            cout << "登录账号："; cin >> id;
            cout << "登录密码："; cin >> pwd;

            Reader* r = users.login(id, pwd);
            if (r != nullptr)
            {
                current = r;
                cout << "登录成功！欢迎 " << r->getName() << "（" << r->getId() << "）。" << endl;
            }
            break;
        }

        case 2:
            users.createReaderInteractive();
            break;

        case 3:
        {
            string id, pwd;
            cout << "管理员账号："; cin >> id;
            cout << "管理员密码："; cin >> pwd;

            if (admin.login(id, pwd))
            {
                isAdmin = true;
                cout << "管理员登录成功！" << endl;
            }
            break;
        }

        case 0:
            return false;

        default:
            cout << "无效选项，请重新选择！" << endl;
            break;
        }
    }
    return true;
}

//==================== 添加图书（管理员）====================
void inputNewBook(Library& lib)
{
    int type;
    cout << "请选择图书类型（0普通图书 / 1杂志 / 2电子资源）：";
    if (!(cin >> type))
    {
        cin.clear();
        string dummy;
        cin >> dummy;
        cout << "输入无效" << endl;
        return;
    }

    string isbn, name, author, publisher;
    int cnt;

    cout << "ISBN：";     cin >> isbn;
    cout << "书名：";     cin >> name;
    cout << "作者：";     cin >> author;
    cout << "出版社：";   cin >> publisher;
    cout << "馆藏数量："; cin >> cnt;

    if (isbn.empty() || name.empty())
    {
        cout << "ISBN 和书名不能为空！" << endl;
        return;
    }
    if (lib.findByIsbn(isbn) != nullptr)
    {
        cout << "添加失败：该 ISBN 已存在！" << endl;
        return;
    }

    if (type == 0)
    {
        int pages;
        cout << "页数："; cin >> pages;
        lib.addBook(new NormalBook(isbn, name, author, publisher, cnt, pages));
    }
    else if (type == 1)
    {
        int issue;
        cout << "期号："; cin >> issue;
        lib.addBook(new Magazine(isbn, name, author, publisher, cnt, issue));
    }
    else if (type == 2)
    {
        string url;
        cout << "下载链接："; cin >> url;
        lib.addBook(new EBook(isbn, name, author, publisher, cnt, url));
    }
    else
    {
        cout << "无效的图书类型" << endl;
        return;
    }
    cout << "图书添加成功！" << endl;
}

//==================== 读者菜单（登录后只能操作本人业务）====================
//==================== 添加/恢复示例图书 ====================
void addSampleBooks(Library& lib)
{
    int added = 0;

    if (lib.findByIsbn("978001") == nullptr)
    {
        lib.addBook(new NormalBook("978001", "C++程序设计", "谭浩强", "清华大学出版社", 2, 450));
        ++added;
    }
    if (lib.findByIsbn("M001") == nullptr)
    {
        lib.addBook(new Magazine("M001", "计算机学报", "编辑部", "计算机学会", 1, 12));
        ++added;
    }
    if (lib.findByIsbn("EB001") == nullptr)
    {
        lib.addBook(new EBook("EB001", "人工智能导论", "张三", "电子工业出版社", 3, "http://ebook.test/ai"));
        ++added;
    }

    cout << "已添加 " << added << " 本示例图书，当前馆藏 " << lib.getBookNum() << " 种。" << endl;
}
void readerMenu(Library& lib, UserManager& users,
    vector<BorrowRecord>& records, Reader* me)
{
    int op = -1;
    while (true)
    {
        cout << "\n===== 读者菜单（当前登录：" << me->getName()
            << " / " << me->getId() << "）=====" << endl;
        cout << "  1. 查看全部图书" << endl;
        cout << "  2. 按书名模糊搜索" << endl;
        cout << "  3. 借书" << endl;
        cout << "  4. 还书" << endl;
        cout << "  5. 预约图书" << endl;
        cout << "  6. 我的借阅信息" << endl;
        cout << "  7. 修改登录密码" << endl;
        cout << "  0. 退出登录（自动保存）" << endl;
        cout << "请选择：";

        if (!(cin >> op))
        {
            cin.clear();
            string dummy;
            cin >> dummy;
            cout << "输入无效，请重新输入！" << endl;
            continue;
        }

        if (op == 0)
        {
            saveAll(lib, users, records);
            cout << "已退出登录，返回登录界面。" << endl;
            return;
        }

        switch (op)
        {
        case 1:
            lib.showAllBooks();
            break;

        case 2:
        {
            string key;
            cout << "请输入书名关键词：";
            cin >> key;
            vector<Book*> res = lib.searchByName(key);
            cout << "共找到 " << res.size() << " 本：" << endl;
            for (auto p : res) p->showInfo();
            break;
        }

        case 3:
        {
            string isbn;
            cout << "图书ISBN："; cin >> isbn;
            Book* bk = lib.findByIsbn(isbn);
            if (bk == nullptr) { cout << "图书不存在！" << endl; break; }

            if (me->borrowBook(*bk))
            {
                BorrowRecord rec(isbn, bk->getBookName(), me->getId(), todayStr());
                records.push_back(rec);
                me->addRecord(rec);
                cout << "借期 " << LOAN_DAYS << " 天，应还日期："
                     << dateAddDays(todayStr(), LOAN_DAYS) << endl;
            }
            else if (bk->getCount() <= 0)
            {
                int need;
                cout << "该书已无库存，是否预约？（1是 / 0否）：";
                cin >> need;
                if (need == 1) lib.reserveBook(isbn, me->getId());
            }
            break;
        }

        case 4:
        {
            string isbn;
            cout << "图书ISBN："; cin >> isbn;
            Book* bk = lib.findByIsbn(isbn);
            if (bk == nullptr) { cout << "图书不存在！" << endl; break; }

            // 逾期天数由系统按"借出日期 -> 今天"自动计算，不再手工输入
            BorrowRecord* pr = findUnreturned(records, me->getId(), isbn);
            int overDay = 0;

            if (pr != nullptr)
            {
                int held = daysBetween(pr->borrowDate, todayStr());
                if (held < 0) held = 0;

                cout << "该书借出于 " << pr->borrowDate << "，应还日期 "
                     << dateAddDays(pr->borrowDate, LOAN_DAYS)
                     << "，已借 " << held << " 天";

                overDay = held - LOAN_DAYS;
                if (overDay > 0)
                    cout << "，逾期 " << overDay << " 天。" << endl;
                else
                {
                    overDay = 0;
                    cout << "，未逾期。" << endl;
                }
            }
            else
            {
                cout << "未找到该书的未归还记录，按未逾期处理。" << endl;
            }

            double fine = overDay * FINE_RATE;
            if (me->returnBook(*bk, overDay, fine))
            {
                string rdate = todayStr();
                if (pr != nullptr) { pr->setReturn(rdate, fine); }
                me->updateHistoryReturn(isbn, rdate, fine);
                lib.checkReserveNotify(bk, users.getAll());
            }
            break;
        }

        case 5:
        {
            string isbn;
            cout << "图书ISBN："; cin >> isbn;
            if (lib.findByIsbn(isbn) == nullptr) { cout << "图书不存在！" << endl; break; }
            lib.reserveBook(isbn, me->getId());
            break;
        }

        case 6:
            me->showBorrowing();
            // 自动标注每本在借图书的应还日期与逾期天数
            for (auto& rec : records)
            {
                if (rec.readerId == me->getId() && !rec.isReturned())
                {
                    int held = daysBetween(rec.borrowDate, todayStr());
                    if (held < 0) held = 0;
                    int over = held - LOAN_DAYS;

                    cout << "  《" << rec.bookName << "》借出 " << rec.borrowDate
                         << "，已借 " << held << " 天，应还 "
                         << dateAddDays(rec.borrowDate, LOAN_DAYS);
                    if (over > 0)
                        cout << "，已逾期 " << over << " 天（罚金约 "
                             << over * FINE_RATE << " 元）" << endl;
                    else
                        cout << "，还剩 " << (LOAN_DAYS - held) << " 天" << endl;
                }
            }
            me->showHistory();
            cout << "状态：" << (me->isInBlack() ? "黑名单（禁止借书）" : "正常")
                << "，可借上限 " << me->getMaxBorrow() << " 本。" << endl;
            break;

        case 7:
        {
            string oldP, newP;
            cout << "原密码："; cin >> oldP;
            cout << "新密码："; cin >> newP;
            users.changePassword(me->getId(), oldP, newP);
            break;
        }

        default:
            cout << "无效选项，请重新选择！" << endl;
            break;
        }
    }
}

//==================== 管理员菜单 ====================
void adminMenu(Library& lib, UserManager& users,
    vector<BorrowRecord>& records, AdminManager& admin)
{
    int op = -1;
    while (true)
    {
        cout << "\n===== 管理员菜单（当前登录：管理员 " << admin.getId() << "）=====" << endl;
        cout << "  1. 查看全部图书" << endl;
        cout << "  2. 按书名模糊搜索" << endl;
        cout << "  3. 添加新图书" << endl;
        cout << "  4. 创建用户" << endl;
        cout << "  5. 查看全部用户" << endl;
        cout << "  6. 查看某用户详情（在借/历史）" << endl;
        cout << "  7. 重置某用户密码" << endl;
        cout << "  8. 修改管理员账号/密码" << endl;
        cout << "  9. 手动保存全部数据" << endl;
        cout << " 10. 恢复示例图书" << endl;
        cout << " 11. 清空读者数据（危险操作）" << endl;
        cout << "  0. 退出登录（自动保存）" << endl;
        cout << "请选择：";

        if (!(cin >> op))
        {
            cin.clear();
            string dummy;
            cin >> dummy;
            cout << "输入无效，请重新输入！" << endl;
            continue;
        }

        if (op == 0)
        {
            saveAll(lib, users, records);
            cout << "已退出登录，返回登录界面。" << endl;
            return;
        }

        switch (op)
        {
        case 1:
            lib.showAllBooks();
            break;

        case 2:
        {
            string key;
            cout << "请输入书名关键词：";
            cin >> key;
            vector<Book*> res = lib.searchByName(key);
            cout << "共找到 " << res.size() << " 本：" << endl;
            for (auto p : res) p->showInfo();
            break;
        }

        case 3:
            inputNewBook(lib);
            break;

        case 4:
            users.createReaderInteractive();
            break;

        case 5:
            users.showAll();
            break;

        case 6:
        {
            string rid;
            cout << "用户账号："; cin >> rid;
            Reader* rd = users.findById(rid);
            if (rd == nullptr) { cout << "用户不存在！" << endl; break; }
            rd->showBorrowing();
            rd->showHistory();
            cout << "状态：" << (rd->isInBlack() ? "黑名单（禁止借书）" : "正常")
                << "，可借上限 " << rd->getMaxBorrow() << " 本。" << endl;
            break;
        }

        case 7:
        {
            string rid, np;
            cout << "用户账号："; cin >> rid;
            cout << "新密码："; cin >> np;
            users.resetPassword(rid, np);
            break;
        }

        case 8:
        {
            int sub;
            cout << "  1. 修改管理员密码" << endl;
            cout << "  2. 修改管理员账号" << endl;
            cout << "请选择：";
            cin >> sub;

            if (sub == 1)
            {
                string oldP, newP;
                cout << "原密码："; cin >> oldP;
                cout << "新密码："; cin >> newP;
                admin.changePassword(oldP, newP);
            }
            else if (sub == 2)
            {
                string nid, pwd;
                cout << "新账号："; cin >> nid;
                cout << "当前密码："; cin >> pwd;
                admin.changeAccount(nid, pwd);
            }
            else
            {
                cout << "无效选项！" << endl;
            }
            break;
        }

        case 9:
            saveAll(lib, users, records);
            break;

        case 10:
            addSampleBooks(lib);
            break;

        case 11:
        {
            string sure;
            cout << "!!! 该操作会删除全部读者账号、借阅记录和预约信息，图书全部保留。" << endl;
            cout << "（管理员账号保留，图书不受影响，但读者数据无法恢复）" << endl;
            cout << "确认清空请输入 YES（输入其他内容取消）：";
            cin >> sure;

            if (sure != "YES")
            {
                cout << "已取消清空操作。" << endl;
                break;
            }

            // 先把未归还的图书还回馆藏，保证图书数量正确
            for (auto& rec : records)
            {
                if (!rec.isReturned())
                {
                    Book* bk = lib.findByIsbn(rec.isbn);
                    if (bk != nullptr) bk->setCount(bk->getCount() + 1);
                }
            }

            users.clear();
            records.clear();
            lib.clearReserve();

            lib.saveReserve(RESERVE_FILE);
            users.save();
            saveRecords(records, RECORD_FILE);

            cout << "读者数据已清空：用户 0 位，借阅记录 0 条，预约 0 条；图书保留 " << lib.getBookNum() << " 种。" << endl;
            break;
        }

        default:
            cout << "无效选项，请重新选择！" << endl;
            break;
        }
    }
}

//==================== 主程序 ====================
int main()
{
    Library lib;
    UserManager users(READER_FILE);
    AdminManager admin(ADMIN_FILE);

    cout << "=========== 图书馆借阅管理系统 ===========" << endl;
    cout << "正在加载数据..." << endl;

    bool firstRun = !fileExists(BOOK_FILE);
    lib.loadAllBooks(BOOK_FILE);
    lib.loadReserve(RESERVE_FILE);
    users.load();

    // ---------- 管理员账号：首次运行由用户自行设置 ----------
    if (!admin.load())
    {
        admin.setupInteractive();
    }

    vector<BorrowRecord> records = loadRecords(RECORD_FILE);

    cout << "已加载：" << lib.getBookNum() << " 种图书，"
        << users.count() << " 位用户，"
        << records.size() << " 条借阅记录。" << endl;

    // ---------- 恢复用户借阅状态（重启后不丢失在借信息）----------
    for (auto& rec : records)
    {
        Reader* rd = users.findById(rec.readerId);
        if (rd == nullptr) continue;

        rd->addRecord(rec);
        if (!rec.isReturned())
        {
            Book* bk = lib.findByIsbn(rec.isbn);
            if (bk != nullptr) rd->restoreBorrow(bk);
        }
    }

    // ---------- 首次运行：初始化示例图书 ----------
    if (firstRun)
    {



        cout << "首次运行：" << endl;
        addSampleBooks(lib);
    }

    // ============ 登录 -> 菜单 -> 退出登录 -> 再登录 ============
    while (true)
    {
        Reader* current = nullptr;
        bool isAdmin = false;

        if (!doLogin(users, admin, current, isAdmin))
            break;                       // 用户选择退出系统

        if (isAdmin)
            adminMenu(lib, users, records, admin);
        else
            readerMenu(lib, users, records, current);
    }

    saveAll(lib, users, records);
    cout << "程序退出，欢迎下次使用。" << endl;
    return 0;
}