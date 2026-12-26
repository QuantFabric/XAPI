
#include "config_file.h"

CConfigFile::CConfigFile()
{
	//OutputDebugString("CConfigFile::CConfigFile");
	m_nLineCount = 0;
	memset(m_lines, 0, sizeof(m_lines));
	m_ulRef = 0;
}

CConfigFile::~CConfigFile()
{
	//OutputDebugString("CConfigFile::~CConfigFile()\n");
	for (int i = 0; i < CONFIG_MAX_LINE_COUNT; i ++)
	{
		delete []m_lines[i];
	}
}

int CConfigFile::Load(const char *szFileName)
{
	FILE *fp = fopen(szFileName, "rt");
	if (fp != nullptr)
	{
		m_nLineCount = 0;
		if (m_lines[m_nLineCount] == nullptr)
		{
			m_lines[m_nLineCount] = NEW char[CONFIG_MAX_LINE_LENGTH];
			m_lines[m_nLineCount][0] = '\0';
		}

		while(fgets(m_lines[m_nLineCount], CONFIG_MAX_LINE_LENGTH, fp) != NULL)
		{
			char *lpStart = m_lines[m_nLineCount];

			// 去前空格
			while (*lpStart != '\0' && *lpStart == ' ')
				lpStart ++;

			size_t nLen = strlen(lpStart);
			char *lpEnd = lpStart + nLen - 1;

			// 去尾部的空格、换行等
			while (lpEnd >= lpStart && (*lpEnd == ' ' || *lpEnd == '\r' || *lpEnd == '\n'))
				lpEnd --;
			*(++ lpEnd) = '\0';

			nLen = lpEnd - lpStart;

			// 移动字符串到开头
			if (lpStart != m_lines[m_nLineCount])
			{
				memmove(m_lines[m_nLineCount], lpStart, nLen + 1);
			}

			m_nLineCount ++;
			if (m_nLineCount >= CONFIG_MAX_LINE_COUNT)
			{
				break;
			}
			if (m_lines[m_nLineCount] == nullptr)
			{
				m_lines[m_nLineCount] = new(std::nothrow) char[CONFIG_MAX_LINE_LENGTH];
				m_lines[m_nLineCount][0] = '\0';
			}
		}

		fclose(fp);
		return 0;
	}

	return -6;
}

int CConfigFile::Save(const char *szFileName)
{
	FILE *fp = fopen(szFileName, "wt");
	if (fp != nullptr)
	{
		for (int i = 0; i < m_nLineCount; i ++)
		{
			fprintf(fp, "%s\n", m_lines[i]);
		}

		fclose(fp);
		return 0;
	}

	return -6;
}

const char *CConfigFile::GetString(const char *szSection, const char *szEntry, const char *szDefault)
{
	if (szSection == nullptr || szEntry == nullptr)
		return szDefault;

	size_t nSectionLen = strlen(szSection);
	size_t nEntryLen = strlen(szEntry);
	if (nSectionLen == 0 || nEntryLen == 0)
		return szDefault;

	for (int i = 0; i < m_nLineCount; i ++)
	{
		char *szLine = m_lines[i];
		size_t nLen = strlen(szLine);
		if (nLen == nSectionLen + 2)
		{
			if (szLine[0] != '[' || szLine[nLen - 1] != ']')
				continue;
			if (memcmp(szSection, szLine + 1, nSectionLen) != 0)
				continue;

			// 已找到Section，开始找Entry
			for (int j = i + 1; j < m_nLineCount; j ++)
			{
				char *szLine_j = m_lines[j];
				
				// 到下一Section了
				if (szLine_j[0] == '[')
					return szDefault;

				 // 跳过注释
				if(szLine_j[0] == ';' || szLine_j[0] == '#')
					continue;

				if (nEntryLen + 1 > strlen(szLine_j))
				{
					continue;
				}

				// 找到Entry，返回后面的数据
				if (memcmp(szLine_j, szEntry, nEntryLen) == 0 && szLine_j[nEntryLen] == '=')
				{
					return szLine_j + nEntryLen + 1;
				}
			}
		}
	}

	return szDefault;
}

int CConfigFile::GetInt(const char *szSection, const char *szEntry, int iDefault)
{
	const char *szVal = GetString(szSection, szEntry, nullptr);
	if (szVal != nullptr)
	{
		return atoi(szVal);
	}

	return iDefault;
}

