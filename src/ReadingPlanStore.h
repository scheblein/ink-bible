#pragma once

#include <ArduinoJson.h>
#include <PersistableStore.h>
#include <ReadingPlan.h>

#include <cstddef>
#include <cstdint>

class ReadingPlanStore : public PersistableStore<ReadingPlanStore> {
  ReadingPlanStore() = default;

  friend class PersistableStore<ReadingPlanStore>;

 public:
  static const char* getFilePath() { return "/.crosspoint/reading_plan.json"; }
  void toJson(JsonDocument& doc) const;
  bool fromJson(JsonVariantConst doc);

  // Per-item completion within a day: items 0..chapterCount-1 are chapters, item chapterCount is the Psalm.
  bool isItemCompleted(int dayIndex, int itemIndex) const;
  void setItemCompleted(int dayIndex, int itemIndex, bool completed);
  void toggleItem(int dayIndex, int itemIndex);
  int firstIncompleteItem(int dayIndex) const;
  int dayCompletedItemCount(int dayIndex) const;

  // Whole-day completion: true when every chapter and the Psalm for that day are checked.
  bool isDayCompleted(int dayIndex) const;
  void toggleDay(int dayIndex);

  int completedCount() const;
  int firstIncompleteDay() const;
  void resetAll();

  // Lazily loads from SD once per session so boot pays zero SD I/O unless opened.
  void ensureLoaded();

 private:
  static uint16_t requiredMask(int dayIndex);

  // One bitmask per day (max 10 items/day: up to 9 chapters + 1 Psalm; fits in uint16_t).
  uint16_t dayMasks[ReadingPlan::DAY_COUNT]{};
  bool loaded = false;
};

#define READING_PLAN_STORE ReadingPlanStore::getInstance()
