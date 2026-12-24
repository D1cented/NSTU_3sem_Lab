#pragma once
#include <condition_variable>
#include <mutex>



//   новые читатели могут зайти, даже если писатели уже ждут. Писатель может голодать.

//   если писатель ждёт, новые читатели не заходят, пока писатель не отработает.
class ReadersWriters {
public:
    explicit ReadersWriters(bool writersPriority);

    void readLock();
    void readUnlock();
    void writeLock();
    void writeUnlock();

private:
    std::mutex mutex_;
    std::condition_variable readersCv_;
    std::condition_variable writersCv_;

    int activeReaders_ = 0;
    int activeWriters_ = 0;   // 0 или 1
    int waitingReaders_ = 0;
    int waitingWriters_ = 0;
    bool writersPriority_;
};


void runReadersWritersDemo();
