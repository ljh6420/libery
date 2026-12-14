#include "Library.h"
#include "Util.h"
#include <iostream>

Library::Library() {}

Library::~Library()
{
    for (auto p : bookList) delete p;
    bookList.clear();
}

int Library::getBookNum() const
{
    return (int)bookList.size();
}

void Library::clearReserve()
{
    reserveList.clear();
}

void Library::clearAll()
{
    for (auto p : bookList) delete p;
    bookList.clear();
    reserveList.clear();
}

void Library::addBook(Book* pBook)
{
    if (pBook == nullptr) return;
    bookList.push_back(pBook);
}

Book* Library::findByIsbn(string isbn)
{
    for (auto p : bookList)
        if (p->getIsbn() == isbn) return p;
    return nullptr;
}

// 实验五：迭代器遍历 vector，按书名模糊查找
vector<Book*> Library::searchByName(string keyword)
{
    vector<Book*> res;
    if (keyword.empty()) return res;
    for (auto p : bookList)
    {
        if (p->getBookName().find(keyword) != string::npos)
            res.push_back(p);
    }
    return res;
}

void Library::showAllBooks() const
{
    cout << "==== 图书馆藏书列表（共 " << bookList.size() << " 种）====" << endl;
    if (bookList.empty())
    {
        cout << "书库为空" << endl;
        return;
    }
    // 实验四：基类指针调用虚函数，实现多态
    for (auto p : bookList)
        p->showInfo();
}

bool Library::deleteBook(string isbn)
{
    for (auto it = bookList.begin(); it != bookList.end(); ++it)
    {
        if ((*it)->getIsbn() == isbn)
        {
            delete* it;
            bookList.erase(it);
            return true;
        }
    }
    return false;
}

bool Library::reserveBook(string isbn, string rid)
{
    for (auto& r : reserveList)
        if (r.isbn == isbn && r.readerId == rid)
        {
            cout << "该读者已经预约过这本书了。" << endl;
            return false;
        }

    ReserveInfo ri;
    ri.isbn = isbn;
    ri.readerId = rid;
    reserveList.push_back(ri);
    cout << "预约成功！图书归还后会通知您。" << endl;
    return true;
}

void Library::checkReserveNotify(Book* bk, const vector<Reader*>& allReader)
{
    if (bk == nullptr) return;
    for (auto it = reserveList.begin(); it != reserveList.end();)
    {
        if (it->isbn == bk->getIsbn())
        {
            for (auto rd : allReader)
            {
                if (rd->getId() == it->readerId)
                {
                    cout << "【到书通知】读者 " << rd->getName()
                        << "，您预约的《" << bk->getBookName()
                        << "》已归还，请尽快到馆借阅。" << endl;
                }
            }
            it = reserveList.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

//=========================================================
// 实验六：文件读写（ofstream 写入）
// 格式：类型|ISBN|书名|作者|出版社|馆藏|扩展信息
//=========================================================
void Library::saveAllBooks(const string& filename)
{
    ofstream ofs(filename.c_str());
    if (!ofs.is_open())
    {
        cout << "保存失败：无法打开文件 " << filename << endl;
        return;
    }
    for (auto p : bookList)
    {
        ofs << p->getTypeTag() << "|"
            << p->getIsbn() << "|"
            << p->getBookName() << "|"
            << p->getAuthor() << "|"
            << p->getPublisher() << "|"
            << p->getCount() << "|"
            << p->getExtra() << "\n";
    }
    ofs.close();
    cout << "图书数据已保存到 " << filename << endl;
}

void Library::loadAllBooks(const string& filename)
{
    ifstream ifs(filename.c_str());
    if (!ifs.is_open())
    {
        cout << "未找到 " << filename << "，本次按空书库启动。" << endl;
        return;
    }

    string line;
    int loaded = 0;
    while (getline(ifs, line))
    {
        if (line.empty()) continue;
        vector<string> f = splitLine(line, '|');
        if (f.size() < 7)
        {
            cout << "跳过一条格式错误的图书数据：" << line << endl;
            continue;
        }

        int type = toInt(f[0]);//类型标记
        int cnt = toInt(f[5]);//馆藏数量
        Book* pb = nullptr;//基类指针，指向新建的图书对象

        if (type == 0)
            pb = new NormalBook(f[1], f[2], f[3], f[4], cnt, toInt(f[6]));
        else if (type == 1)
            pb = new Magazine(f[1], f[2], f[3], f[4], cnt, toInt(f[6]));
        else if (type == 2)
            pb = new EBook(f[1], f[2], f[3], f[4], cnt, f[6]);

        if (pb != nullptr)
        {
            addBook(pb);
            ++loaded;
        }
    }
    ifs.close();
    cout << "已从 " << filename << " 读取 " << loaded << " 种图书。" << endl;
}

void Library::saveReserve(const string& filename)
{
    ofstream ofs(filename.c_str());
    if (!ofs.is_open())
    {
        cout << "保存失败：无法打开文件 " << filename << endl;
        return;
    }
    for (auto& r : reserveList)
        ofs << r.isbn << "|" << r.readerId << "\n";
    ofs.close();
}

void Library::loadReserve(const string& filename)
{
    ifstream ifs(filename.c_str());
    if (!ifs.is_open()) return;

    string line;
    while (getline(ifs, line))
    {
        if (line.empty()) continue;
        vector<string> f = splitLine(line, '|');
        if (f.size() < 2) continue;
        ReserveInfo ri;
        ri.isbn = f[0];
        ri.readerId = f[1];
        reserveList.push_back(ri);
    }
    ifs.close();
}