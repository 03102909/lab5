#include <iostream>
#include <chrono>
#include <thread>
#include <syncstream>
#include <future>

using namespace std;

void slow(const string& name) {
    this_thread::sleep_for(chrono::seconds(7));
    osyncstream(cout) << name << endl;
}

void quick(const string& name) {
    this_thread::sleep_for(chrono::seconds(1));
    osyncstream(cout) << name << endl;
}

void work() {
    auto start = chrono::steady_clock::now();

    promise<void> pA1, pA2, pB2;
    future<void> fA1 = pA1.get_future();
    future<void> fA2 = pA2.get_future();
    future<void> fB2 = pB2.get_future();

    auto th1 = async(launch::async, [&] {
        slow("A1");
        pA1.set_value();

        quick("B1");

        fB2.wait();

        quick("C");
    });

    auto th2 = async(launch::async, [&] {
        slow("A2");
        pA2.set_value();

        quick("B3");

        fB2.wait();

        quick("D");
    });

    fA1.wait();
    fA2.wait();

    quick("B2");
    pB2.set_value();

    th1.wait();
    th2.wait();

    auto end = chrono::steady_clock::now();
    auto sec = chrono::duration_cast<chrono::milliseconds>(end - start).count() / 1000.0;

    osyncstream(cout) << "Time: " << sec << " seconds" << endl;
    osyncstream(cout) << "Work is done!" << endl;
}

int main() {
    work();
    return 0;
}