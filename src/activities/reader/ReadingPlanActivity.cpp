#include "ReadingPlanActivity.h"

#include <FontCacheManager.h>
#include <GfxRenderer.h>
#include <I18n.h>
#include <ReadingPlan.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

#include "MappedInputManager.h"
#include "ReadingPlanStore.h"
#include "activities/ActivityResult.h"
#include "components/UITheme.h"
#include "fontIds.h"
#include "util/QrUtils.h"

namespace fui = freeink::ui;

ReadingPlanActivity::ReadingPlanActivity(GfxRenderer& renderer, MappedInputManager& mappedInput,
                                         const bool canJumpToPassage, const int initialDayIndex,
                                         const int initialDetailRow)
    : UiListActivity("ReadingPlan", renderer, mappedInput, /*wantsTouchLongPress=*/true),
      canJumpToPassage(canJumpToPassage),
      initialDayIndex(initialDayIndex),
      initialDetailRow(initialDetailRow) {}

void ReadingPlanActivity::onEnter() {
  UiListActivity::onEnter();

  if (auto* fcm = renderer.getFontCacheManager()) {
    fcm->clearCache();
  }

  READING_PLAN_STORE.ensureLoaded();
  selectedDayIndex = (initialDayIndex >= 0 && initialDayIndex < ReadingPlan::DAY_COUNT)
                         ? initialDayIndex
                         : READING_PLAN_STORE.firstIncompleteDay();
  stage = Stage::DayDetail;
  int focusRow = initialDetailRow;
  if (focusRow < 0 || focusRow >= listCount()) {
    const int firstUnread = READING_PLAN_STORE.firstIncompleteItem(selectedDayIndex);
    if (firstUnread >= 0) {
      focusRow = firstUnread;
    } else {
      const int videoRow = detailVideoRow();
      focusRow = (videoRow >= 0) ? videoRow : 0;
    }
  }
  nav.reset(focusRow);
}

int ReadingPlanActivity::detailChapterCount() const {
  return ReadingPlan::chapterCount(ReadingPlan::DAYS[selectedDayIndex]);
}

int ReadingPlanActivity::detailPsalmRow() const { return detailChapterCount(); }

int ReadingPlanActivity::detailVideoRow() const {
  const auto& day = ReadingPlan::DAYS[selectedDayIndex];
  return (day.videoIndex != ReadingPlan::NO_VIDEO) ? (detailPsalmRow() + 1) : -1;
}

int ReadingPlanActivity::detailCompleteRow() const {
  const int videoRow = detailVideoRow();
  return (videoRow >= 0) ? (videoRow + 1) : (detailPsalmRow() + 1);
}

int ReadingPlanActivity::listCount() const {
  switch (stage) {
    case Stage::DayList:
      return ReadingPlan::DAY_COUNT + 1;  // 358 days + Reset Reading Plan row
    case Stage::DayDetail:
      return detailCompleteRow() + 1;
    case Stage::VideoQr:
      return 0;
  }
  return 0;
}

void ReadingPlanActivity::provideRow(void* ctx, const uint16_t index, fui::ListItem& item) {
  auto* self = static_cast<ReadingPlanActivity*>(ctx);
  item.actionValue = static_cast<int16_t>(index);

  if (self->stage == Stage::DayList) {
    if (index == DAY_LIST_RESET_ROW) {
      item.label = tr(STR_READING_PLAN_RESET);
      return;
    }
    if (index >= ReadingPlan::DAY_COUNT) return;
    char passageBuf[40];
    ReadingPlan::formatPassage(ReadingPlan::DAYS[index], passageBuf, sizeof(passageBuf));
    snprintf(self->rowLabelBuf, sizeof(self->rowLabelBuf), tr(STR_READING_PLAN_DAY_ROW_FORMAT), index + 1, passageBuf);
    item.label = self->rowLabelBuf;
    GUI.setCheckboxRow(item, READING_PLAN_STORE.isDayCompleted(index));
    return;
  }

  if (self->stage == Stage::DayDetail) {
    const auto& day = ReadingPlan::DAYS[self->selectedDayIndex];
    const int chCount = self->detailChapterCount();
    if (index < chCount) {
      ReadingPlan::formatChapter(static_cast<uint16_t>(day.startChapter + index), self->rowLabelBuf,
                                 sizeof(self->rowLabelBuf));
      item.label = self->rowLabelBuf;
      GUI.setCheckboxRow(item, READING_PLAN_STORE.isItemCompleted(self->selectedDayIndex, index));
      return;
    }
    if (index == self->detailPsalmRow()) {
      ReadingPlan::formatPsalm(day, self->rowLabelBuf, sizeof(self->rowLabelBuf));
      item.label = self->rowLabelBuf;
      GUI.setCheckboxRow(item, READING_PLAN_STORE.isItemCompleted(self->selectedDayIndex, index));
      return;
    }
    if (index == self->detailVideoRow() && day.videoIndex < ReadingPlan::VIDEO_COUNT) {
      snprintf(self->rowLabelBuf, sizeof(self->rowLabelBuf), "%s: %s", tr(STR_READING_PLAN_VIDEO_SHORT),
               ReadingPlan::VIDEOS[day.videoIndex].title);
      item.label = self->rowLabelBuf;
      item.value = tr(STR_READING_PLAN_QR);
      return;
    }
    if (index == self->detailCompleteRow()) {
      item.label = tr(STR_READING_PLAN_MARK_DAY_COMPLETE);
      GUI.setCheckboxRow(item, READING_PLAN_STORE.isDayCompleted(self->selectedDayIndex));
      return;
    }
  }
}

