#include "AboutActivity.h"

#include <BoardConfig.h>
#include <GfxRenderer.h>
#include <HalClock.h>
#include <HalFrontlight.h>
#include <HalStorage.h>
#include <HalSystem.h>
#include <HalTiltSensor.h>
#include <I18n.h>
#include <Logging.h>
#include <esp_mac.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <cstdio>
#include <cstring>

#include "MappedInputManager.h"
#include "activities/RenderLock.h"
#include "components/UITheme.h"
#include "fontIds.h"
#include "util/TaskWatchdog.h"

namespace fui = freeink::ui;

namespace {
enum MenuItem {
  ITEM_DEVICE = 0,
  ITEM_FIRMWARE,
  ITEM_CHIP,
  ITEM_FLASH,
  ITEM_SD_SIZE,
  ITEM_SD_USED,
  ITEM_SD_FREE,
  ITEM_DISPLAY,
#if FREEINK_DEVICE_PICCO
  ITEM_PANEL,
#endif
  ITEM_RESOLUTION,
  ITEM_TOUCH,
  ITEM_FRONTLIGHT,
  ITEM_RTC,
  ITEM_IMU,
  ITEM_MAC,
#if FREEINK_DEVICE_EEGO_A4
  ITEM_UID,
#endif
  ITEM_ENUM_COUNT,
};
static_assert(ITEM_ENUM_COUNT == AboutActivity::ITEM_COUNT, "About rows and ITEM_COUNT differ");

// Deliberately hardcoded English, exempt from the tr() rule: support reads
// these screenshots across every device language, so the labels must be
// identical on every unit.
const char* const menuNames[AboutActivity::ITEM_COUNT] = {
    "Device",
    "Firmware",
    "Chip",
    "Flash",
    "SD Size",
    "SD Used",
    "SD Free",
    "Display Controller",
#if FREEINK_DEVICE_PICCO
    "Display Panel",
#endif
    "Resolution",
    "Touch",
    "Frontlight",
    "RTC",
    "Tilt Sensor (IMU)",
    "MAC Address",
#if FREEINK_DEVICE_EEGO_A4
    "UID",
#endif
};

// "14.5 GB" / "35 MB": GiB with one decimal, MiB below 1 GiB.
std::string formatBytes(const uint64_t bytes) {
  char buf[24];
  constexpr uint64_t MIB = 1024ull * 1024ull;
  constexpr uint64_t GIB = 1024ull * MIB;
  if (bytes >= GIB) {
    const uint64_t tenths = (bytes * 10 + GIB / 2) / GIB;
    snprintf(buf, sizeof(buf), "%u.%u GB", static_cast<unsigned>(tenths / 10), static_cast<unsigned>(tenths % 10));
  } else {
    snprintf(buf, sizeof(buf), "%u MB", static_cast<unsigned>((bytes + MIB / 2) / MIB));
  }
  return buf;
}

// Chip part numbers, not user prose — deliberately untranslated.
const char* displayControllerName(const BoardConfig::DisplayController c) {
  switch (c) {
    case BoardConfig::DisplayController::SSD1677:
      return "SSD1677";
    case BoardConfig::DisplayController::UC8253:
      return "UC8253";
    case BoardConfig::DisplayController::ED2208:
      return "ED2208";
    case BoardConfig::DisplayController::LgfxEpd:
      return "LovyanGFX EPD";
    case BoardConfig::DisplayController::IT8951:
      return "IT8951";
    case BoardConfig::DisplayController::UC8279:
      return "UC8279";
    case BoardConfig::DisplayController::UC8179:
      return "UC8179";
    case BoardConfig::DisplayController::UC8279C:
      return "UC8279C";
  }
  return "?";
}

const char* touchControllerName(const BoardConfig::TouchController c) {
  switch (c) {
    case BoardConfig::TouchController::None:
      return nullptr;
    case BoardConfig::TouchController::Chsc6x:
      return "CHSC6X";
    case BoardConfig::TouchController::Gt911:
      return "GT911";
    case BoardConfig::TouchController::Ft5x06:
      return "FT5x06";
    case BoardConfig::TouchController::Ft6336u:
      return "FT6336U";
    case BoardConfig::TouchController::Gslx680:
      return "GSLX680";
    case BoardConfig::TouchController::Cst816s:
      return "CST816S";
    case BoardConfig::TouchController::Tma525c:
      return "TMA525C";
  }
  return "?";
}

constexpr int kMaxRemoveDepth = 8;

// Recursive directory delete that yields periodically so single-core ESP32-C3
// IDLE0 / TWDT does not starve when wiping large book caches.
bool removeDirWithYield(const char* path, const int depth = 0) {
  if (depth > kMaxRemoveDepth) {
    LOG_ERR("ABOUT", "Factory reset max directory depth exceeded at %s", path);
    return false;
  }

  auto dir = Storage.open(path);
  if (!dir) {
    return !Storage.exists(path);
  }
  if (!dir.isDirectory()) {
    dir.close();
    return Storage.remove(path);
  }

  bool allOk = true;
  int entryCount = 0;
  char name[128] = {};
  for (auto entry = dir.openNextFile(); entry; entry = dir.openNextFile()) {
    entry.getName(name, sizeof(name));
    const bool isDir = entry.isDirectory();
    entry.close();

    if (name[0] == '\0' || strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
      continue;
    }

    std::string childPath(path);
    childPath += '/';
    childPath += name;

    if (isDir) {
      if (!removeDirWithYield(childPath.c_str(), depth + 1)) {
        allOk = false;
      }
      resetTaskWatchdogIfSubscribed();
      vTaskDelay(1);
    } else {
      if (!Storage.remove(childPath.c_str())) {
        LOG_ERR("ABOUT", "Factory reset failed to remove: %s", childPath.c_str());
        allOk = false;
      }
      if (++entryCount % 8 == 0) {
        resetTaskWatchdogIfSubscribed();
        vTaskDelay(1);
      }
    }
  }
  dir.close();

  resetTaskWatchdogIfSubscribed();
  vTaskDelay(1);

  if (!Storage.rmdir(path)) {
    LOG_ERR("ABOUT", "Factory reset failed to rmdir: %s", path);
    allOk = false;
  }
  return allOk;
}
}  // namespace

