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
    priority = priority && priorityReserve != 0;
    if (packetQueue.size() >= maxSize) {
      loginfo_ln("[ROUTER] packet queue max size exceeded");
      ++dropped;
      return false;
    }
    if (!priority && packetQueue.size() - prioritySize >= maxSize - priorityReserve) {
      loginfo_ln("[ROUTER] packet queue priority reserve reached");
      ++dropped;
      return false;
    }

    // Keep FIFO order in each class and share a single total capacity.
    if (priority) {
      packetQueue.insert(packetQueue.begin() + prioritySize, packet);
      ++prioritySize;
    } else {
      packetQueue.push_back(packet);
    }
    ++accepted;
    highWater = std::max(highWater, packetQueue.size());
    loginfo_ln("[ROUTER] queue size: %zu", packetQueue.size());
    return true;
  }

  std::optional<CdpPacket> dequeue() {
    if (packetQueue.empty()) return std::nullopt;

    CdpPacket packet = packetQueue.front();
    packetQueue.pop_front();
    if (prioritySize != 0) --prioritySize;
    return packet;
  }

  void clear() {
    cleared += packetQueue.size();
    packetQueue.clear();
    prioritySize = 0;
  }

  const CdpPacket* front() const { return packetQueue.empty() ? nullptr : &packetQueue.front(); }
  size_t size() const { return packetQueue.size(); }
  size_t highWater = 0;
  uint32_t accepted = 0, dropped = 0, cleared = 0;

private:
  size_t maxSize;
  size_t priorityReserve;
  size_t prioritySize = 0;
  std::deque<CdpPacket> packetQueue;
};
