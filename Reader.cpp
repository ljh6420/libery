#include "Reader.h"
#include <iostream>

Reader::Reader()
    : id(""), name(""), password("123456"), maxBorrow(0), isBlackList(false)
{
}

Reader::Reader(string id_, string name_, string pwd_, int max_, bool black)
    : id(id_), name(name_), password(pwd_), maxBorrow(max_), isBlackList(black)
{
}

Reader::~Reader() {}

string Reader::getId() const { return id; }
string Reader::getName() const { return name; }
string Reader::getPassword() const { return password; }
void Reader::setPassword(const string& p) { password = p; }

bool Reader::checkPassword(const string& p) const
{
    return password == p;
}

bool Reader::isInBlack() const { return isBlackList; }
void Reader::setBlack(bool flag) { isBlackList = flag; }
int Reader::getBorrowNum() const { return (int)borrowList.size(); }
int Reader::getMaxBorrow() const { return maxBorrow; }

bool Reader::isBorrowed(const string& isbn) const
{
    for (auto p : borrowList)
        if (p->getIsbn() == isbn) return true;
    return false;
}

bool Reader::borrowBook(Book& bk)
{
    if (isBlackList)
    {
        cout << "借阅失败：该读者已被列入黑名单！" << endl;
        return false;
    }
    if (isBorrowed(bk.getIsbn()))
    {
        cout << "借阅失败：该读者已经借了这本书，不能重复借阅！" << endl;
        return false;
    }
    if (getBorrowNum() >= maxBorrow)
    {
        cout << "借阅失败：已达个人借阅上限(" << maxBorrow << "本)！" << endl;
        return false;
    }
    if (bk.getCount() <= 0)
    {
        cout << "借阅失败：该图书已全部借出！" << endl;
        return false;
    }

    borrowList.push_back(&bk);
    bk.setCount(bk.getCount() - 1);
    cout << name << " 借阅《" << bk.getBookName() << "》成功！" << endl;
    return true;
}

bool Reader::returnBook(Book& bk, int overDay, double fine)
{
    for (auto it = borrowList.begin(); it != borrowList.end(); ++it)
    {
        if ((*it)->getIsbn() == bk.getIsbn())
        {
            borrowList.erase(it);
            bk.setCount(bk.getCount() + 1);

            if (overDay > 0)
            {
                cout << "逾期 " << overDay << " 天，应缴罚金 " << fine << " 元。" << endl;
                if (overDay > 30)
                {
                    setBlack(true);
                    cout << "警告：逾期超过30天，该读者已被加入黑名单！" << endl;
                }
            }
            cout << "还书成功！" << endl;
            return true;
        }
    }
    cout << "还书失败：该读者没有借阅这本书！" << endl;
    return false;
}
//程序从文件加载旧数据恢复读者的借阅状态
void Reader::restoreBorrow(Book* pb)
{
    if (pb == nullptr) return;
    if (isBorrowed(pb->getIsbn())) return;
    borrowList.push_back(pb);
}

void Reader::addRecord(BorrowRecord rec)
{
    history.push_back(rec);
}

void Reader::updateHistoryReturn(const string& isbn, const string& rdate, double f)
{
    for (int i = (int)history.size() - 1; i >= 0; --i)
    {
        if (history[i].isbn == isbn && !history[i].isReturned())
        {
            history[i].setReturn(rdate, f);
            return;
        }
    }
}

void Reader::showHistory() const
{
    cout << "==== " << name << "(" << id << ") 的全部借阅记录 ====" << endl;
    if (history.empty())
    {
        cout << "暂无借阅记录" << endl;
        return;
    }
    for (auto& r : history) r.show();
}

void Reader::showBorrowing() const
{
    cout << "==== " << name << "(" << id << ") 当前在借图书 ====" << endl;
    if (borrowList.empty())
    {
        cout << "当前没有借阅图书" << endl;
        return;
    }
    for (auto p : borrowList) p->showInfo();//p是Book*调用成员函数实现多态
}

//==================== StudentReader ====================
StudentReader::StudentReader() : Reader("", "", "123456", 3, false) {}

StudentReader::StudentReader(string id_, string name_, string pwd_, bool black)
    : Reader(id_, name_, pwd_, 3, black)
{
}

StudentReader::~StudentReader() {}

//==================== TeacherReader ====================
TeacherReader::TeacherReader() : Reader("", "", "123456", 8, false) {}

TeacherReader::TeacherReader(string id_, string name_, string pwd_, bool black)
    : Reader(id_, name_, pwd_, 8, black)
{
}

TeacherReader::~TeacherReader() {}