AboutActivity::AboutActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
    : UiListActivity("About", renderer, mappedInput, /*wantsTouchLongPress=*/true) {}

const char* AboutActivity::headerTitle() const { return "About"; }

bool AboutActivity::handleHomeGesture() {
  if (resetState_ == ResetState::Resetting) return true;
  if (resetPopup_.isActive()) resetPopup_.dismiss();
  return false;
}

void AboutActivity::onRowLongPress(const int index) {
  app.clearTapFlash();
  if (resetState_ != ResetState::Idle || resetPopup_.isActive()) return;
  if (index == ITEM_FIRMWARE) {
    showFactoryResetPopup();
  }
}

bool AboutActivity::handleCustomInput() {
  if (resetState_ == ResetState::Resetting) return true;

  if (resetState_ == ResetState::Failed) {
    int x = 0;
    int y = 0;
    if (mappedInput.wasReleased(MappedInputManager::Button::Back) || mappedInput.wasScreenTapped(x, y)) {
      {
        RenderLock lock(*this);
        resetState_ = ResetState::Idle;
      }
      requestUpdate();
    }
    return true;
  }

  if (resetPopup_.handleInput(mappedInput, [this] { requestUpdate(); })) return true;

  constexpr unsigned long kResetHoldMs = 1000;
  if (mappedInput.wasLongPressed(MappedInputManager::Button::Confirm, kResetHoldMs)) {
    showFactoryResetPopup();
    return true;
  }

  return false;
}

void AboutActivity::showFactoryResetPopup() {
  const char* options[] = {tr(STR_CANCEL), tr(STR_FACTORY_RESET_ACTION)};
  resetPopup_.showMessage(tr(STR_FACTORY_RESET), tr(STR_FACTORY_RESET_CONFIRM), options, 2, 0, [this](const int idx) {
    if (idx == 1) {
      beginFactoryReset();
    }
  });
  requestUpdate();
}

void AboutActivity::beginFactoryReset() {
  LOG_INF("ABOUT", "Factory reset confirmed, removing /.crosspoint");
  {
    RenderLock lock(*this);
    resetState_ = ResetState::Resetting;
  }
  requestUpdateAndWait();

  const bool removed = !Storage.exists("/.crosspoint") || removeDirWithYield("/.crosspoint");
  if (removed) {
    LOG_INF("ABOUT", "Factory reset complete, restarting");
    ESP.restart();
    return;
  }

  LOG_ERR("ABOUT", "Factory reset failed: could not remove /.crosspoint");
  {
    RenderLock lock(*this);
    resetState_ = ResetState::Failed;
  }
  requestUpdate();
}

void AboutActivity::render(RenderLock&& lock) {
  if (resetState_ == ResetState::Resetting || resetState_ == ResetState::Failed) {
    const int pageHeight = renderer.getScreenHeight();

    renderer.clearScreen();
    drawChrome();
    if (resetState_ == ResetState::Resetting) {
      renderer.drawCenteredText(UI_10_FONT_ID, pageHeight / 2, tr(STR_FACTORY_RESETTING));
    } else {
      renderer.drawCenteredText(UI_10_FONT_ID, pageHeight / 2 - 20, tr(STR_FACTORY_RESET_FAILED), true,
                                EpdFontFamily::BOLD);
      renderer.drawCenteredText(UI_10_FONT_ID, pageHeight / 2 + 10, tr(STR_CHECK_SERIAL_OUTPUT));
      const auto labels = mappedInput.mapLabels(tr(STR_BACK), "", "", "");
      GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
    }
    renderer.displayBuffer();
    return;
  }

  if (resetPopup_.processRender(renderer, mappedInput)) return;

  UiListActivity::render(std::move(lock));
}

