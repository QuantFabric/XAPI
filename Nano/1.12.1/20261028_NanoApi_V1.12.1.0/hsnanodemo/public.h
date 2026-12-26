#pragma once //防止头文件重复包含定义

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <stdarg.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/un.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <dlfcn.h>
#include <assert.h>
#include <poll.h>
#include <unistd.h>
#include <netdb.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <sys/utsname.h>
#include <sys/types.h>
#include <pwd.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <functional>
#include <atomic>
#include <iconv.h>

using namespace std;

#define SDK_OK	0

template <size_t LEN>
using TestArray = char[LEN];
template<size_t LEN>
inline static int ParseIntRight(int64_t iValue, TestArray<LEN>& Buf,size_t& iStrlen = 0)
{
    iStrlen = 0;
    if (LEN < 2)
    {
        Buf[0] = '\0';
        return -1;
    }
    Buf[LEN - 1] = '\0';
    int32_t pos = LEN - 2;
    if (pos >= 0)
    {
        if (iValue == 0)
        {
            iStrlen++;
            // 0需要特殊处理
            Buf[pos] = '0';
            pos--;
        }
        else
        {
            // 逐位处理
            int64_t tmpValue = 0;
            while ((iValue > 0 ) && (pos >= 0))
            {
                iStrlen++;
                tmpValue = iValue % 10;
                iValue = iValue / 10;
                Buf[pos] = static_cast<char>(tmpValue + '0');
                pos--;
            }
        }
    }

    return pos;
}

template<size_t LEN>
inline static int ParseIntRightEx(int64_t iValue,TestArray<LEN>& Buf, size_t& iStrlen = 0)
{
    int32_t pos = ParseIntRight(iValue, Buf, iStrlen);
    if (pos >= 0)
    {
        memmove(Buf, Buf + pos + 1, LEN - 1 - pos);
    }
    return pos;
}

uint64_t get_current_nano_time();
void SwitchTime_MS(uint64_t intTime, int32_t& refTime, int16_t& refMilliseconds);
void SwitchTime_US(uint64_t intTime, int32_t& refTime, int32_t& refMicroseconds);
//等待时间，单位为ns
void MySleep(int64_t iTimeNs);


//GBK2UTF8
class CConvertFromGBK2UTF8
{
    const static int MAX_BUFF_SIZE = 4096;
    iconv_t m_conversionDescriptor = (iconv_t)-1;
    char m_outputBuffer[CConvertFromGBK2UTF8::MAX_BUFF_SIZE];

public:
    CConvertFromGBK2UTF8()
    {
        m_conversionDescriptor = iconv_open("utf8", "gbk");
    }

    ~CConvertFromGBK2UTF8()
    {
        if (m_conversionDescriptor != (iconv_t)-1)
        {
            (void)iconv_close(m_conversionDescriptor);
            m_conversionDescriptor = (iconv_t)-1;
        }
    }

    const char* ConvertToUTF8(const char* inbuf)
    {
        if (nullptr != inbuf)
        {
            char* inBufferPtr = const_cast<char*>(inbuf);
            size_t inlen = strnlen(inbuf, CConvertFromGBK2UTF8::MAX_BUFF_SIZE);

            char* outBufferPtr = m_outputBuffer;
            size_t outlen = CConvertFromGBK2UTF8::MAX_BUFF_SIZE;
            size_t len = iconv(m_conversionDescriptor, &inBufferPtr, &inlen, &outBufferPtr, &outlen);
            if (len <= CConvertFromGBK2UTF8::MAX_BUFF_SIZE)
            {
                m_outputBuffer[CConvertFromGBK2UTF8::MAX_BUFF_SIZE - outlen] = '\0';
                return m_outputBuffer;
            }
        }
        return nullptr;
    }
};

//UTF82GBK
class CConvertFromUTF82GBK
{
    const static int MAX_BUFF_SIZE = 4096;
    iconv_t m_conversionDescriptor = (iconv_t)-1;
    char m_outputBuffer[CConvertFromUTF82GBK::MAX_BUFF_SIZE];

public:
    CConvertFromUTF82GBK()
    {
        m_conversionDescriptor = iconv_open("gbk", "utf8");
    }
    
    ~CConvertFromUTF82GBK()
    {
        if (m_conversionDescriptor != (iconv_t)-1)
        {
            (void)iconv_close(m_conversionDescriptor);
            m_conversionDescriptor = (iconv_t)-1;
        }
    }

    const char* ConvertToGBK(const char* inbuf)
    {
        if (nullptr != inbuf)
        {
            char* inBufferPtr = const_cast<char*>(inbuf);
            size_t inlen = strnlen(inbuf, CConvertFromUTF82GBK::MAX_BUFF_SIZE);

            char* outBufferPtr = m_outputBuffer;
            size_t outlen = CConvertFromUTF82GBK::MAX_BUFF_SIZE;
            size_t len = iconv(m_conversionDescriptor, &inBufferPtr, &inlen, &outBufferPtr, &outlen);
            if (len <= CConvertFromUTF82GBK::MAX_BUFF_SIZE)
            {
                m_outputBuffer[CConvertFromUTF82GBK::MAX_BUFF_SIZE - outlen] = '\0';
                return m_outputBuffer;
            }
        }
        return nullptr;
    }
};
