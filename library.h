#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Reader.h"
#include "BorrowRecord.h"
#include <vector>
#include <fstream>
#include <string>

using namespace std;

// 预约信息
struct ReserveInfo
{
    string isbn;
    string readerId;
};

//=========================================================
// 实验二：组合关系 —— 图书馆包含多本图书
// 实验五：vector 容器存放基类指针，实现多种图书混合管理
// 实验六：文件读写，实现数据持久化
//=========================================================
class Library
{
private:
    vector<Book*> bookList;             // 全部图书
    vector<ReserveInfo> reserveList;    // 预约列表

public:
    Library();
    ~Library();

    void addBook(Book* pBook);
    void clearAll();                 // 清空全部图书与预约（危险操作）
    void clearReserve();             // 只清空预约列表（图书保留）
    Book* findByIsbn(string isbn);
    vector<Book*> searchByName(string keyword);
    void showAllBooks() const;
    bool deleteBook(string isbn);

    bool reserveBook(string isbn, string rid);
    void checkReserveNotify(Book* bk, const vector<Reader*>& allReader);

    // 文件持久化
    void saveAllBooks(const string& filename);
    void loadAllBooks(const string& filename);
    void saveReserve(const string& filename);//文件持久化，写到本地文件
    void loadReserve(const string& filename);

    int getBookNum() const;
};

#endif