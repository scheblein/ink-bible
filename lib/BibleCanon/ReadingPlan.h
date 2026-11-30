#pragma once

#include <cstddef>
#include <cstdint>

namespace ReadingPlan {

inline constexpr int DAY_COUNT = 358;
inline constexpr int VIDEO_COUNT = 228;
inline constexpr uint8_t NO_VIDEO = 0xFF;
inline constexpr char VIDEO_URL_PREFIX[] = "https://bibleproject.com/videos/";

struct Day {
  uint16_t startChapter;    // 0..1188 canonical chapter offset (inclusive)
  uint16_t endChapter;      // 0..1188 canonical chapter offset (inclusive)
  uint8_t psalmChapter;     // 1..150
  uint8_t psalmStartVerse;  // 0 = full psalm; >0 = starting verse (Psalm 119 splits)
  uint8_t psalmEndVerse;    // 0 = full psalm; >0 = ending verse
  uint8_t videoIndex;       // 0..VIDEO_COUNT-1, or NO_VIDEO
};

struct Video {
  const char* title;
  const char* slug;
};

extern const Day DAYS[DAY_COUNT];
extern const Video VIDEOS[VIDEO_COUNT];

// Returns the number of main-passage chapters on this day (1..9).
int chapterCount(const Day& day);

// Returns the number of checkable reading items on this day (chapters + 1 Psalm, 2..10).
int itemCount(const Day& day);

// Formats a single canonical chapter offset 0..1188 (e.g. "Genesis 1").
void formatChapter(uint16_t chapterOffset, char* buf, size_t bufSize);

// Formats the day's main passage (e.g. "Genesis 1-3" or "2 & 3 John").
void formatPassage(const Day& day, char* buf, size_t bufSize);

// Formats the day's psalm reading (e.g. "Psalm 1" or "Psalm 119:1-32").
void formatPsalm(const Day& day, char* buf, size_t bufSize);

// Formats the full BibleProject video URL for videoIndex, or writes "" if invalid/NO_VIDEO.
void formatVideoUrl(uint8_t videoIndex, char* buf, size_t bufSize);

// Returns the 0..1188 canonical spine index for the day's Psalm.
int getPsalmSpineIndex(const Day& day);

}  // namespace ReadingPlan