void ReadingPlanActivity::toggleDetailItem(const int index) {
  if (stage != Stage::DayDetail) return;
  if (index >= 0 && index <= detailPsalmRow()) {
    READING_PLAN_STORE.toggleItem(selectedDayIndex, index);
    READING_PLAN_STORE.saveToFile();
    requestUpdate();
    return;
  }
  if (index == detailCompleteRow()) {
    READING_PLAN_STORE.toggleDay(selectedDayIndex);
    READING_PLAN_STORE.saveToFile();
    requestUpdate();
  }
}

void ReadingPlanActivity::showResetConfirmation() {
  const char* options[2] = {tr(STR_CANCEL), tr(STR_READING_PLAN_RESET_ACTION)};
  optionPopup.showMessage(tr(STR_READING_PLAN_RESET), tr(STR_READING_PLAN_RESET_CONFIRM), options, 2, 0,
                          [this](const int choice) {
                            if (choice != 1) return;
                            READING_PLAN_STORE.resetAll();
                            READING_PLAN_STORE.saveToFile();
                            selectedDayIndex = 0;
                            nav.reset(0);
                            requestUpdate();
                          });
  requestUpdate();
}

void ReadingPlanActivity::closeCancelled() {
  ActivityResult result;
  result.isCancelled = true;
  setResult(std::move(result));
  finish();
}

bool ReadingPlanActivity::handleHomeGesture() {
  if (optionPopup.isActive()) {
    optionPopup.dismiss();
  }
  closeCancelled();
  return true;
}

void ReadingPlanActivity::onRowLongPress(const int index) {
  if (optionPopup.isActive()) return;
  if (stage == Stage::DayDetail) {
    toggleDetailItem(index);
  }
}

void ReadingPlanActivity::activateIndex(const int index) {
  if (optionPopup.isActive()) return;
  if (index < 0 || index >= listCount()) return;
  app.clearTapFlash();
  nav.selected = index;

  if (stage == Stage::DayList) {
    if (index == DAY_LIST_RESET_ROW) {
      showResetConfirmation();
      return;
    }
    {
      RenderLock lock(*this);
      closeRouting();
      selectedDayIndex = index;
      stage = Stage::DayDetail;
      nav.reset(0);
    }
    requestUpdate();
    return;
  }

  if (stage == Stage::DayDetail) {
    const auto& day = ReadingPlan::DAYS[selectedDayIndex];
    const int chCount = detailChapterCount();
    if (index < chCount) {
      if (!canJumpToPassage) return;
      setResult(ChapterResult{static_cast<int>(day.startChapter) + index, "", selectedDayIndex, index});
      finish();
      return;
    }
    if (index == detailPsalmRow()) {
      if (!canJumpToPassage) return;
      std::string anchor;
      if (day.psalmStartVerse > 1) {
        char anchorBuf[16];
        snprintf(anchorBuf, sizeof(anchorBuf), "v%u", static_cast<unsigned>(day.psalmStartVerse));
        anchor = anchorBuf;
      }
      setResult(ChapterResult{ReadingPlan::getPsalmSpineIndex(day), std::move(anchor), selectedDayIndex, index});
      finish();
      return;
    }
    if (index == detailVideoRow()) {
      {
        RenderLock lock(*this);
        closeRouting();
        stage = Stage::VideoQr;
      }
      requestUpdate();
      return;
    }
    if (index == detailCompleteRow()) {
      READING_PLAN_STORE.toggleDay(selectedDayIndex);
      READING_PLAN_STORE.saveToFile();
      requestUpdate();
      return;
    }
  }
}

bool ReadingPlanActivity::handleCustomInput() {
  if (optionPopup.handleInput(mappedInput, [this] { requestUpdate(); })) return true;

  if (stage != Stage::VideoQr) return false;

  int x = 0;
  int y = 0;
  if (mappedInput.wasReleased(MappedInputManager::Button::Back) ||
      mappedInput.wasReleased(MappedInputManager::Button::Confirm) || mappedInput.wasScreenTapped(x, y)) {
    {
      RenderLock lock(*this);
      closeRouting();
      stage = Stage::DayDetail;
    }
    requestUpdate();
  }
  return true;
}

