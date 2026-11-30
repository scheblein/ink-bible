#include <BibleCanon.h>
#include <ReadingPlan.h>
#include <gtest/gtest.h>

#include <array>
#include <cstring>
#include <string>

TEST(ReadingPlanTest, CoversAllCanonicalChaptersAndValidIndices) {
  std::array<bool, BibleCanon::TOTAL_CHAPTER_COUNT> covered{};

  for (int i = 0; i < ReadingPlan::DAY_COUNT; ++i) {
    const auto& day = ReadingPlan::DAYS[i];
    EXPECT_LT(day.startChapter, BibleCanon::TOTAL_CHAPTER_COUNT) << "Day " << (i + 1);
    EXPECT_LT(day.endChapter, BibleCanon::TOTAL_CHAPTER_COUNT) << "Day " << (i + 1);
    EXPECT_LE(day.startChapter, day.endChapter) << "Day " << (i + 1);
    EXPECT_GE(ReadingPlan::chapterCount(day), 1) << "Day " << (i + 1);
    EXPECT_LE(ReadingPlan::itemCount(day), 16) << "Day " << (i + 1) << " exceeds uint16_t mask";
    EXPECT_GE(day.psalmChapter, 1) << "Day " << (i + 1);
    EXPECT_LE(day.psalmChapter, 150) << "Day " << (i + 1);
    EXPECT_TRUE(day.videoIndex == ReadingPlan::NO_VIDEO || day.videoIndex < ReadingPlan::VIDEO_COUNT)
        << "Day " << (i + 1);

    for (int ch = day.startChapter; ch <= day.endChapter; ++ch) {
      covered[ch] = true;
    }
    const int psalmSpine = ReadingPlan::getPsalmSpineIndex(day);
    ASSERT_GE(psalmSpine, 0);
    ASSERT_LT(psalmSpine, BibleCanon::TOTAL_CHAPTER_COUNT);
    covered[psalmSpine] = true;
  }

  for (int ch = 0; ch < BibleCanon::TOTAL_CHAPTER_COUNT; ++ch) {
    EXPECT_TRUE(covered[ch]) << "Missing canonical chapter offset " << ch;
  }
}

TEST(ReadingPlanTest, FormatsPassagesPsalmsAndVideoUrls) {
  char buf[128];

  // Day 1: Genesis 1-3, Psalm 1, video "Genesis 1"
  ReadingPlan::formatPassage(ReadingPlan::DAYS[0], buf, sizeof(buf));
  EXPECT_STREQ(buf, "Genesis 1-3");
  ReadingPlan::formatChapter(ReadingPlan::DAYS[0].startChapter, buf, sizeof(buf));
  EXPECT_STREQ(buf, "Genesis 1");
  ReadingPlan::formatChapter(ReadingPlan::DAYS[0].endChapter, buf, sizeof(buf));
  EXPECT_STREQ(buf, "Genesis 3");
  ReadingPlan::formatPsalm(ReadingPlan::DAYS[0], buf, sizeof(buf));
  EXPECT_STREQ(buf, "Psalm 1");
  ASSERT_NE(ReadingPlan::DAYS[0].videoIndex, ReadingPlan::NO_VIDEO);
  ReadingPlan::formatVideoUrl(ReadingPlan::DAYS[0].videoIndex, buf, sizeof(buf));
  EXPECT_STREQ(buf, "https://bibleproject.com/videos/genesis-1/");

  // Day 119: Psalm 119:1-32 split
  ReadingPlan::formatPsalm(ReadingPlan::DAYS[118], buf, sizeof(buf));
  EXPECT_STREQ(buf, "Psalm 119:1-32");

  // Day 348: 2 & 3 John (multi-book day)
  ReadingPlan::formatPassage(ReadingPlan::DAYS[347], buf, sizeof(buf));
  EXPECT_STREQ(buf, "2 & 3 John");

  // Day 358: Revelation 21-22
  ReadingPlan::formatPassage(ReadingPlan::DAYS[357], buf, sizeof(buf));
  EXPECT_STREQ(buf, "Revelation 21-22");

  // Invalid / NO_VIDEO URL formatting yields empty string.
  ReadingPlan::formatVideoUrl(ReadingPlan::NO_VIDEO, buf, sizeof(buf));
  EXPECT_STREQ(buf, "");
}

TEST(ReadingPlanTest, AllVideoMetadataIsAsciiAndNonEmpty) {
  for (int i = 0; i < ReadingPlan::VIDEO_COUNT; ++i) {
    const auto& v = ReadingPlan::VIDEOS[i];
    ASSERT_NE(v.title, nullptr);
    ASSERT_NE(v.slug, nullptr);
    EXPECT_GT(std::strlen(v.title), 0u) << "Video " << i;
    EXPECT_GT(std::strlen(v.slug), 0u) << "Video " << i;
    for (const char* p = v.title; *p; ++p) {
      EXPECT_GE(static_cast<unsigned char>(*p), 32u);
      EXPECT_LE(static_cast<unsigned char>(*p), 126u);
    }
    for (const char* p = v.slug; *p; ++p) {
      EXPECT_GE(static_cast<unsigned char>(*p), 33u);
      EXPECT_LE(static_cast<unsigned char>(*p), 126u);
    }
    char urlBuf[128];
    ReadingPlan::formatVideoUrl(static_cast<uint8_t>(i), urlBuf, sizeof(urlBuf));
    EXPECT_LE(std::strlen(urlBuf), 134u) << "Video " << i << " exceeds QR v6-L byte capacity";
  }
}
