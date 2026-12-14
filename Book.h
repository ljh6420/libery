#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

using namespace std;

//=========================================================
// 实验四：抽象基类 + 纯虚函数 + 虚析构
//=========================================================
class Book
{
protected:
    string isbn;        // 书号
    string bookName;    // 书名
    string author;      // 作者
    string publisher;   // 出版社
    int count;          // 馆藏数量

public:
    Book();
    Book(string isbn_, string name_, string auth_, string pub_, int cnt_);
    virtual ~Book();

    // 纯虚函数，派生类必须重写 —— 运行时多态
    virtual void showInfo() const = 0;

    // 纯虚函数：用于文件持久化，0普通图书 1杂志 2电子资源
    virtual int getTypeTag() const = 0;
    // 纯虚函数：返回派生类独有的信息（页数/期号/链接）
    virtual string getExtra() const = 0;

    string getIsbn() const;
    string getBookName() const;
    string getAuthor() const;
    string getPublisher() const;
    int getCount() const;
    void setCount(int c);
};

//==================== 普通图书 ====================
class NormalBook : public Book
{
private:
    int pages;          // 页数

public:
    NormalBook();
    NormalBook(string isbn_, string name_, string auth_, string pub_, int cnt_, int pages_);
    virtual ~NormalBook();

    virtual void showInfo() const override;
    virtual int getTypeTag() const override;
    virtual string getExtra() const override;

    int getPages() const;
};

//==================== 杂志 ====================
class Magazine : public Book
{
private:
    int issueNo;        // 期号

public:
    Magazine();
    Magazine(string isbn_, string name_, string auth_, string pub_, int cnt_, int issue_);
    virtual ~Magazine();

    virtual void showInfo() const override;
    virtual int getTypeTag() const override;
    virtual string getExtra() const override;

    int getIssue() const;
};

//==================== 电子资源 ====================
class EBook : public Book
{
private:
    string url;         // 下载链接

public:
    EBook();
    EBook(string isbn_, string name_, string auth_, string pub_, int cnt_, string url_);
    virtual ~EBook();

    virtual void showInfo() const override;
    virtual int getTypeTag() const override;
    virtual string getExtra() const override;

    string getUrl() const;
};

#endif