bool ReadingPlanActivity::handleButtons() {
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    if (stage == Stage::DayDetail) {
      {
        RenderLock lock(*this);
        closeRouting();
        stage = Stage::DayList;
        nav.reset(selectedDayIndex);
      }
      requestUpdate();
      return true;
    }
    closeCancelled();
    return true;
  }

  if (stage == Stage::DayDetail && nav.selected >= 0 && nav.selected <= detailPsalmRow() &&
      mappedInput.wasLongPressed(MappedInputManager::Button::Confirm, CHECK_HOLD_MS)) {
    toggleDetailItem(nav.selected);
    return true;
  }

  if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) {
    activateIndex(nav.selected);
    return true;
  }

  return false;
}

void ReadingPlanActivity::buildScreen(UiScreen& screen) {
  const auto& metrics = UITheme::getInstance().getMetrics();
  const Rect safe = UITheme::getInstance().getScreenSafeArea(renderer, true, false);
  screen.setContentMarginFromScreen(fui::Insets{
      static_cast<int16_t>(safe.y + metrics.topPadding + metrics.headerHeight),
      static_cast<int16_t>(renderer.getScreenWidth() - (safe.x + safe.width)),
      static_cast<int16_t>(renderer.getScreenHeight() - (safe.y + safe.height)), static_cast<int16_t>(safe.x)});

  // Progress / status sub-header band.
  char summaryBuf[64];
  if (stage == Stage::DayList) {
    const int done = READING_PLAN_STORE.completedCount();
    const int pct = (done * 100) / ReadingPlan::DAY_COUNT;
    snprintf(summaryBuf, sizeof(summaryBuf), tr(STR_READING_PLAN_PROGRESS_FORMAT), done, ReadingPlan::DAY_COUNT, pct);
  } else if (READING_PLAN_STORE.isDayCompleted(selectedDayIndex)) {
    snprintf(summaryBuf, sizeof(summaryBuf), "%s", tr(STR_READING_PLAN_STATUS_DONE));
  } else {
    const int readItems = READING_PLAN_STORE.dayCompletedItemCount(selectedDayIndex);
    const int totalItems = ReadingPlan::itemCount(ReadingPlan::DAYS[selectedDayIndex]);
    snprintf(summaryBuf, sizeof(summaryBuf), tr(STR_READING_PLAN_DAY_PROGRESS_FORMAT), readItems, totalItems);
  }
  const fui::Rect band = screen.takeTop(static_cast<int16_t>(metrics.tabBarHeight));
  const int16_t pad = screen.theme().headerSidePadding;
  screen.target().text(band.inset(fui::Insets{0, pad, 0, pad}), summaryBuf, screen.theme().smallText);
  screen.spacer(static_cast<int16_t>(metrics.verticalSpacing));

  fui::ListProps props;
  props.count = static_cast<uint16_t>(listCount());
  props.action = ACTION_ROW;
  props.inputMask = (stage == Stage::DayDetail) ? static_cast<uint8_t>(fui::InputTouch | fui::InputLongPress)
                                                : static_cast<uint8_t>(fui::InputTouch);
  props.rowProvider = &ReadingPlanActivity::provideRow;
  props.rowProviderCtx = this;
  props.valueInset = 8;
  props.labelText = screen.theme().smallText;
  props.labelText.maxLines = 2;
  syncListViewport(screen, props);
  screen.list(props);
}

void ReadingPlanActivity::drawChrome() {
  const Rect headerRect = UITheme::getInstance().getHeaderRect(renderer, true, false);
  if (stage == Stage::DayList) {
    GUI.drawHeader(renderer, headerRect, tr(STR_READING_PLAN));
    return;
  }
  char headerBuf[32];
  snprintf(headerBuf, sizeof(headerBuf), tr(STR_READING_PLAN_DAY_FORMAT), selectedDayIndex + 1);
  GUI.drawHeader(renderer, headerRect, headerBuf);
}

