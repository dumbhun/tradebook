
#include "../include/OrderBook.h"

#include <iostream>
#include <chrono>
#include <random>
#include <cstdint>
#include <vector>
#include <algorithm>

using namespace std;
using namespace chrono;

const uint64_t NUM_ORDERS = 100000;

void runBenchmark(const string& name, Side side, bool mixed) {

    OrderBook book;

    mt19937_64 rng(42);

    uniform_int_distribution<int64_t> priceDist(9900, 10100);
    uniform_int_distribution<uint32_t> quantityDist(1, 100);

    vector<double> latencies;
    latencies.reserve(NUM_ORDERS);

    auto totalStart = steady_clock::now();

    for(uint64_t i = 1; i <= NUM_ORDERS; i++) {

        int64_t price = priceDist(rng);
        uint32_t quantity = quantityDist(rng);

        Side currentSide = side;

        if(mixed)
            currentSide = (i % 2 == 0) ? Side::BUY : Side::SELL;

        Order order(
            i,
            currentSide,
            OrderType::LIMIT,
            price,
            quantity,
            i
        );

        auto start = steady_clock::now();

        book.addOrder(order);

        auto stop = steady_clock::now();

        double latency =
            duration<double, micro>(stop - start).count();

        latencies.push_back(latency);
    }

    auto totalStop = steady_clock::now();

    sort(latencies.begin(), latencies.end());

    double totalTime =
        duration<double, milli>(totalStop - totalStart).count();

    double throughput = NUM_ORDERS / (totalTime / 1000.0);

    auto percentile = [&](double p) {
        size_t index = static_cast<size_t>(
            p * (latencies.size() - 1)
        );
        return latencies[index];
    };

    cout << "\n========== " << name << " ==========\n";

    cout << "Orders: " << NUM_ORDERS << '\n';

    cout << "Total Time: " << totalTime << " ms\n";

    cout << "Throughput: " << throughput
         << " orders/second\n";

    cout << "P50 Latency: " << percentile(0.50) << " us\n";

    cout << "P95 Latency: " << percentile(0.95) << " us\n";

    cout << "P99 Latency: " << percentile(0.99) << " us\n";

    cout << "Active Orders: "
         << book.getActiveOrderCount() << '\n';
}

int main() {

    cout << "\n========== TRADEBOOK PERFORMANCE ==========\n";

    runBenchmark("BUY ONLY", Side::BUY, false);

    runBenchmark("SELL ONLY", Side::SELL, false);

    runBenchmark("MIXED BUY/SELL", Side::BUY, true);

    cout << "\n========== BENCHMARK COMPLETE ==========\n";

    return 0;
}
