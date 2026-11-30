#include "ReadingPlan.h"

#include <cstdio>

#include "BibleCanon.h"

namespace ReadingPlan {

namespace {
constexpr int PSALMS_BOOK_INDEX = 18;  // BibleCanon::BOOKS[18] == Psalms
}  // namespace

// BibleProject "One Story That Leads to Jesus" 1-Year Reading Plan (358 days).
const Video VIDEOS[VIDEO_COUNT] = {
    {"Genesis 1", "genesis-1"},
    {"Genesis 1-11", "genesis-1-11"},
    {"Torah: Genesis 1-11", "torah-genesis-1"},
    {"Abraham and Melchizedek", "abraham-and-melchizedek"},
    {"Genesis 12-50", "genesis-12-50"},
    {"The Test", "the-test"},
    {"The Last Will Be First", "last-will-be-first"},
    {"What Is the Bible?", "what-is-bible"},
    {"The Story of the Bible", "the-story-of-the-bible"},
    {"Literary Styles", "literary-styles-bible"},
    {"Ancient Jewish Meditation Literature", "bible-jewish-meditation-literature-h2r"},
    {"Torah: Genesis 12-50", "torah-genesis-2"},
    {"Exodus 1-18", "exodus-1-18"},
    {"Vocab Insight: 'Avad / Serve, Work", "vocab-insight-avad-serve-work"},
    {"Vocab Insight: 'Ot / Sign", "vocab-insight-ot-sign"},
    {"What is Passover?", "what-is-passover"},
    {"Torah: Exodus 1-18", "torah-exodus-1"},
    {"Exodus 19-40", "exodus-19-40"},
    {"The Covenants", "covenants"},
    {"Royal Priests of Eden", "priests-of-eden"},
    {"Moses and Aaron", "moses-and-aaron"},
    {"Anointing", "anointing"},
    {"Visual Commentary: Exodus 34:6-7", "character-of-god-exodus"},
    {"Torah: Exodus 19-40", "torah-exodus-2"},
    {"Leviticus", "leviticus"},
    {"Biblical Law", "reading-biblical-law"},
    {"Sacrifice and Atonement", "sacrifice-and-atonement"},
    {"Wisdom Within Laws About Oaths, Retaliation, and Enemy Love",
     "wisdom-within-laws-about-oaths-retaliation-and-enemy-love"},
    {"The Law", "law"},
    {"Sabbath", "sabbath-video"},
    {"Torah: Leviticus", "torah-leviticus"},
    {"Numbers", "numbers"},
    {"The Wilderness", "the-wilderness"},
    {"Nephesh / Soul", "nephesh-soul"},
    {"Slow to Anger", "slow-to-anger"},
    {"Loyal Love", "loyal-love"},
    {"YHWH / LORD", "yhwh-lord"},
    {"Torah: Numbers", "torah-numbers"},
    {"Deuteronomy", "deuteronomy"},
    {"Shema / Listen", "shema-listen"},
    {"Vocab Insight: Dam / Blood", "vocab-insight-dam-blood"},
    {"Vocab Insight: Zakar / Remember", "vocab-insight-zakar-remember"},
    {"Design Patterns", "design-patterns-biblical-narrative"},
    {"Wisdom Within Laws About Murder, Adultery, and Divorce", "wisdom-underneath-laws"},
    {"Blessing and Curse", "blessing-and-curse"},
    {"Torah: Deuteronomy", "torah-deuteronomy"},
    {"Joshua", "joshua"},
    {"Angel of the Lord", "angel-lord"},
    {"Judges", "judges"},
    {"Plot", "plot-biblical-narrative"},
    {"Lev / Heart", "lev-heart"},
    {"Ruth", "ruth"},
    {"1 Samuel", "1-samuel"},
    {"Passage Insight: Purpose of Fasting", "passage-insight-purpose-fasting"},
    {"Character", "character-biblical-narrative"},
    {"Ahavah / Love", "ahavah-love"},
    {"Khata / Sin", "khata-sin"},
    {"2 Samuel", "2-samuel"},
    {"Meod / Strength", "meod-strength"},
    {"1-2 Kings", "kings"},
    {"Holiness", "holiness"},
    {"Character Insight: Elijah", "character-insight-elijah"},
    {"Divine Council", "divine-council"},
    {"Compassion", "character-of-god-compassion"},
    {"Intro to Spiritual Beings", "intro-spiritual-beings"},
    {"Vocab Insight: Tov / Good", "vocab-insight-tov-good"},
    {"TaNaK / Old Testament", "old-testament-tanak"},
    {"Isaiah 1-39", "isaiah-1-39"},
    {"The Prophets", "the-prophets"},
    {"Vocab Insight: Tannin / Dragon", "vocab-insight-tannin-dragon"},
    {"The Choice", "the-choice"},
    {"The Exodus Way", "the-exodus-way"},
    {"Isaiah 40-66", "isaiah-40-66"},
    {"Redemption", "redemption"},
    {"Jesus Fulfills the Law", "jesus-fulfills-the-law"},
    {"Gospel of the Kingdom", "gospel-kingdom"},
    {"Isaiah 61", "isaiah-61"},
    {"Jeremiah", "jeremiah"},
    {"Matthew 5:33-37: Oaths and Truth-Telling", "matthew-5-33-37-oaths"},
    {"Vocab Insight: Ets / Tree", "vocab-insight-ets-tree"},
    {"Justice", "justice"},
    {"Vocab Insight: Torah / Instruction", "vocab-insight-torah"},
    {"Vocab Insight: Erets / Land", "vocab-insight-erets-land"},
    {"Vocab Insight: Ga'al / Redeem", "gaal-redeem"},
    {"Vocab Insight: Shamayim / Skies", "vocab-insight-shamayim-sky"},
    {"Ezekiel 1-33", "ezekiel-1-33"},
    {"Avon / Iniquity", "avon-iniquity"},
    {"Pesha / Transgression", "pesha-transgression"},
    {"Elohim", "elohim"},
    {"Chaos Dragon", "chaos-dragon"},
    {"Ezekiel 34-48", "ezekiel-34-48"},
    {"Temple", "temple"},
    {"Tree of Life", "tree-of-life"},
    {"Hosea", "hosea"},
    {"Joel", "joel"},
    {"Amos", "amos"},
    {"Matthew 5:3-16: Beatitudes", "matthew-5-3-16-beatitudes"},
    {"Obadiah", "obadiah"},
    {"Jonah", "jonah"},
    {"Micah", "micah"},
    {"Nahum", "nahum"},
    {"Habakkuk", "habakkuk"},
    {"Zephaniah", "zephaniah"},
    {"Haggai", "haggai"},
    {"Zechariah", "zechariah"},
    {"Day of the Lord", "day-of-the-lord"},
    {"Malachi", "malachi"},
    {"Psalms", "psalms"},
    {"Proverbs", "proverbs"},
    {"Vocab Insight: Kopher / Ransom", "kopher-ransom"},
    {"Proverbs 8", "proverbs-8"},
    {"Poetic Metaphor", "metaphor-biblical-poetry"},
    {"Passage Insight: Creative Nonviolence", "passage-insight-creative-non-violence"},
    {"Wisdom in Relationships", "wisdom-in-relationships"},
    {"Wisdom: Proverbs", "wisdom-proverbs"},
    {"Job", "job"},
    {"Shalom / Peace", "shalom-peace"},
    {"Matthew 7:1-2: Don't Judge", "matthew-7-1-2-dont-judge"},
    {"Matthew 7:6: Pearls Before Pigs", "matthew-7-6-pearls-pigs"},
    {"Poetry", "art-biblical-poetry"},
    {"Vocab Insight: Tse'aqah / Outcry", "vocab-insight-tseaqah-outcry"},
    {"Wisdom: Job", "wisdom-job"},
    {"Ecclesiastes", "ecclesiastes"},
    {"Wisdom: Ecclesiastes", "wisdom-ecclesiastes"},
    {"Song of Songs", "song-songs"},
    {"The Books of Solomon", "books-solomon"},
    {"Lamentations", "lamentations"},
    {"Esther", "esther"},
    {"Daniel", "daniel"},
    {"The Way of the Exile", "the-way-of-the-exile"},
    {"Son of Man", "son-of-man"},
    {"Ezra-Nehemiah", "ezra-nehemiah"},
    {"Exile", "exile"},
    {"Public Reading of Scripture", "public-reading-scripture"},
    {"1-2 Chronicles", "chronicles"},
    {"David the Priestly King", "david-priestly-king"},
    {"Angels and Cherubim", "angels-cherubim"},
    {"The Book of Psalms", "book-of-psalms"},
    {"How to Read Biblical Narrative", "setting-biblical-narrative"},
    {"The City", "the-city"},
    {"Vocab Insight: Gehenna / Valley of Wailing", "vocab-insight-gehenna-valley-wailing"},
    {"The Messiah", "messiah"},
    {"New Testament Overview", "new-testament-overview"},
    {"Intro to the Sermon on the Mount", "intro-to-sermon-on-the-mount"},
    {"Matthew 5-7: Sermon Overview", "matthew-5-7-sermon-overview"},
    {"Matthew 7:12: The Golden Rule", "matthew-7-12-golden-rule"},
    {"Matthew 1-13", "matthew-1-13"},
    {"Matthew 14-28", "matthew-14-28"},
    {"The Mountain", "the-mountain"},
    {"Passage Insight: Jesus in the Divorce Debate", "passage-insight-divorce"},
    {"Warnings About Religious Practices", "warnings-about-religious-practices"},
    {"The Lord's Prayer", "lords-prayer"},
    {"Martus / Witness", "martus-witness"},
    {"Mark", "mark"},
    {"The Parables of Jesus", "how-to-read-the-bible-the-parables-of-jesus"},
    {"Character Insight: John the Baptizer", "character-insight-john-baptizer"},
    {"The Gospel", "how-to-read-gospel"},
    {"Wealth and Worry", "wealth-and-worry"},
    {"Vocab Insight: Basileia / Kingdom", "vocab-insight-basileia-kingdom"},
    {"The Gospel of Mark", "gospel-mark"},
    {"John 1", "john-1"},
    {"Eternal Life", "eternal-life"},
    {"Water of Life", "water-of-life"},
    {"John 1-12", "john-1-12"},
    {"John 13-21", "john-13-21"},
    {"God", "god-video"},
    {"Matthew 6:9-13: The Prayer of Jesus", "matthew-6-9-13-prayer-jesus"},
    {"Luke 1-9", "luke-1-9"},
    {"The Birth of Jesus: Luke 1-2", "gospel-luke-1"},
    {"The Baptism of Jesus: Luke 3-9", "gospel-luke-2"},
    {"Passage Insight: Speck in the Eye", "passage-insight-speck-eye"},
    {"The Prodigal Son: Luke 9-19", "gospel-luke-3"},
    {"Luke 10-24", "luke-10-24"},
    {"Passage Insight: Do Not Worry", "passage-insight-do-not-worry"},
    {"Vocab Insight: Mammon / Wealth", "vocab-insight-mammon-wealth"},
    {"The Crucifixion of Jesus: Luke 19-23", "gospel-luke-4"},
    {"The Resurrection of Jesus: Luke 24", "gospel-luke-5"},
    {"Acts 1-12", "acts-1-12"},
    {"Holy Spirit", "holy-spirit"},
    {"Pentecost: Acts 1-7", "gospel-acts-1"},
    {"The Apostle Paul: Acts 8-12", "gospel-acts-2"},
    {"Acts 13-28", "acts-13-28"},
    {"Passage Insight: Jesus and Short Prayers", "passage-insight-jesus-and-short-prayers"},
    {"Paul's Missionary Journeys: Acts 13-20", "gospel-acts-3"},
    {"Bound for Rome: Acts 21-28", "gospel-acts-4"},
    {"Yakhal / Hope", "yakhal-hope"},
    {"Euangelion / Gospel", "euangelion-gospel"},
    {"Romans 1-4", "romans-1-4"},
    {"Romans 5-16", "romans-5-16"},
    {"Vocab Insight: Dikaiosune / Righteousness", "vocab-insight-dikaiosune-righteousness"},
    {"New Testament Letters: Historical Context", "new-testament-letters-epistles-historical-context"},
    {"1 Corinthians", "1-corinthians"},
    {"New Testament Letters: Literary Context", "new-testament-letters-literary-context"},
    {"Vocab Insight: Teleios / Whole", "vocab-insight-teleios-whole"},
    {"Psalm 148", "psalm-148"},
    {"2 Corinthians", "2-corinthians"},
    {"Image of God", "image-of-god"},
    {"Psalm 1", "psalm-1"},
    {"Generosity", "generosity"},
    {"Galatians", "galatians"},
    {"Psalm 8", "psalm-8"},
    {"Ephesians", "ephesians"},
    {"The Satan and Demons", "satan-demons"},
    {"Philippians", "philippians"},
    {"Chara / Joy", "chara-joy"},
    {"Colossians", "colossians"},
    {"The New Humanity", "new-humanity"},
    {"1 Thessalonians", "1-thessalonians"},
    {"2 Thessalonians", "2-thessalonians"},
    {"1 Timothy", "1-timothy"},
    {"Matthew 5:17-20: Righteousness and Jesus' Bible", "matthew-5-17-20-righteousness-and-jesus-bible"},
    {"2 Timothy", "2-timothy"},
    {"Titus", "titus"},
    {"Philemon", "philemon"},
    {"Hebrews", "hebrews"},
    {"Jesus the Royal Priest", "jesus-the-royal-priest"},
    {"The Beatitudes", "the-beatitudes"},
    {"James", "james"},
    {"1 Peter", "1-peter"},
    {"The Royal Priesthood", "royal-priesthood"},
    {"2 Peter", "2-peter"},
    {"1-3 John", "1-3-john"},
    {"Agape / Love", "agape-love"},
    {"Jude", "jude"},
    {"Revelation 1-11", "revelation-1-11"},
    {"Apocalyptic Literature", "apocalyptic-literature"},
    {"Revelation 12-22", "revelation-12-22"},
    {"Heaven & Earth", "heaven-and-earth"},
};

const Day DAYS[DAY_COUNT] = {
    {0, 2, 1, 0, 0, 0},                   // Day 1
    {3, 6, 2, 0, 0, 1},                   // Day 2
    {7, 10, 3, 0, 0, 2},                  // Day 3
    {11, 14, 4, 0, 0, 3},                 // Day 4
    {15, 17, 5, 0, 0, 4},                 // Day 5
    {18, 20, 6, 0, 0, NO_VIDEO},          // Day 6
    {21, 23, 7, 0, 0, 5},                 // Day 7
    {24, 27, 8, 0, 0, 6},                 // Day 8
    {28, 30, 9, 0, 0, NO_VIDEO},          // Day 9
    {31, 33, 10, 0, 0, NO_VIDEO},         // Day 10
    {34, 36, 11, 0, 0, 7},                // Day 11
    {37, 39, 12, 0, 0, 8},                // Day 12
    {40, 41, 13, 0, 0, 9},                // Day 13
    {42, 44, 14, 0, 0, 10},               // Day 14
    {45, 46, 15, 0, 0, NO_VIDEO},         // Day 15
    {47, 49, 16, 0, 0, 11},               // Day 16
    {50, 52, 17, 0, 0, 12},               // Day 17
    {53, 55, 18, 0, 0, 13},               // Day 18
    {56, 58, 19, 0, 0, 14},               // Day 19
    {59, 61, 20, 0, 0, 15},               // Day 20
    {62, 64, 21, 0, 0, NO_VIDEO},         // Day 21
    {65, 67, 22, 0, 0, 16},               // Day 22
    {68, 70, 23, 0, 0, 17},               // Day 23
    {71, 73, 24, 0, 0, 18},               // Day 24
    {74, 76, 25, 0, 0, 19},               // Day 25
    {77, 78, 26, 0, 0, 20},               // Day 26
    {79, 80, 27, 0, 0, 21},               // Day 27
    {81, 83, 28, 0, 0, 22},               // Day 28
    {84, 89, 29, 0, 0, 23},               // Day 29
    {90, 93, 30, 0, 0, 24},               // Day 30
    {94, 96, 31, 0, 0, NO_VIDEO},         // Day 31
    {97, 99, 32, 0, 0, NO_VIDEO},         // Day 32
    {100, 102, 33, 0, 0, 25},             // Day 33
    {103, 104, 34, 0, 0, NO_VIDEO},       // Day 34
    {105, 107, 35, 0, 0, 26},             // Day 35
    {108, 109, 36, 0, 0, 27},             // Day 36
    {110, 112, 37, 0, 0, 28},             // Day 37
    {113, 114, 38, 0, 0, 29},             // Day 38
    {115, 116, 39, 0, 0, 30},             // Day 39
    {117, 120, 40, 0, 0, 31},             // Day 40
    {121, 123, 41, 0, 0, 32},             // Day 41
    {124, 126, 42, 0, 0, NO_VIDEO},       // Day 42
    {127, 129, 43, 0, 0, 33},             // Day 43
    {130, 132, 44, 0, 0, 34},             // Day 44
    {133, 134, 45, 0, 0, NO_VIDEO},       // Day 45
    {135, 137, 46, 0, 0, NO_VIDEO},       // Day 46
    {138, 140, 47, 0, 0, 35},             // Day 47
    {141, 143, 48, 0, 0, NO_VIDEO},       // Day 48
    {144, 146, 49, 0, 0, 36},             // Day 49
    {147, 148, 50, 0, 0, NO_VIDEO},       // Day 50
    {149, 150, 51, 0, 0, NO_VIDEO},       // Day 51
    {151, 152, 52, 0, 0, 37},             // Day 52
    {153, 155, 53, 0, 0, 38},             // Day 53
    {156, 158, 54, 0, 0, 39},             // Day 54
    {159, 161, 55, 0, 0, NO_VIDEO},       // Day 55
    {162, 164, 56, 0, 0, 40},             // Day 56
    {165, 166, 57, 0, 0, NO_VIDEO},       // Day 57
    {167, 168, 58, 0, 0, 41},             // Day 58
    {169, 172, 59, 0, 0, 42},             // Day 59
    {173, 175, 60, 0, 0, NO_VIDEO},       // Day 60
    {176, 179, 61, 0, 0, 43},             // Day 61
    {180, 181, 62, 0, 0, 44},             // Day 62
    {182, 183, 63, 0, 0, NO_VIDEO},       // Day 63
    {184, 186, 64, 0, 0, 45},             // Day 64
    {187, 190, 65, 0, 0, 46},             // Day 65
    {191, 194, 66, 0, 0, 47},             // Day 66
    {195, 198, 67, 0, 0, NO_VIDEO},       // Day 67
    {199, 207, 68, 0, 0, NO_VIDEO},       // Day 68
    {208, 210, 69, 0, 0, NO_VIDEO},       // Day 69
    {211, 213, 70, 0, 0, 48},             // Day 70
    {214, 215, 71, 0, 0, NO_VIDEO},       // Day 71
    {216, 218, 72, 0, 0, 49},             // Day 72
    {219, 222, 73, 0, 0, NO_VIDEO},       // Day 73
    {223, 225, 74, 0, 0, NO_VIDEO},       // Day 74
    {226, 228, 75, 0, 0, 50},             // Day 75
    {229, 231, 76, 0, 0, NO_VIDEO},       // Day 76
    {232, 235, 77, 0, 0, 51},             // Day 77
    {236, 238, 78, 0, 0, 52},             // Day 78
    {239, 243, 79, 0, 0, 53},             // Day 79
    {244, 247, 80, 0, 0, 54},             // Day 80
    {248, 249, 81, 0, 0, NO_VIDEO},       // Day 81
    {250, 252, 82, 0, 0, NO_VIDEO},       // Day 82
    {253, 255, 83, 0, 0, 55},             // Day 83
    {256, 259, 84, 0, 0, NO_VIDEO},       // Day 84
    {260, 262, 85, 0, 0, 56},             // Day 85
    {263, 266, 86, 0, 0, NO_VIDEO},       // Day 86
    {267, 269, 87, 0, 0, 57},             // Day 87
    {270, 274, 88, 0, 0, NO_VIDEO},       // Day 88
    {275, 278, 89, 0, 0, 35},             // Day 89
    {279, 281, 90, 0, 0, NO_VIDEO},       // Day 90
    {282, 284, 91, 0, 0, NO_VIDEO},       // Day 91
    {285, 287, 92, 0, 0, NO_VIDEO},       // Day 92
    {288, 290, 93, 0, 0, 58},             // Day 93
    {291, 293, 94, 0, 0, 59},             // Day 94
    {294, 297, 95, 0, 0, NO_VIDEO},       // Day 95
    {298, 300, 96, 0, 0, 60},             // Day 96
    {301, 303, 97, 0, 0, NO_VIDEO},       // Day 97
    {304, 306, 98, 0, 0, NO_VIDEO},       // Day 98
    {307, 309, 99, 0, 0, 61},             // Day 99
    {310, 312, 100, 0, 0, 62},            // Day 100
    {313, 315, 101, 0, 0, NO_VIDEO},      // Day 101
    {316, 319, 102, 0, 0, NO_VIDEO},      // Day 102
    {320, 323, 103, 0, 0, 63},            // Day 103
    {324, 326, 104, 0, 0, NO_VIDEO},      // Day 104
    {327, 329, 105, 0, 0, 64},            // Day 105
    {330, 331, 106, 0, 0, NO_VIDEO},      // Day 106
    {332, 334, 107, 0, 0, 65},            // Day 107
    {335, 337, 108, 0, 0, NO_VIDEO},      // Day 108
    {679, 682, 109, 0, 0, 66},            // Day 109
    {683, 686, 110, 0, 0, 67},            // Day 110
    {687, 690, 111, 0, 0, 68},            // Day 111
    {691, 695, 112, 0, 0, NO_VIDEO},      // Day 112
    {696, 700, 113, 0, 0, NO_VIDEO},      // Day 113
    {701, 705, 114, 0, 0, 69},            // Day 114
    {706, 708, 115, 0, 0, 70},            // Day 115
    {709, 713, 116, 0, 0, 71},            // Day 116
    {714, 716, 117, 0, 0, NO_VIDEO},      // Day 117
    {717, 719, 118, 0, 0, 72},            // Day 118
    {720, 722, 119, 1, 32, 73},           // Day 119
    {723, 726, 119, 33, 64, 74},          // Day 120
    {727, 729, 119, 65, 96, NO_VIDEO},    // Day 121
    {730, 732, 119, 97, 128, 75},         // Day 122
    {733, 735, 119, 129, 152, NO_VIDEO},  // Day 123
    {736, 738, 119, 153, 176, NO_VIDEO},  // Day 124
    {739, 742, 120, 0, 0, 76},            // Day 125
    {743, 744, 121, 0, 0, NO_VIDEO},      // Day 126
    {745, 747, 122, 0, 0, 77},            // Day 127
    {748, 750, 123, 0, 0, NO_VIDEO},      // Day 128
    {751, 753, 124, 0, 0, 78},            // Day 129
    {754, 757, 125, 0, 0, NO_VIDEO},      // Day 130
    {758, 761, 126, 0, 0, 79},            // Day 131
    {762, 766, 127, 0, 0, 80},            // Day 132
    {767, 769, 128, 0, 0, 81},            // Day 133
    {770, 773, 129, 0, 0, NO_VIDEO},      // Day 134
    {774, 777, 130, 0, 0, NO_VIDEO},      // Day 135
    {778, 780, 131, 0, 0, NO_VIDEO},      // Day 136
    {781, 783, 132, 0, 0, NO_VIDEO},      // Day 137
    {784, 788, 133, 0, 0, NO_VIDEO},      // Day 138
    {789, 792, 134, 0, 0, 82},            // Day 139
    {793, 794, 135, 0, 0, 83},            // Day 140
    {795, 796, 136, 0, 0, 84},            // Day 141
    {802, 804, 137, 0, 0, 85},            // Day 142
    {805, 808, 138, 0, 0, NO_VIDEO},      // Day 143
    {809, 812, 139, 0, 0, NO_VIDEO},      // Day 144
    {813, 815, 140, 0, 0, 86},            // Day 145
    {816, 818, 141, 0, 0, NO_VIDEO},      // Day 146
    {819, 821, 142, 0, 0, 87},            // Day 147
    {822, 825, 143, 0, 0, NO_VIDEO},      // Day 148
    {826, 829, 144, 0, 0, 88},            // Day 149
    {830, 831, 145, 0, 0, 89},            // Day 150
    {832, 834, 146, 0, 0, NO_VIDEO},      // Day 151
    {835, 838, 147, 0, 0, 90},            // Day 152
    {839, 840, 148, 0, 0, NO_VIDEO},      // Day 153
    {841, 844, 149, 0, 0, 91},            // Day 154
    {845, 849, 150, 0, 0, 92},            // Day 155
    {862, 866, 1, 0, 0, 93},              // Day 156
    {867, 871, 2, 0, 0, NO_VIDEO},        // Day 157
    {872, 875, 3, 0, 0, NO_VIDEO},        // Day 158
    {876, 878, 4, 0, 0, 94},              // Day 159
    {879, 883, 5, 0, 0, 95},              // Day 160
    {884, 887, 6, 0, 0, 96},              // Day 161
    {888, 888, 7, 0, 0, 97},              // Day 162
    {889, 892, 8, 0, 0, 98},              // Day 163
    {893, 896, 9, 0, 0, 99},              // Day 164
    {897, 899, 10, 0, 0, NO_VIDEO},       // Day 165
    {900, 902, 11, 0, 0, 100},            // Day 166
    {903, 905, 12, 0, 0, 101},            // Day 167
    {906, 908, 13, 0, 0, 102},            // Day 168
    {909, 910, 14, 0, 0, 103},            // Day 169
    {911, 914, 15, 0, 0, 104},            // Day 170
    {915, 918, 16, 0, 0, NO_VIDEO},       // Day 171
    {919, 924, 17, 0, 0, 105},            // Day 172
    {925, 926, 18, 0, 0, 106},            // Day 173
    {927, 928, 19, 0, 0, NO_VIDEO},       // Day 174
    {478, 479, 20, 0, 0, 107},            // Day 175
    {628, 630, 21, 0, 0, 108},            // Day 176
    {631, 633, 22, 0, 0, 109},            // Day 177
    {634, 636, 23, 0, 0, 110},            // Day 178
    {637, 639, 24, 0, 0, NO_VIDEO},       // Day 179
    {640, 642, 25, 0, 0, NO_VIDEO},       // Day 180
    {643, 645, 26, 0, 0, NO_VIDEO},       // Day 181
    {646, 648, 27, 0, 0, 111},            // Day 182
    {649, 651, 28, 0, 0, 112},            // Day 183
    {652, 654, 29, 0, 0, 113},            // Day 184
    {655, 658, 30, 0, 0, 114},            // Day 185
    {436, 438, 31, 0, 0, 115},            // Day 186
    {439, 442, 32, 0, 0, 116},            // Day 187
    {443, 445, 33, 0, 0, NO_VIDEO},       // Day 188
    {446, 449, 34, 0, 0, 117},            // Day 189
    {450, 454, 35, 0, 0, 118},            // Day 190
    {455, 459, 36, 0, 0, NO_VIDEO},       // Day 191
    {460, 463, 37, 0, 0, NO_VIDEO},       // Day 192
    {464, 466, 38, 0, 0, 119},            // Day 193
    {467, 469, 39, 0, 0, 120},            // Day 194
    {470, 472, 40, 0, 0, NO_VIDEO},       // Day 195
    {473, 474, 41, 0, 0, NO_VIDEO},       // Day 196
    {475, 477, 42, 0, 0, 121},            // Day 197
    {659, 662, 43, 0, 0, 122},            // Day 198
    {663, 666, 44, 0, 0, NO_VIDEO},       // Day 199
    {667, 670, 45, 0, 0, 123},            // Day 200
    {671, 674, 46, 0, 0, 124},            // Day 201
    {675, 678, 47, 0, 0, 125},            // Day 202
    {797, 798, 48, 0, 0, 126},            // Day 203
    {799, 799, 49, 0, 0, NO_VIDEO},       // Day 204
    {800, 801, 50, 0, 0, NO_VIDEO},       // Day 205
    {426, 430, 51, 0, 0, 127},            // Day 206
    {431, 435, 52, 0, 0, NO_VIDEO},       // Day 207
    {850, 852, 53, 0, 0, 128},            // Day 208
    {853, 855, 54, 0, 0, 129},            // Day 209
    {856, 858, 55, 0, 0, 130},            // Day 210
    {859, 861, 56, 0, 0, NO_VIDEO},       // Day 211
    {403, 405, 57, 0, 0, 131},            // Day 212
    {406, 408, 58, 0, 0, 132},            // Day 213
    {409, 412, 59, 0, 0, NO_VIDEO},       // Day 214
    {413, 416, 60, 0, 0, NO_VIDEO},       // Day 215
    {417, 419, 61, 0, 0, NO_VIDEO},       // Day 216
    {420, 421, 62, 0, 0, 133},            // Day 217
    {422, 423, 63, 0, 0, NO_VIDEO},       // Day 218
    {424, 425, 64, 0, 0, NO_VIDEO},       // Day 219
    {338, 346, 65, 0, 0, 134},            // Day 220
    {347, 351, 66, 0, 0, NO_VIDEO},       // Day 221
    {352, 354, 67, 0, 0, 135},            // Day 222
    {355, 358, 68, 0, 0, NO_VIDEO},       // Day 223
    {359, 361, 69, 0, 0, NO_VIDEO},       // Day 224
    {362, 366, 70, 0, 0, 136},            // Day 225
    {367, 370, 71, 0, 0, NO_VIDEO},       // Day 226
    {371, 374, 72, 0, 0, 137},            // Day 227
    {375, 378, 73, 0, 0, 138},            // Day 228
    {379, 383, 74, 0, 0, NO_VIDEO},       // Day 229
    {384, 386, 75, 0, 0, NO_VIDEO},       // Day 230
    {387, 390, 76, 0, 0, 139},            // Day 231
    {391, 393, 77, 0, 0, NO_VIDEO},       // Day 232
    {394, 397, 78, 0, 0, 140},            // Day 233
    {398, 400, 79, 0, 0, NO_VIDEO},       // Day 234
    {401, 402, 80, 0, 0, 141},            // Day 235
    {929, 930, 81, 0, 0, 142},            // Day 236
    {931, 932, 82, 0, 0, 143},            // Day 237
    {933, 934, 83, 0, 0, 144},            // Day 238
    {935, 936, 84, 0, 0, 145},            // Day 239
    {937, 938, 85, 0, 0, NO_VIDEO},       // Day 240
    {939, 940, 86, 0, 0, NO_VIDEO},       // Day 241
    {941, 942, 87, 0, 0, 146},            // Day 242
    {943, 944, 88, 0, 0, 147},            // Day 243
    {945, 946, 89, 0, 0, 148},            // Day 244
    {947, 948, 90, 0, 0, 149},            // Day 245
    {949, 950, 91, 0, 0, NO_VIDEO},       // Day 246
    {951, 952, 92, 0, 0, 150},            // Day 247
    {953, 954, 93, 0, 0, 151},            // Day 248
    {955, 956, 94, 0, 0, 152},            // Day 249
    {957, 958, 95, 0, 0, 153},            // Day 250
    {959, 960, 96, 0, 0, 154},            // Day 251
    {961, 962, 97, 0, 0, 155},            // Day 252
    {963, 964, 98, 0, 0, 156},            // Day 253
    {965, 966, 99, 0, 0, 157},            // Day 254
    {967, 968, 100, 0, 0, 158},           // Day 255
    {969, 970, 101, 0, 0, NO_VIDEO},      // Day 256
    {971, 972, 102, 0, 0, 159},           // Day 257
    {997, 998, 103, 0, 0, 160},           // Day 258
    {999, 1000, 104, 0, 0, 161},          // Day 259
    {1001, 1002, 105, 0, 0, NO_VIDEO},    // Day 260
    {1003, 1004, 106, 0, 0, 162},         // Day 261
    {1005, 1006, 107, 0, 0, NO_VIDEO},    // Day 262
    {1007, 1008, 108, 0, 0, 163},         // Day 263
    {1009, 1011, 109, 0, 0, 164},         // Day 264
    {1012, 1014, 110, 0, 0, 165},         // Day 265
    {1015, 1017, 111, 0, 0, 166},         // Day 266
    {973, 973, 112, 0, 0, 167},           // Day 267
    {974, 975, 113, 0, 0, 168},           // Day 268
    {976, 977, 114, 0, 0, 169},           // Day 269
    {978, 979, 115, 0, 0, 170},           // Day 270
    {980, 981, 116, 0, 0, 171},           // Day 271
    {982, 983, 117, 0, 0, 172},           // Day 272
    {984, 985, 118, 0, 0, 173},           // Day 273
    {986, 988, 119, 1, 32, 174},          // Day 274
    {989, 990, 119, 33, 64, NO_VIDEO},    // Day 275
    {991, 992, 119, 65, 96, 175},         // Day 276
    {993, 994, 119, 97, 128, NO_VIDEO},   // Day 277
    {995, 996, 119, 129, 152, 176},       // Day 278
    {1018, 1019, 119, 153, 176, 177},     // Day 279
    {1020, 1021, 120, 0, 0, 178},         // Day 280
    {1022, 1023, 121, 0, 0, 179},         // Day 281
    {1024, 1025, 122, 0, 0, 180},         // Day 282
    {1026, 1027, 123, 0, 0, NO_VIDEO},    // Day 283
    {1028, 1029, 124, 0, 0, NO_VIDEO},    // Day 284
    {1030, 1031, 125, 0, 0, 181},         // Day 285
    {1032, 1033, 126, 0, 0, NO_VIDEO},    // Day 286
    {1034, 1035, 127, 0, 0, 182},         // Day 287
    {1036, 1037, 128, 0, 0, 183},         // Day 288
    {1038, 1039, 129, 0, 0, 184},         // Day 289
    {1040, 1041, 130, 0, 0, 185},         // Day 290
    {1042, 1043, 131, 0, 0, NO_VIDEO},    // Day 291
    {1044, 1045, 132, 0, 0, 186},         // Day 292
    {1046, 1047, 133, 0, 0, 187},         // Day 293
    {1048, 1049, 134, 0, 0, NO_VIDEO},    // Day 294
    {1050, 1051, 135, 0, 0, 188},         // Day 295
    {1052, 1053, 136, 0, 0, 189},         // Day 296
    {1054, 1056, 137, 0, 0, NO_VIDEO},    // Day 297
    {1057, 1058, 138, 0, 0, NO_VIDEO},    // Day 298
    {1059, 1060, 139, 0, 0, NO_VIDEO},    // Day 299
    {1061, 1061, 140, 0, 0, 190},         // Day 300
    {1062, 1063, 141, 0, 0, 191},         // Day 301
    {1064, 1065, 142, 0, 0, NO_VIDEO},    // Day 302
    {1066, 1067, 143, 0, 0, 192},         // Day 303
    {1068, 1069, 144, 0, 0, NO_VIDEO},    // Day 304
    {1070, 1071, 145, 0, 0, NO_VIDEO},    // Day 305
    {1072, 1073, 146, 0, 0, NO_VIDEO},    // Day 306
    {1074, 1075, 147, 0, 0, 193},         // Day 307
    {1076, 1077, 148, 0, 0, 194},         // Day 308
    {1078, 1079, 149, 0, 0, 195},         // Day 309
    {1080, 1081, 150, 0, 0, 196},         // Day 310
    {1082, 1083, 1, 0, 0, 197},           // Day 311
    {1084, 1085, 2, 0, 0, NO_VIDEO},      // Day 312
    {1086, 1087, 3, 0, 0, 198},           // Day 313
    {1088, 1090, 4, 0, 0, NO_VIDEO},      // Day 314
    {1091, 1092, 5, 0, 0, 199},           // Day 315
    {1093, 1094, 6, 0, 0, NO_VIDEO},      // Day 316
    {1095, 1096, 7, 0, 0, NO_VIDEO},      // Day 317
    {1097, 1098, 8, 0, 0, 200},           // Day 318
    {1099, 1100, 9, 0, 0, 201},           // Day 319
    {1101, 1102, 10, 0, 0, 202},          // Day 320
    {1103, 1104, 11, 0, 0, 203},          // Day 321
    {1105, 1106, 12, 0, 0, 204},          // Day 322
    {1107, 1108, 13, 0, 0, 205},          // Day 323
    {1109, 1110, 14, 0, 0, 206},          // Day 324
    {1111, 1112, 15, 0, 0, 207},          // Day 325
    {1113, 1114, 16, 0, 0, NO_VIDEO},     // Day 326
    {1115, 1115, 17, 0, 0, NO_VIDEO},     // Day 327
    {1116, 1118, 18, 0, 0, 208},          // Day 328
    {1119, 1120, 19, 0, 0, 209},          // Day 329
    {1121, 1122, 20, 0, 0, NO_VIDEO},     // Day 330
    {1123, 1124, 21, 0, 0, 210},          // Day 331
    {1125, 1128, 22, 0, 0, 211},          // Day 332
    {1129, 1131, 23, 0, 0, 212},          // Day 333
    {1132, 1132, 24, 0, 0, 213},          // Day 334
    {1133, 1134, 25, 0, 0, 214},          // Day 335
    {1135, 1136, 26, 0, 0, NO_VIDEO},     // Day 336
    {1137, 1138, 27, 0, 0, NO_VIDEO},     // Day 337
    {1139, 1140, 28, 0, 0, 215},          // Day 338
    {1141, 1142, 29, 0, 0, NO_VIDEO},     // Day 339
    {1143, 1145, 30, 0, 0, 216},          // Day 340
    {1146, 1148, 31, 0, 0, 217},          // Day 341
    {1149, 1150, 32, 0, 0, NO_VIDEO},     // Day 342
    {1151, 1152, 33, 0, 0, 218},          // Day 343
    {1153, 1155, 34, 0, 0, 219},          // Day 344
    {1156, 1158, 35, 0, 0, 220},          // Day 345
    {1159, 1160, 36, 0, 0, 221},          // Day 346
    {1161, 1163, 37, 0, 0, 222},          // Day 347
    {1164, 1165, 38, 0, 0, NO_VIDEO},     // Day 348
    {1166, 1166, 39, 0, 0, 223},          // Day 349
    {1167, 1169, 40, 0, 0, 224},          // Day 350
    {1170, 1171, 41, 0, 0, 225},          // Day 351
    {1172, 1175, 42, 0, 0, NO_VIDEO},     // Day 352
    {1176, 1177, 43, 0, 0, NO_VIDEO},     // Day 353
    {1178, 1180, 44, 0, 0, 226},          // Day 354
    {1181, 1182, 45, 0, 0, NO_VIDEO},     // Day 355
    {1183, 1184, 46, 0, 0, NO_VIDEO},     // Day 356
    {1185, 1186, 47, 0, 0, NO_VIDEO},     // Day 357
    {1187, 1188, 48, 0, 0, 227},          // Day 358
};

int chapterCount(const Day& day) {
  return (day.endChapter >= day.startChapter) ? static_cast<int>(day.endChapter - day.startChapter + 1) : 0;
}

int itemCount(const Day& day) { return chapterCount(day) + 1; }

void formatChapter(const uint16_t chapterOffset, char* buf, const size_t bufSize) {
  if (!buf || bufSize == 0) return;
  int bookIdx = 0;
  int chNum = 1;
  BibleCanon::resolveSpineIndex(chapterOffset, bookIdx, chNum);
  snprintf(buf, bufSize, "%s %d", BibleCanon::BOOKS[bookIdx].name, chNum);
}

void formatPassage(const Day& day, char* buf, const size_t bufSize) {
  if (!buf || bufSize == 0) return;
  int startBook = 0;
  int startCh = 1;
  int endBook = 0;
  int endCh = 1;
  BibleCanon::resolveSpineIndex(day.startChapter, startBook, startCh);
  BibleCanon::resolveSpineIndex(day.endChapter, endBook, endCh);

  if (startBook == endBook) {
    if (startCh == endCh) {
      snprintf(buf, bufSize, "%s %d", BibleCanon::BOOKS[startBook].name, startCh);
    } else {
      snprintf(buf, bufSize, "%s %d-%d", BibleCanon::BOOKS[startBook].name, startCh, endCh);
    }
    return;
  }

  // Multi-book day (e.g. 2 John + 3 John)
  if (startBook == 62 && endBook == 63) {
    snprintf(buf, bufSize, "2 & 3 John");
  } else {
    snprintf(buf, bufSize, "%s %d - %s %d", BibleCanon::BOOKS[startBook].name, startCh, BibleCanon::BOOKS[endBook].name,
             endCh);
  }
}

void formatPsalm(const Day& day, char* buf, const size_t bufSize) {
  if (!buf || bufSize == 0) return;
  if (day.psalmStartVerse > 0 && day.psalmEndVerse > 0) {
    snprintf(buf, bufSize, "Psalm %u:%u-%u", static_cast<unsigned>(day.psalmChapter),
             static_cast<unsigned>(day.psalmStartVerse), static_cast<unsigned>(day.psalmEndVerse));
  } else {
    snprintf(buf, bufSize, "Psalm %u", static_cast<unsigned>(day.psalmChapter));
  }
}

void formatVideoUrl(const uint8_t videoIndex, char* buf, const size_t bufSize) {
  if (!buf || bufSize == 0) return;
  if (videoIndex >= VIDEO_COUNT) {
    buf[0] = '\0';
    return;
  }
  snprintf(buf, bufSize, "%s%s/", VIDEO_URL_PREFIX, VIDEOS[videoIndex].slug);
}

int getPsalmSpineIndex(const Day& day) { return BibleCanon::getSpineIndex(PSALMS_BOOK_INDEX, day.psalmChapter); }

}  // namespace ReadingPlan
