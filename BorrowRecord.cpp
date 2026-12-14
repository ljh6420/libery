#include "BorrowRecord.h"
#include "Util.h"

BorrowRecord::BorrowRecord()
    : isbn(""), bookName(""), readerId(""), borrowDate(""), returnDate("未归还"), fine(0)
{
}

BorrowRecord::BorrowRecord(string isbn_, string bkname_, string rid_, string bdate_)
    : isbn(isbn_), bookName(bkname_), readerId(rid_), borrowDate(bdate_), returnDate("未归还"), fine(0)
{
}

void BorrowRecord::setReturn(string rdate_, double fine_)
{
    returnDate = rdate_;
    fine = fine_;
}

bool BorrowRecord::isReturned() const
{
    return returnDate != "未归还";
}

void BorrowRecord::show() const
{
    cout << "ISBN:" << isbn
         << "  书名:" << bookName
         << "  借阅人:" << readerId
         << "  借出:" << borrowDate
         << "  归还:" << returnDate
         << "  罚金:" << fine << "元" << endl;
}

// isbn|书名|借阅人|借出日期|归还日期|罚金
string BorrowRecord::toFileLine() const
{
    return isbn + "|" + bookName + "|" + readerId + "|" + borrowDate + "|"
        + returnDate + "|" + to_string(fine);
}

BorrowRecord BorrowRecord::fromFileLine(const string& line)
{
    vector<string> f = splitLine(line, '|');
    BorrowRecord rec;
    if (f.size() >= 6)
    {
        rec.isbn = f[0];
        rec.bookName = f[1];
        rec.readerId = f[2];
        rec.borrowDate = f[3];
        rec.returnDate = f[4];
        rec.fine = toDouble(f[5]);
    }
    return rec;
}