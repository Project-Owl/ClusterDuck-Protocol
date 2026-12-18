// Run from the repository root with a C++17 host compiler.
// c++ -std=c++17 tests/data-tx-queue.cpp -o /tmp/cdp-queue && /tmp/cdp-queue
#include <cassert>
#include <cstdint>
#include "../src/include/cdpcfg.h"

// Only the packet identity, clock and logger are needed to exercise SizedQueue.
#define DUCKLOGGER_H
#define loginfo_ln(...) ((void)0)
#define CDPPACKET_H
struct CdpPacket { unsigned id; };
static uint32_t now;
static uint32_t millis() { return now; }
#include "../src/routing/SizedQueue.h"

int main() {
  static_assert(CDPCFG_DATA_TX_QUEUE_SIZE == 16);
  static_assert(CDPCFG_MAX_QUEUE_SIZE == 10);
  using Admission = SizedQueue::Admission;

  SizedQueue ordinary;
  for (unsigned i = 0; i < 10; ++i) assert(ordinary.enqueue({i}));
  assert(!ordinary.enqueue({10}));

  SizedQueue data(CDPCFG_DATA_TX_QUEUE_SIZE, 2);
  now = UINT32_MAX - 9;
  for (unsigned i = 0; i < 14; ++i) assert(data.enqueue({i}));
  assert(data.tryEnqueue({14}, false) == Admission::Reserved);
  now = 5;
  assert(data.enqueue({20}, true));
  assert(data.enqueue({21}, true));
  assert(data.tryEnqueue({15}, false) == Admission::Full);
  assert(data.tryEnqueue({22}, true) == Admission::Full);
  assert(data.dropped == 3 && data.accepted == 16 && data.highWater == 16);
  assert(data.priorityDepth() == 2 && data.front()->id == 20);
  assert(data.oldestAgeMs(now) == 15);
  assert(data.dequeue()->id == 20);
  assert(data.dequeue()->id == 21);
  for (unsigned i = 0; i < 14; ++i) assert(data.dequeue()->id == i);
  assert(!data.front() && data.oldestAgeMs(now) == 0);

  assert(data.enqueue({23}, true));
  ++now;
  assert(data.enqueue({24}));
  assert(data.oldestAgeMs(now) == 1);
  data.clear();
  assert(data.priorityDepth() == 0 && data.oldestAgeMs(now) == 0);
  assert(data.cleared == 2 && data.highWater == 16);
}