char CConfigFile::GetChar(const char *szSection, const char *szEntry, char cDefault)
{
	const char *szVal = GetString(szSection, szEntry, nullptr);
	if (szVal != nullptr)
	{
		return szVal[0];
	}

	return cDefault;	
}
double CConfigFile::GetDouble(const char *szSection, const char *szEntry, double dDefault)
{
	const char *szVal = GetString(szSection, szEntry, nullptr);
	if (szVal != nullptr)
	{
		return atof(szVal);
	}

	return dDefault;
}



int CConfigFile::SetString(const char *szSection, const char *szEntry, const char *szValue)
{	
	if (szSection == nullptr || szEntry == nullptr || szValue == nullptr)
		return -13;

	size_t nSectionLen = strlen(szSection);
	size_t nEntryLen = strlen(szEntry);
	size_t nValueLen = strlen(szValue);

	if (nSectionLen == 0 || nEntryLen == 0
		|| nSectionLen + 2 >= CONFIG_MAX_LINE_LENGTH || nEntryLen + 1 + nValueLen >= CONFIG_MAX_LINE_LENGTH)
		return -13;

	for (int i = 0; i < m_nLineCount; i ++)
	{
		char *szLine = m_lines[i];
		size_t nLen = strlen(szLine);
		if (nLen == nSectionLen + 2)
		{
			// 开始找Section
			if (szLine[0] != '[' || szLine[nLen - 1] != ']')
				continue;
			if (memcmp(szSection, szLine + 1, nLen - 2) != 0)
				continue;

			// 已经找到Section，开始找Entry
			for (int j = i + 1; j < m_nLineCount; j ++)
			{
				char *szLine_j = m_lines[j];
				
				// 跳过注释行、空行
				if(szLine_j[0] == ';' || szLine_j[0] == '#' || szLine_j[0] == '\0')
                {
                    ;
                }
                else
                {
                    if (nEntryLen < strlen(szLine_j) + 1)
                    {
                        // 已存在Entry，更新
                        if ((szLine_j[nEntryLen] == '=') && (memcmp(szLine_j, szEntry, nEntryLen) == 0))
                        {
                            memcpy(szLine_j + nEntryLen + 1, szValue, nValueLen + 1);
                            return 0;
                        }
                    }
                }
				
				// 是否到下一Section或者结尾
				if (szLine_j[0] == '[' || j + 1 >= m_nLineCount)
				{
					if (m_nLineCount < CONFIG_MAX_LINE_COUNT)
					{
						if (j + 1 >= m_nLineCount)
						{
							j ++;
						}
						else
						{
							char *p = m_lines[m_nLineCount];
							memmove(m_lines + j + 1, m_lines + j, (m_nLineCount - j) * sizeof(char *));
							m_lines[j] = p;
						}

						if (m_lines[j] == nullptr)
						{
							m_lines[j] = new(std::nothrow) char[CONFIG_MAX_LINE_LENGTH];
						}
						memcpy(m_lines[j], szEntry, nEntryLen);
						m_lines[j][nEntryLen] = '=';

						memcpy(&m_lines[j][nEntryLen + 1], szValue, nValueLen + 1);

						m_nLineCount ++;

						return 0;
					}
					return -7;
				}
			}
		}
	}

	// Section不存在
	if (m_nLineCount + 1 < CONFIG_MAX_LINE_COUNT)
	{
		if (m_lines[m_nLineCount] == nullptr)
		{
			m_lines[m_nLineCount] = new(std::nothrow) char[CONFIG_MAX_LINE_LENGTH];
		}
		m_lines[m_nLineCount][0] = '[';
		memcpy(&m_lines[m_nLineCount][1], szSection, nSectionLen);
		m_lines[m_nLineCount][nSectionLen + 1] = ']';
		m_lines[m_nLineCount][nSectionLen + 2] = '\0';
		m_nLineCount ++;

		if (m_lines[m_nLineCount] == nullptr)
		{
			m_lines[m_nLineCount] = new(std::nothrow) char[CONFIG_MAX_LINE_LENGTH];
		}
		memcpy(m_lines[m_nLineCount], szEntry, nEntryLen);
		m_lines[m_nLineCount][nEntryLen] = '=';

		memcpy(&m_lines[m_nLineCount][nEntryLen + 1], szValue, nValueLen + 1);

		m_nLineCount ++;

		return 0;
	}

	return -7;
}

int CConfigFile::SetInt(const char *szSection, const char *szEntry, int iValue)
{
	char szBuf[32];
	sprintf(szBuf, "%d", iValue);
	return SetString(szSection, szEntry, szBuf);
}
