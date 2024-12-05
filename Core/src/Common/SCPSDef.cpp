#include<Common/SCPSDef.h>

std::vector<std::string> CommonFunc::splitString(const std::string &_originStr, const char &_delimiter)
{
    std::stringstream ss(_originStr);
    std::vector<std::string> result;
    std::string token = "";

    while (std::getline(ss, token, _delimiter))
    {
        result.emplace_back(QString(token.c_str()).trimmed().toStdString());
    }

    return result;
}

void CommonFunc::replaceSubString(std::string &_originString, const std::string &_oldString, const std::string &_newString)
{
    int nPos = 0;
    while (true)
    {
        nPos = _originString.find(_oldString, nPos);
        if (std::string::npos == nPos)
        {
            break;
        }
        _originString.replace(nPos, _oldString.length(), _newString);
        nPos += _oldString.length();
    }
}

std::string CommonFunc::generateOTP(const int& _digitNum)
{
    // Need to impl generate logic here...
    return "1234";
}
