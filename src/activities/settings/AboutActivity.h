#pragma once
#include <cstdint>
#include <string>

#include "activities/UiListActivity.h"
#include "components/OptionPopup.h"

// Read-only device information: detected hardware (device profile, display
// controller, touch, frontlight, RTC, IMU), firmware version, and MAC address.
// Rows are informational; activating one does nothing.
// Hidden factory reset: hold Confirm (or long-press Firmware on touch).
class AboutActivity final : public UiListActivity {
 public:
  explicit AboutActivity(GfxRenderer& renderer, MappedInputManager& mappedInput);

  static constexpr int ITEM_COUNT = 11;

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
