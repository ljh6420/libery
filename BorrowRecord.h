#ifndef RECORD_H
#define RECORD_H

#include <string>
#include <iostream>

using namespace std;

//=========================================================
// 借阅记录类：一条借书记录
//=========================================================
class BorrowRecord
{
public:
    string isbn;         // 书号
    string bookName;     // 书名
    string readerId;     // 借阅人ID
    string borrowDate;   // 借出日期
    string returnDate;   // 归还日期（未还时为"未归还"）
    double fine;         // 罚金

    BorrowRecord();
    BorrowRecord(string isbn_, string bkname_, string rid_, string bdate_);

    void setReturn(string rdate_, double fine_);
    bool isReturned() const;
    void show() const;

    // 序列化为文件中的一行（用 | 分隔，避免空格截断）
    string toFileLine() const;
    // 从文件的一行还原记录
    static BorrowRecord fromFileLine(const string& line);
};

#endif