#include "ReadingPlanStore.h"

#include <cstring>
#include <memory>
#include <new>

namespace {

constexpr char HEX_DIGITS[] = "0123456789abcdef";

int hexNibble(const char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
  if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
  return -1;
}

}  // namespace

uint16_t ReadingPlanStore::requiredMask(const int dayIndex) {
  if (dayIndex < 0 || dayIndex >= ReadingPlan::DAY_COUNT) return 0;
  const int items = ReadingPlan::itemCount(ReadingPlan::DAYS[dayIndex]);
  if (items <= 0 || items > 16) return 0;
  return static_cast<uint16_t>((1u << items) - 1u);
}

void ReadingPlanStore::toJson(JsonDocument& doc) const {
  // 4 hex chars per uint16_t * 358 days = 1432 chars (+ NUL); heap-allocated to keep task stacks small.
  constexpr size_t bufLen = static_cast<size_t>(ReadingPlan::DAY_COUNT) * 4 + 1;
  std::unique_ptr<char[]> hexBuf(new (std::nothrow) char[bufLen]);
  if (!hexBuf) return;
  for (int i = 0; i < ReadingPlan::DAY_COUNT; ++i) {
    const uint16_t m = dayMasks[i];
    const size_t pos = static_cast<size_t>(i) * 4;
    hexBuf[pos] = HEX_DIGITS[(m >> 12) & 0x0F];
    hexBuf[pos + 1] = HEX_DIGITS[(m >> 8) & 0x0F];
    hexBuf[pos + 2] = HEX_DIGITS[(m >> 4) & 0x0F];
    hexBuf[pos + 3] = HEX_DIGITS[m & 0x0F];
  }
  hexBuf[bufLen - 1] = '\0';
  doc["v"] = 1;
  doc["masks"] = hexBuf.get();
}

bool ReadingPlanStore::fromJson(JsonVariantConst doc) {
  std::memset(dayMasks, 0, sizeof(dayMasks));
  if ((doc["v"] | 0) != 1) {
    return true;
  }

  const char* hex = doc["masks"] | "";
  const size_t hexLen = std::strlen(hex);
  const size_t daysToRead =
      (hexLen / 4 < static_cast<size_t>(ReadingPlan::DAY_COUNT)) ? (hexLen / 4) : ReadingPlan::DAY_COUNT;
  for (size_t i = 0; i < daysToRead; ++i) {
    const int n0 = hexNibble(hex[i * 4]);
    const int n1 = hexNibble(hex[i * 4 + 1]);
    const int n2 = hexNibble(hex[i * 4 + 2]);
    const int n3 = hexNibble(hex[i * 4 + 3]);
    if (n0 < 0 || n1 < 0 || n2 < 0 || n3 < 0) {
      std::memset(dayMasks, 0, sizeof(dayMasks));
      return false;
    }
    const uint16_t raw = static_cast<uint16_t>((n0 << 12) | (n1 << 8) | (n2 << 4) | n3);
    dayMasks[i] = raw & requiredMask(static_cast<int>(i));
  }
  return true;
}

bool ReadingPlanStore::isItemCompleted(const int dayIndex, const int itemIndex) const {
  if (dayIndex < 0 || dayIndex >= ReadingPlan::DAY_COUNT) return false;
  const int items = ReadingPlan::itemCount(ReadingPlan::DAYS[dayIndex]);
  if (itemIndex < 0 || itemIndex >= items) return false;
  return (dayMasks[dayIndex] & (1u << itemIndex)) != 0;
}

void ReadingPlanStore::setItemCompleted(const int dayIndex, const int itemIndex, const bool completed) {
  if (dayIndex < 0 || dayIndex >= ReadingPlan::DAY_COUNT) return;
  const int items = ReadingPlan::itemCount(ReadingPlan::DAYS[dayIndex]);
  if (itemIndex < 0 || itemIndex >= items) return;
  const uint16_t mask = static_cast<uint16_t>(1u << itemIndex);
  if (completed) {
    dayMasks[dayIndex] |= mask;
  } else {
    dayMasks[dayIndex] &= static_cast<uint16_t>(~mask);
  }
}

void ReadingPlanStore::toggleItem(const int dayIndex, const int itemIndex) {
  if (dayIndex < 0 || dayIndex >= ReadingPlan::DAY_COUNT) return;
  const int items = ReadingPlan::itemCount(ReadingPlan::DAYS[dayIndex]);
  if (itemIndex < 0 || itemIndex >= items) return;
  dayMasks[dayIndex] ^= static_cast<uint16_t>(1u << itemIndex);
}

int ReadingPlanStore::firstIncompleteItem(const int dayIndex) const {
  if (dayIndex < 0 || dayIndex >= ReadingPlan::DAY_COUNT) return -1;
  const int items = ReadingPlan::itemCount(ReadingPlan::DAYS[dayIndex]);
  for (int i = 0; i < items; ++i) {
    if (!isItemCompleted(dayIndex, i)) return i;
  }
  return -1;
}

int ReadingPlanStore::dayCompletedItemCount(const int dayIndex) const {
  if (dayIndex < 0 || dayIndex >= ReadingPlan::DAY_COUNT) return 0;
  const uint16_t m = dayMasks[dayIndex] & requiredMask(dayIndex);
  int count = 0;
  for (uint16_t v = m; v != 0; v &= static_cast<uint16_t>(v - 1)) {
    ++count;
  }
  return count;
}

bool ReadingPlanStore::isDayCompleted(const int dayIndex) const {
  const uint16_t req = requiredMask(dayIndex);
  return req != 0 && (dayMasks[dayIndex] & req) == req;
}

void ReadingPlanStore::toggleDay(const int dayIndex) {
  const uint16_t req = requiredMask(dayIndex);
  if (req == 0) return;
  dayMasks[dayIndex] = isDayCompleted(dayIndex) ? 0 : req;
}

int ReadingPlanStore::completedCount() const {
  int count = 0;
  for (int i = 0; i < ReadingPlan::DAY_COUNT; ++i) {
    if (isDayCompleted(i)) ++count;
  }
  return count;
}

int ReadingPlanStore::firstIncompleteDay() const {
  for (int i = 0; i < ReadingPlan::DAY_COUNT; ++i) {
    if (!isDayCompleted(i)) return i;
  }
  return ReadingPlan::DAY_COUNT - 1;
}

void ReadingPlanStore::resetAll() { std::memset(dayMasks, 0, sizeof(dayMasks)); }

void ReadingPlanStore::ensureLoaded() {
  if (loaded) return;
  loadFromFile();
  loaded = true;
}
