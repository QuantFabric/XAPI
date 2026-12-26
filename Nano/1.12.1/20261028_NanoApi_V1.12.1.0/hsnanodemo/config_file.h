
#pragma once //防止头文件重复包含定义

#include <os_common.h>

#define CONFIG_MAX_LINE_COUNT	1024
#define CONFIG_MAX_LINE_LENGTH	1024

class CConfigFile//: public CConfigInterface  
{
public:
	CConfigFile();
	~CConfigFile();
	int  Load(const char *szFileName);
	int  Save(const char *szFileName);
	const char *  GetString(const char *szSection, const char *szEntry, const char *szDefault);
	int  GetInt(const char *szSection, const char *szEntry, int iDefault);
	char GetChar(const char *szSection, const char *szEntry, char cDefault);
	double GetDouble(const char *szSection, const char *szEntry, double dDefault);
	int  SetString(const char *szSection, const char *szEntry, const char *szValue);
	int  SetInt(const char *szSection, const char *szEntry, int iValue);

private:
	char *		m_lines[CONFIG_MAX_LINE_COUNT];
	int			m_nLineCount;
	unsigned long	m_ulRef;
};
