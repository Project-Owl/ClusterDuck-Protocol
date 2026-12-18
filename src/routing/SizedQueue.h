#pragma once

#include "../utils/DuckLogger.h"
#include <algorithm>
#include <deque>
#include <optional>
#include "../CdpPacket.h"

class SizedQueue {
  public:
  SizedQueue(size_t maxSize = CDPCFG_MAX_QUEUE_SIZE, size_t priorityReserve = 0)
      : maxSize(maxSize), priorityReserve(std::min(maxSize, priorityReserve)) {}

  bool enqueue(const CdpPacket& packet, bool priority = false) {
    return tryEnqueue(packet, priority) == Admission::Accepted;
  }

  enum class Admission { Accepted, Full, Reserved };
  Admission tryEnqueue(const CdpPacket& packet, bool priority) {
    priority = priority && priorityReserve != 0;
    if (packetQueue.size() >= maxSize) {
      loginfo_ln("[ROUTER] packet queue max size exceeded");
      ++dropped;
      return Admission::Full;
    }
    if (!priority && packetQueue.size() - prioritySize >= maxSize - priorityReserve) {
      loginfo_ln("[ROUTER] packet queue priority reserve reached");
      ++dropped;
      return Admission::Reserved;
    }

    // Keep FIFO order in each class and share a single total capacity.
    if (priority) {
      packetQueue.emplace(packetQueue.begin() + prioritySize, packet);
      ++prioritySize;
    } else {
      packetQueue.emplace_back(packet);
    }
    ++accepted;
    highWater = std::max(highWater, packetQueue.size());
    loginfo_ln("[ROUTER] queue size: %zu", packetQueue.size());
    return Admission::Accepted;
  }

  std::optional<CdpPacket> dequeue() {
    if (packetQueue.empty()) return std::nullopt;

    CdpPacket packet = packetQueue.front().packet;
    packetQueue.pop_front();
    if (prioritySize != 0) --prioritySize;
    return packet;
  }

  void clear() {
    cleared += packetQueue.size();
    packetQueue.clear();
    prioritySize = 0;
  }

  const CdpPacket* front() const { return packetQueue.empty() ? nullptr : &packetQueue.front().packet; }
  size_t size() const { return packetQueue.size(); }
  size_t priorityDepth() const { return prioritySize; }

  // The head of either FIFO class can be the oldest waiting packet.
  uint32_t oldestAgeMs(uint32_t now) const {
    if (packetQueue.empty()) return 0;
    uint32_t age = now - packetQueue.front().at;
    if (prioritySize && prioritySize < size())
      age = std::max(age, uint32_t(now - packetQueue[prioritySize].at));
    return age;
  }

  size_t highWater = 0;
  uint32_t accepted = 0, dropped = 0, cleared = 0;

private:
  size_t maxSize;
  size_t priorityReserve;
  size_t prioritySize = 0;
  struct Entry {
    explicit Entry(const CdpPacket& value) : packet(value), at(millis()) {}
    CdpPacket packet;
    uint32_t at;
  };
  std::deque<Entry> packetQueue;
};