void ReadingPlanActivity::renderVideoQr() {
  const auto& day = ReadingPlan::DAYS[selectedDayIndex];
  const char* videoTitle = (day.videoIndex < ReadingPlan::VIDEO_COUNT) ? ReadingPlan::VIDEOS[day.videoIndex].title : "";
  char urlBuf[128];
  ReadingPlan::formatVideoUrl(day.videoIndex, urlBuf, sizeof(urlBuf));

  renderer.clearScreen();
  const auto& metrics = UITheme::getInstance().getMetrics();
  const Rect safe = UITheme::getInstance().getScreenSafeArea(renderer, true, false);
  const Rect headerRect = UITheme::getInstance().getHeaderRect(renderer, true, false);
  GUI.drawHeader(renderer, headerRect, tr(STR_READING_PLAN_VIDEO));

  const int sidePad = 16;
  const int maxTextWidth = std::max(40, safe.width - sidePad * 2);
  auto drawSafeCentered = [&](const int fontId, const int lineY, const char* text,
                              const EpdFontFamily::Style style = EpdFontFamily::REGULAR) {
    const int textW = renderer.getTextWidth(fontId, text, style);
    const int x = safe.x + std::max(0, (safe.width - textW) / 2);
    renderer.drawText(fontId, x, lineY, text, true, style);
  };

  int y = safe.y + metrics.topPadding + metrics.headerHeight + metrics.verticalSpacing;

  // Draw video title (wrap into at most 2 lines if wider than safe area).
  const int titleLineH = renderer.getLineHeight(UI_10_FONT_ID);
  if (renderer.getTextWidth(UI_10_FONT_ID, videoTitle, EpdFontFamily::BOLD) <= maxTextWidth) {
    drawSafeCentered(UI_10_FONT_ID, y, videoTitle, EpdFontFamily::BOLD);
    y += titleLineH + metrics.verticalSpacing;
  } else {
    // Split near the middle at a space boundary.
    const size_t len = std::strlen(videoTitle);
    const size_t split = len / 2;
    size_t bestSpace = 0;
    for (size_t i = 1; i < len; ++i) {
      if (videoTitle[i] == ' ') {
        if (bestSpace == 0 ||
            (i > split ? i - split : split - i) < (bestSpace > split ? bestSpace - split : split - bestSpace)) {
          bestSpace = i;
        }
      }
    }
    if (bestSpace > 0) {
      std::string line1(videoTitle, bestSpace);
      std::string line2(videoTitle + bestSpace + 1);
      auto trunc1 = renderer.truncatedText(UI_10_FONT_ID, line1.c_str(), maxTextWidth, EpdFontFamily::BOLD);
      auto trunc2 = renderer.truncatedText(UI_10_FONT_ID, line2.c_str(), maxTextWidth, EpdFontFamily::BOLD);
      drawSafeCentered(UI_10_FONT_ID, y, trunc1.c_str(), EpdFontFamily::BOLD);
      y += titleLineH + 2;
      drawSafeCentered(UI_10_FONT_ID, y, trunc2.c_str(), EpdFontFamily::BOLD);
      y += titleLineH + metrics.verticalSpacing;
    } else {
      auto trunc = renderer.truncatedText(UI_10_FONT_ID, videoTitle, maxTextWidth, EpdFontFamily::BOLD);
      drawSafeCentered(UI_10_FONT_ID, y, trunc.c_str(), EpdFontFamily::BOLD);
      y += titleLineH + metrics.verticalSpacing;
    }
  }

  // Reserve space inside the safe area for the scan hint and short URL (button hints are already outside safe).
  const int smallLineH = renderer.getLineHeight(SMALL_FONT_ID);
  const int captionReserve = smallLineH * 2 + metrics.verticalSpacing * 2 + 4;
  const int safeBottom = safe.y + safe.height;
  const int availH = std::max(0, safeBottom - y - captionReserve);
  const int availW = std::max(0, safe.width - sidePad * 2);
  const int qrSide = std::min(availW, availH);

  const Rect qrBounds(safe.x + (safe.width - qrSide) / 2, y + (availH - qrSide) / 2, qrSide, qrSide);
  if (urlBuf[0] != '\0' && qrSide > 0) {
    QrUtils::drawQrCode(renderer, qrBounds, urlBuf);
  }

  int captionY = safeBottom - captionReserve + metrics.verticalSpacing;
  drawSafeCentered(SMALL_FONT_ID, captionY, tr(STR_READING_PLAN_SCAN_VIDEO));
  captionY += smallLineH + 2;

  // Show URL without "https://" for readability.
  const char* displayUrl = (std::strncmp(urlBuf, "https://", 8) == 0) ? (urlBuf + 8) : urlBuf;
  auto truncUrl = renderer.truncatedText(SMALL_FONT_ID, displayUrl, maxTextWidth);
  drawSafeCentered(SMALL_FONT_ID, captionY, truncUrl.c_str());

  const auto labels = mappedInput.mapLabels(tr(STR_BACK), "", "", "");
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);

  renderer.displayBuffer(HalDisplay::HALF_REFRESH);
}

void ReadingPlanActivity::render(RenderLock&& lock) {
  if (optionPopup.processRender(renderer, mappedInput)) return;

  if (stage == Stage::VideoQr) {
    renderVideoQr();
    return;
  }
  UiListActivity::render(std::move(lock));
}
