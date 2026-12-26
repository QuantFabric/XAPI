#include "public.h"

//等待时间，单位为ns
void MySleep(int64_t iTimeNs)
{
    int64_t  iTimeStampBegin = std::chrono::steady_clock::now().time_since_epoch().count();
    int64_t  iTimeStampEnd = iTimeStampBegin;
    while ((iTimeStampEnd - iTimeStampBegin) < iTimeNs)
    {
        iTimeStampEnd = std::chrono::steady_clock::now().time_since_epoch().count();
    } 
}

uint64_t get_current_nano_time()
{
	struct timespec tp = { 0 };
	clock_gettime(CLOCK_REALTIME, &tp);
	return ((uint64_t)tp.tv_sec) * 1000000000 + tp.tv_nsec;
}
void SwitchTime_MS(uint64_t intTime, int32_t& refTime, int16_t& refMilliseconds)
{
    // 将纳秒时间转换为秒时间
    std::chrono::nanoseconds nsTime(intTime); 
    std::chrono::seconds secTime = std::chrono::duration_cast<std::chrono::seconds>(nsTime);

    // 将秒时间转换为time_t类型的时间
    std::time_t time = std::chrono::system_clock::to_time_t(std::chrono::system_clock::time_point(secTime));

    // 将time_t类型的时间转换为本地时间的字符串表示
    std::tm* localTime = std::localtime(&time);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%H%M%S", localTime);

    refTime = atoi(buffer);

    //获取对应的ms
    uint64_t intTimeTmp =  intTime %1000000000;
    refMilliseconds = static_cast<int16_t> (intTimeTmp/1000000);

    return;
}

void SwitchTime_US(uint64_t intTime, int32_t& refTime, int32_t& refMicroseconds)
{
    // 将纳秒时间转换为秒时间
    std::chrono::nanoseconds nsTime(intTime); 
    std::chrono::seconds secTime = std::chrono::duration_cast<std::chrono::seconds>(nsTime);

    // 将秒时间转换为time_t类型的时间
    std::time_t time = std::chrono::system_clock::to_time_t(std::chrono::system_clock::time_point(secTime));

    // 将time_t类型的时间转换为本地时间的字符串表示
    std::tm* localTime = std::localtime(&time);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%H%M%S", localTime);

    refTime = atoi(buffer);

    //获取对应的ms
    uint64_t intTimeTmp =  intTime %1000000000;
    refMicroseconds = static_cast<int32_t> (intTimeTmp/1000);

    return;
}
