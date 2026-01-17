#include <mutex>
#include <condition_variable>

class barrier {
public:
    barrier(unsigned pool_size);
    void arrive_and_wait();

private:
    bool current_instance = true;
    unsigned counter = 0;
    const unsigned pool_size;
    std::mutex m;
    std::condition_variable cv;
};

barrier::barrier(unsigned ps) : pool_size(ps) {}

void barrier::arrive_and_wait() {
    std::unique_lock<std::mutex> l{ m };
    bool my_barrier = current_instance;

    if (++counter < pool_size) {
        do {
            cv.wait(l);
        } while (my_barrier == current_instance);
    }
    else {
        counter = 0;
        current_instance = !current_instance;
        cv.notify_all();
    }
}

class Semaphore {
private:
    const unsigned max_threads;
    unsigned passed = 0;
    std::mutex m;
    std::condition_variable cv;

public:
    Semaphore(unsigned max_thr) : max_threads(max_thr) {}
    void acquire();
    void release();
};

void Semaphore::acquire() {
    std::unique_lock<std::mutex> l{ m };

    while (passed >= max_threads) {
        cv.wait(l);
    }
    passed++;
}

void Semaphore::release() {
    std::unique_lock<std::mutex> l{ m };
    passed--;

    cv.notify_all();
}