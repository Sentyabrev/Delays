#include <iostream>
#include <windows.h>

using namespace std;

class HRTimer{
    public:
    HRTimer(){
        LARGE_INTEGER freq;
        QueryPerformanceFrequency(&freq);
        frequency = freq.QuadPart;
    }

    long long getFrequency(){
        return frequency;
    }
    long long getTicks(){
        LARGE_INTEGER tick;
        QueryPerformanceCounter(&tick);
        return tick.QuadPart;
    }

    long long ticksToSeconds(long long tick){
        return tick / frequency;
    }
    long long ticksToMilliseconds(long long tick){
        return (tick * 1000) / frequency;
    }
    long long ticksToMicroseconds(long long tick){
        return (tick * 1000000) / frequency;
    }
    long long microsecondsToTicks(long long microsecond){
        return (microsecond * frequency) / 1000000 ;
    }

    double ticksToMinutes(long long tick){
        return static_cast<double>(tick / frequency) / 60.0;
    }
    double ticksToHours(long long tick){
        return static_cast<double>(tick / frequency) / 3600.0;
    }

    void ticksToTime(long long tick, long long* hours, long long* minutes, long long* seconds){
        long long tmp = tick / frequency;

        *hours = tmp / 3600;
        *minutes = tmp % 3600 / 60;
        *seconds = tmp % 3600 % 60;
    }

    private:
        long long frequency;
};

void HRDelay(HRTimer& t, long long microseconds){
    long long start = t.getTicks();
    long long targetTicks = t.microsecondsToTicks(microseconds);
    long long end = targetTicks + start;

    do{} while (t.getTicks() < end);
}

void setHighPriority() {
    HANDLE CurProcess = GetCurrentProcess();
    HANDLE CurThread = GetCurrentThread();
    SetPriorityClass(CurProcess, REALTIME_PRIORITY_CLASS);
    SetThreadPriority(CurThread, THREAD_PRIORITY_TIME_CRITICAL);
    SetThreadAffinityMask(CurThread, 2);
}
void resetPriority() {
    HANDLE CurProcess = GetCurrentProcess();
    HANDLE CurThread = GetCurrentThread();
    SetPriorityClass(CurProcess, NORMAL_PRIORITY_CLASS);
    SetThreadPriority(CurThread, THREAD_PRIORITY_NORMAL);
    SetThreadAffinityMask(CurThread, 0);
}


int main() {
    HRTimer t;

    const int size = 100000;

    long long buf[size];

    setHighPriority();
    for (int i = 0; i < size; i++){
        auto start = t.getTicks();

        HRDelay(t, 1);

        auto end = t.getTicks();
        buf[i] = end - start;
    }
    resetPriority();

    int max = 0, ind = 0, bursCnt = 0;
    for (int i = 0; i < size; i++){
        if(buf[i] > max){
            max = buf[i];
            ind = i;
        }
        if(buf[i] > 11)
            bursCnt++;
    }
    cout << "max " << max << " index " << ind << " burstCnt " << bursCnt << endl;

    return 0;
}