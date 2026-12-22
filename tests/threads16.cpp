// The threads of 16-bit OS/2 programs (cooperative, from the C library):
// std::thread, mutex, condition_variable, thread_local, sleep_for,
// std::async and an exception in a thread. Prints ALL PASSED.
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <future>
#include <mutex>
#include <thread>
#include <vector>

static thread_local int tl = 7;
static int fails;

static void check(bool ok, const char *what)
{
    if (!ok) {
        std::printf("FAIL %s\n", what);
        fails++;
    }
}

int main()
{
    std::mutex m;
    int        count = 0;
    std::vector<std::thread> ts;
    for (int i = 0; i < 3; i++)
        ts.emplace_back([&, i] {
            tl = i * 100;
            for (int j = 0; j < 50; j++) {
                std::lock_guard<std::mutex> g(m);
                count++;
                std::this_thread::yield();
            }
            check(tl == i * 100, "thread_local in thread");
        });
    for (auto &t : ts)
        t.join();
    check(count == 150, "mutex count");
    check(tl == 7, "thread_local in main");

    std::condition_variable cv;
    bool ready = false;
    std::thread w([&] {
        std::unique_lock<std::mutex> l(m);
        cv.wait(l, [&] { return ready; });
    });
    {
        std::lock_guard<std::mutex> g(m);
        ready = true;
    }
    cv.notify_one();
    w.join();

    std::atomic<long> spins{0};
    std::atomic<bool> stop{false};
    std::thread s([&] { while (!stop) { spins++; std::this_thread::yield(); } });
    auto a = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::steady_clock::now() - a).count();
    stop = true;
    s.join();
    check(spins > 0 && ms >= 190 && ms < 600, "sleep_for while another runs");

    auto f = std::async(std::launch::async, [] { return 6 * 7; });
    check(f.get() == 42, "async");
#if __cpp_exceptions
    std::promise<int> p;
    auto pf = p.get_future();
    std::thread e([&] {
        try {
            throw 5;
        } catch (int v) {
            p.set_value(v);
        }
    });
    e.join();
    check(pf.get() == 5, "exception in thread");
#endif
    std::printf("slept %ld ms\n", (long)ms);
    std::puts(fails ? "FAILED" : "ALL PASSED");
    return fails != 0;
}
