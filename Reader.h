#ifndef READER_H
#define READER_H

#include <string>
#include <vector>//动态数组，用来存放借阅列表和历史记录
#include "Book.h"
#include "BorrowRecord.h"

using namespace std;

//=========================================================
// 实验三：继承 —— 读者基类，派生出学生读者、教师读者
// 登录校验：每个读者都有自己的编号和密码
//=========================================================
class Reader
{
protected:
    string id;                      // 读者编号（登录账号）
    string name;                    // 姓名
    string password;                // 登录密码
    int maxBorrow;                  // 最大可借数量
    bool isBlackList;               // 是否在黑名单
    vector<Book*> borrowList;       // 当前在借图书
    vector<BorrowRecord> history;   // 历史借阅记录

public:
    Reader();
    Reader(string id_, string name_, string pwd_, int max_, bool black = false);
    virtual ~Reader();//虚析构，保证派生类析构函数被调用

    string getId() const;
    string getName() const;
    string getPassword() const;
    void setPassword(const string& p);

    // 登录校验：密码正确返回 true
    bool checkPassword(const string& p) const;

    bool isInBlack() const;
    void setBlack(bool flag);
    int getBorrowNum() const;
    int getMaxBorrow() const;

    bool isBorrowed(const string& isbn) const;   // 是否已借这本书
    bool borrowBook(Book& bk);
    bool returnBook(Book& bk, int overDay, double fine);

    // 程序启动时从文件恢复"正在借阅"状态（不再扣减馆藏）
    void restoreBorrow(Book* pb);

    void addRecord(BorrowRecord rec);
    // 还书后同步更新该读者自己历史记录里的归还日期与罚金
    void updateHistoryReturn(const string& isbn, const string& rdate, double fine);

    void showHistory() const;
    void showBorrowing() const;
};

//==================== 学生读者：最多借3本 ====================
class StudentReader : public Reader
{
public:
    StudentReader();
    StudentReader(string id_, string name_, string pwd_ = "123456", bool black = false);
    virtual ~StudentReader();
};

//==================== 教师读者：最多借8本 ====================
class TeacherReader : public Reader
{
public:
    TeacherReader();
    TeacherReader(string id_, string name_, string pwd_ = "123456", bool black = false);
    virtual ~TeacherReader();
};

#endif