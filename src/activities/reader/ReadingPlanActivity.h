#pragma once

#include <ReadingPlan.h>

#include <cstdint>

#include "activities/UiListActivity.h"
#include "components/OptionPopup.h"

class ReadingPlanActivity final : public UiListActivity {
 public:
  explicit ReadingPlanActivity(GfxRenderer& renderer, MappedInputManager& mappedInput, bool canJumpToPassage,
                               int initialDayIndex = -1, int initialDetailRow = -1);

  void onEnter() override;
  void render(RenderLock&& lock) override;
  bool handleHomeGesture() override;

 private:
  enum class Stage : uint8_t { DayList, DayDetail, VideoQr };

  static constexpr uint32_t CHECK_HOLD_MS = 500;
  static constexpr int DAY_LIST_RESET_ROW = ReadingPlan::DAY_COUNT;

  bool canJumpToPassage = true;
  int initialDayIndex = -1;
  int initialDetailRow = -1;
  Stage stage = Stage::DayDetail;
  int selectedDayIndex = 0;
  OptionPopup optionPopup;

  // Scratch buffer for rowProvider (only one row is formatted at a time).
  char rowLabelBuf[80]{};
  static void provideRow(void* ctx, uint16_t index, freeink::ui::ListItem& item);

  int detailChapterCount() const;
  int detailPsalmRow() const;
  int detailVideoRow() const;
  int detailCompleteRow() const;
  void toggleDetailItem(int index);
  void showResetConfirmation();
  void renderVideoQr();
  void closeCancelled();

  int listCount() const override;
  void buildScreen(UiScreen& screen) override;
  void activateIndex(int index) override;
  void onRowLongPress(int index) override;
  bool handleCustomInput() override;
  bool handleButtons() override;
  void drawChrome() override;
};