void AboutActivity::onEnter() {
  UiListActivity::onEnter();
  for (int i = 0; i < ITEM_COUNT; i++) {
    rowItems_[i].label = menuNames[i];
    rowItems_[i].actionValue = static_cast<int16_t>(i);
  }

  char buf[32];
  // Hardware and firmware information is fixed after boot; fill it once here.
  // BoardConfig::ACTIVE reflects RUNTIME detection: selectDevice() picked the
  // profile and applyXteinkDisplayController() may have promoted the display
  // controller to the panel actually found on the bus.
  rowValues_[ITEM_DEVICE] = BoardConfig::ACTIVE.name;
#if FREEINK_DEVICE_EEGO_A4
  uint32_t uid = 0;
  if (HalSystem::getEegoUid(uid)) {
    snprintf(buf, sizeof(buf), "%lu", static_cast<unsigned long>(uid));
    rowValues_[ITEM_UID] = buf;
  } else {
    rowValues_[ITEM_UID] = "Error.";
  }
#endif
  rowValues_[ITEM_FIRMWARE] = CROSSPOINT_VERSION;
  snprintf(buf, sizeof(buf), "%s rev %u", ESP.getChipModel(), static_cast<unsigned>(ESP.getChipRevision()));
  rowValues_[ITEM_CHIP] = buf;
  snprintf(buf, sizeof(buf), "%u MB", static_cast<unsigned>(ESP.getFlashChipSize() / (1024u * 1024u)));
  rowValues_[ITEM_FLASH] = buf;
  // The profile names a boot default; boards that probe their panel (Picco,
  // Sticky) can run another driver, and the driver knows which.
  const char* liveController = display.controllerName();
  rowValues_[ITEM_DISPLAY] =
      liveController ? liveController : displayControllerName(BoardConfig::ACTIVE.displayController);
#if FREEINK_DEVICE_PICCO
  const char* panel = display.panelName();
  rowValues_[ITEM_PANEL] = panel ? panel : "Unknown";
#endif
  snprintf(buf, sizeof(buf), "%ux%u", static_cast<unsigned>(BoardConfig::ACTIVE.displayWidth),
           static_cast<unsigned>(BoardConfig::ACTIVE.displayHeight));
  rowValues_[ITEM_RESOLUTION] = buf;
  const char* touch = touchControllerName(BoardConfig::ACTIVE.touch.controller);
  rowValues_[ITEM_TOUCH] = touch ? touch : "No";
  rowValues_[ITEM_FRONTLIGHT] = Frontlight.present() ? "Yes" : "No";
  rowValues_[ITEM_RTC] = halClock.isAvailable() ? "Yes" : "No";
  rowValues_[ITEM_IMU] = halTiltSensor.isAvailable() ? "Yes" : "No";
  uint8_t mac[6] = {0};
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  snprintf(buf, sizeof(buf), "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  rowValues_[ITEM_MAC] = buf;

  // The used-space scan walks the whole FAT (seconds on a large card): answer the press with "Loading" first.
  // onEnter runs without the render lock; take it for the popup.
  {
    RenderLock lock;
    GUI.drawPopup(renderer, tr(STR_LOADING_POPUP));
  }
  // The firmware does not boot without a card, so About always has one.
  const uint64_t sdTotal = Storage.sdTotalBytes();
  rowValues_[ITEM_SD_SIZE] = formatBytes(sdTotal);
  uint64_t sdUsed = 0;
  if (Storage.sdUsedBytes(sdUsed)) {
    rowValues_[ITEM_SD_USED] = formatBytes(sdUsed);
    rowValues_[ITEM_SD_FREE] = formatBytes(sdUsed <= sdTotal ? sdTotal - sdUsed : 0);
  } else {
    rowValues_[ITEM_SD_USED] = rowValues_[ITEM_SD_FREE] = "Error.";
  }
}

void AboutActivity::buildScreen(UiScreen& screen) {
  const auto& metrics = UITheme::getInstance().getMetrics();
  screen.setContentMarginFromScreen(fui::Insets{static_cast<int16_t>(metrics.topPadding + metrics.headerHeight), 0,
                                                static_cast<int16_t>(metrics.buttonHintsHeight), 0});
  screen.spacer(static_cast<int16_t>(metrics.verticalSpacing));

  for (int i = 0; i < ITEM_COUNT; i++) {
    rowItems_[i].value = rowValues_[i].c_str();
  }

  fui::ListProps props;
  props.items = rowItems_;
  props.count = ITEM_COUNT;
  props.action = ACTION_ROW;
  props.inputMask = fui::InputTouch | fui::InputLongPress;  // physical buttons stay in loop()
  props.valueInset = 8;
  props.labelText = screen.theme().smallText;
  props.labelText.maxLines = 1;
  syncListViewport(screen, props);
  screen.list(props);
}
