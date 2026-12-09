#pragma once
#include <BoardConfig.h>

#include <cstdint>
#include <string>

#include "activities/UiListActivity.h"
#include "components/OptionPopup.h"

// Read-only device information: detected hardware (device profile, display
// controller and panel, touch, frontlight, RTC, IMU), firmware version, MAC address, EEGO UID, and the SD card's
// size, used and free space. Rows are informational; activating one does nothing.
// Hidden factory reset: hold Confirm (or long-press Firmware on touch).
class AboutActivity final : public UiListActivity {
 public:
  explicit AboutActivity(GfxRenderer& renderer, MappedInputManager& mappedInput);

  // The Picco adds a panel row and the EEGO A4 a UID row.
  static constexpr int ITEM_COUNT = 14 + FREEINK_DEVICE_PICCO + FREEINK_DEVICE_EEGO_A4;

  void onEnter() override;
  void render(RenderLock&& lock) override;
  bool handleHomeGesture() override;

 private:
  enum class ResetState : uint8_t { Idle, Resetting, Failed };

  int listCount() const override { return ITEM_COUNT; }
  void buildScreen(UiScreen& screen) override;
  void activateIndex(int) override {}
  void onRowLongPress(int index) override;
  bool handleCustomInput() override;
  const char* headerTitle() const override;

  void showFactoryResetPopup();
  void beginFactoryReset();

  std::string rowValues_[ITEM_COUNT];
  freeink::ui::ListItem rowItems_[ITEM_COUNT]{};
  OptionPopup resetPopup_;
  ResetState resetState_ = ResetState::Idle;
};
