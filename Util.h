#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <vector>
#include <sstream>

using namespace std;

//---------------------------------------------------------
// 按分隔符切分一行文本
// 解决的问题：用 cin >> 或 ifs >> 读字符串时，遇到空格就截断，
//             书名/作者名里带空格会读错。改成 getline + 分隔符即可。
//---------------------------------------------------------
inline vector<string> splitLine(const string& line, char sep)
{
    vector<string> res;
    string item;
    stringstream ss(line);
    while (getline(ss, item, sep))
    {
        // 去掉 Windows 换行留下的 '\r'
        while (!item.empty() && (item.back() == '\r' || item.back() == '\n'))
            item.pop_back();
        res.push_back(item);
    }
    return res;
}

// 把字符串转成整数，转换失败返回 0
inline int toInt(const string& s)
{
    if (s.empty()) return 0;
    try
    {
        return stoi(s);
    }
    catch (...)
    {
        return 0;
    }
}

// 把字符串转成浮点数，转换失败返回 0
inline double toDouble(const string& s)
{
    if (s.empty()) return 0.0;
    try
    {
        return stod(s);
    }
    catch (...)
    {
        return 0.0;
    }
}

#endif