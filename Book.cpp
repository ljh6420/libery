#include "Book.h"

//==================== Book 基类 ====================
Book::Book() : isbn(""), bookName(""), author(""), publisher(""), count(0) {}

Book::Book(string isbn_, string name_, string auth_, string pub_, int cnt_)
    : isbn(isbn_), bookName(name_), author(auth_), publisher(pub_), count(cnt_)
{
}

Book::~Book() {}//虚析构

string Book::getIsbn() const { return isbn; }
string Book::getBookName() const { return bookName; }
string Book::getAuthor() const { return author; }
string Book::getPublisher() const { return publisher; }
int Book::getCount() const { return count; }
void Book::setCount(int c) { count = c; }

//==================== NormalBook ====================
NormalBook::NormalBook() : Book(), pages(0) {}

NormalBook::NormalBook(string isbn_, string name_, string auth_, string pub_, int cnt_, int pages_)
    : Book(isbn_, name_, auth_, pub_, cnt_), pages(pages_)
{
}

NormalBook::~NormalBook() {}

void NormalBook::showInfo() const
{
    cout << "[普通图书] ISBN:" << isbn
         << "  书名:" << bookName
         << "  作者:" << author
         << "  出版社:" << publisher
         << "  页数:" << pages
         << "  馆藏:" << count << endl;
}

int NormalBook::getTypeTag() const { return 0; }
//把页数转换为字符串用于文件保存
string NormalBook::getExtra() const
{
    return to_string(pages);
}
    
int NormalBook::getPages() const { return pages; }

//==================== Magazine ====================
Magazine::Magazine() : Book(), issueNo(0) {}
//调用父类构造函数初始化基类成员
Magazine::Magazine(string isbn_, string name_, string auth_, string pub_, int cnt_, int issue_)
    : Book(isbn_, name_, auth_, pub_, cnt_), issueNo(issue_)
{
}

Magazine::~Magazine() {}

void Magazine::showInfo() const
{
    cout << "[杂志]     ISBN:" << isbn
         << "  刊名:" << bookName
         << "  作者:" << author
         << "  出版社:" << publisher
         << "  期号:" << issueNo
         << "  馆藏:" << count << endl;
}

int Magazine::getTypeTag() const { return 1; }

string Magazine::getExtra() const
{
    return to_string(issueNo);
}

int Magazine::getIssue() const { return issueNo; }

//==================== EBook ====================
EBook::EBook() : Book(), url("") {}

EBook::EBook(string isbn_, string name_, string auth_, string pub_, int cnt_, string url_)
    : Book(isbn_, name_, auth_, pub_, cnt_), url(url_)
{
}

EBook::~EBook() {}

void EBook::showInfo() const
{
    cout << "[电子资源] ISBN:" << isbn
         << "  书名:" << bookName
         << "  作者:" << author
         << "  出版社:" << publisher
         << "  链接:" << url
         << "  馆藏:" << count << endl;
}
//重写纯虚函数，打印信息
int EBook::getTypeTag() const { return 2; }

string EBook::getExtra() const { return url; }

string EBook::getUrl() const { return url; }