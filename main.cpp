// ############################################################################
// ############################################################################
// ##                                                                        ##
// ##   MDS Guard - Malware Detection System (C++17 + Qt 6)                 ##
// ##   نسخة "ملف واحد" - كل المشروع في main.cpp لوحده                        ##
// ##                                                                        ##
// ##   الملف متقسم كده:                                                   ##
// ##     0) الـ includes والماكروهات الأساسية                              ##
// ##     1) قسم Common: الموديلز والأدوات المشتركة (كلاسات + فانكشنز)     ##
// ##     2) قسم Core: موديول كشف الفيروسات (كلاسات + فانكشنز)             ##
// ##     3) قسم OperatingSystem: موديول نظام التشغيل (كلاسات + فانكشنز)   ##
// ##     4) قسم GUI: الواجهة بـ Qt (كلاسات + فانكشنز)                     ##
// ##     5) الـ main function                                              ##
// ##                                                                        ##
// ##   ليه الكلاسات الأول وبعدها الفانكشنز؟                             ##
// ##     عشان الكومبايلر لازم يشوف تعريف الكلاس قبل ما يشوف تنفيذ          ##
// ##     الفانكشنز بتاعته. الوراثة والـ encapsulation زي ما هم بالظبط.    ##
// ##                                                                        ##
// ##   ملحوظة: كل سطر كود جنبه كومنت بالعربي العامي زي المشروع الأصلي.    ##
// ############################################################################
// ############################################################################

// ============================================================================
// [0] الـ Includes والماكروهات الأساسية
// ============================================================================
#include<iostream>                                     // بنستدعي iostream عشان نقدر نطبع ونقرا من الكونسول
using namespace std;                                   // عرفنا std فوق عشان منكتبش بادئتها قبل كل حاجة
#ifdef _WIN32                                          // على ويندوز بنعمل شوية تظبيطات عشان byte ما يتعارضش مع byte بتاع ويندوز
#ifndef NOMINMAX                                       // لو NOMINMAX مش متعرف
#define NOMINMAX                                       // نمنعه عشان min/max بتوع ويندوز ميبوظوش min/max
#endif                                                 // آخر شرط NOMINMAX
#ifndef WIN32_LEAN_AND_MEAN                            // لو مش متعرف
#define WIN32_LEAN_AND_MEAN                            // نقلل هيدرات ويندوز اللي بتتسحب
#endif                                                 // آخر شرط WIN32_LEAN_AND_MEAN
#include <windows.h>                                   // بنسحب هيدر ويندوز بدري
#ifdef byte                                            // لو فيه byte macro/typedef عامل لخبطة
#undef byte                                            // نشيله عشان byte و using namespace std يشتغلوا تمام
#endif                                                 // آخر شرط byte
#endif                                                 // آخر شرط ويندوز

#ifndef NOMINMAX                                       // لو مش متعرف قبل كده
#define NOMINMAX                                       // نمنع windows.h يعرّف min و max كـ macros عشان ميبوظوش min و max
#endif                                                 // آخر الشرط
#ifndef _CRT_SECURE_NO_WARNINGS                        // لو مش متعرف قبل كده
#define _CRT_SECURE_NO_WARNINGS                        // نسكت تحذيرات دوال الـ CRT القديمة
#endif                                                 // آخر الشرط


// ############################################################################
// ############################################################################
// ##                                                                        ##
// ##                 >>>  بداية جزء الـ OOP (المنطق والكلاسات)  <<<          ##
// ##                                                                        ##
// ##  الجزء ده فيه: Common + Core + OperatingSystem                         ##
// ##  يعني: enums, structs, classes, inheritance, encapsulation,            ##
// ##        polymorphism, abstraction, functions                            ##
// ##  مفيش هنا أي كود GUI / Qt widgets                                     ##
// ##                                                                        ##
// ############################################################################
// ############################################################################
// ############################################################################
// ##  القسم الأول: Common - الموديلز والأدوات المشتركة                     ##
// ##  الكلاسات والـ enums الأول، وبعدين تنفيذ الفانكشنز                    ##
// ############################################################################

// ############################################################################
// ##  Discussion Part (8 students - 28 OOP logic tasks)                    ##
// ##  Students: bishoy-malak-jana-rawan-zeyad-mahmoud                    ##
// ##  Each student has connected tasks - Logic only, no GUI                ##
// ############################################################################
#include <string>                                      // بنستدعي string عشان نستخدم النصوص في المثال
namespace mds::discussion {                            // [OOP: Namespace] بنحط أمثلة المناقشة في namespace لوحدها

// ----------------------------------------------------------------------------
// [Student 1 - bishoy] Task 1/28: Struct لتجميع بيانات الملف
// ----------------------------------------------------------------------------
struct FileNote {                                      // [bishoy-T1][Struct] بنعرف struct تجمع بيانات الملف
    string fileName;                              // [bishoy-T1] اسم الملف
    int sizeKB = 0;                                    // [bishoy-T1] حجم الملف بالكيلوبايت
};                                                     // [bishoy-T1] نهاية الـ struct

// ----------------------------------------------------------------------------
// [Student 1 - bishoy] Task 2/28: Function تعمل FileNote جاهزة
// ----------------------------------------------------------------------------
inline FileNote makeFileNote(const string& name, int sizeKB) { // [bishoy-T2][Function] بتستقبل اسم وحجم وترجع FileNote
    FileNote note;                                     // [bishoy-T2] نعمل object من الـ struct
    note.fileName = name;                              // [bishoy-T2] نخزن الاسم
    note.sizeKB = sizeKB;                              // [bishoy-T2] نخزن الحجم
    return note;                                       // [bishoy-T2] نرجع الـ struct بعد ما اتملت
}                                                      // [bishoy-T2] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 1 - bishoy] Task 3/28: Function تتحقق إن بيانات الملف صحيحة
// ----------------------------------------------------------------------------
inline bool isValidFileNote(const FileNote& note) {    // [bishoy-T3][Function] بتتأكد إن الداتا سليمة
    return !note.fileName.empty() && note.sizeKB >= 0; // [bishoy-T3] الاسم ميكونش فاضي والحجم مايبقاش سالب
}                                                      // [bishoy-T3] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 1 - bishoy] Task 4/28: Function بترجع اسم الملف
// ----------------------------------------------------------------------------
inline string getFileName(const FileNote& note) {      // [bishoy-T4][Function] بتاخد FileNote وترجع اسم الملف
    return note.fileName;                              // [bishoy-T4] نرجع اسم الملف اللي جوه الـ struct
}                                                      // [bishoy-T4] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 1 - bishoy] Task 5/28: Function بتشيك هل الملف صغير
// ----------------------------------------------------------------------------
inline bool isSmallFileNote(const FileNote& note) {    // [bishoy-T5][Function] ترجع true لو الملف صغير
    return note.sizeKB <= 256;                         // [bishoy-T5] لو الحجم 256 KB أو أقل نعتبره صغير
}                                                      // [bishoy-T5] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 1 - bishoy] Task 6/28: Function بتعمل وصف بسيط للملف
// ----------------------------------------------------------------------------
inline string describeFileNote(const FileNote& note) { // [bishoy-T6][Function] بتعمل وصف نصي بسيط للملف
    return note.fileName + " (" + to_string(note.sizeKB) + " KB)"; // [bishoy-T6] نجمع الاسم والحجم في نص واحد
}                                                      // [bishoy-T6] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 2 - malak] Task 7/28: Class فيها Encapsulation للسكور
// ----------------------------------------------------------------------------
class RiskScore {                                      // [malak-T7][Class][Encapsulation] كلاس بتخزن درجة الخطورة
public:                                                // [malak-T7] public عشان نستخدم الدوال من بره
    explicit RiskScore(int startValue = 0)             // [malak-T7][Constructor] بنبدأ بقيمة ابتدائية
        : m_score(startValue) {}                       // [malak-T7] نخزن القيمة في المتغير private

    void addPoints(int points) {                       // [malak-T8][Function] تزود نقاط للسكور
        if (points > 0) {                              // [malak-T8] نتأكد النقاط موجبة
            m_score += points;                         // [malak-T8] نزود على السكور المخفي
        }                                              // [malak-T8] نهاية if
    }                                                  // [malak-T8] نهاية addPoints

    int getScore() const { return m_score; }           // [malak-T9][Getter] نرجع قيمة السكور الحالية

    bool isHighRisk() const { return m_score >= 30; }  // [malak-T9][Function] نعرف هل السكور عالي ولا لأ

private:                                               // [malak-T7] private يعني الداتا مخفية
    int m_score = 0;                                   // [malak-T7][Encapsulation] محدش يعدل السكور مباشرة
};                                                     // [malak-T7] نهاية كلاس RiskScore

// ----------------------------------------------------------------------------
// [Student 3 - jana] Task 10/28: Base Class للوراثة
// ----------------------------------------------------------------------------
class BaseRiskRule {                                   // [jana-T10][Base Class][Inheritance] كلاس أب لقواعد الخطورة
public:                                                // [jana-T10] public
    virtual ~BaseRiskRule() = default;                 // [jana-T10] destructor افتراضي مهم للوراثة
    virtual int extraPoints() const = 0;               // [jana-T10][Polymorphism] دالة pure virtual الابن لازم ينفذها
    virtual string ruleName() const { return "Base"; } // [jana-T10][Function] دالة افتراضية اسم القاعدة
};                                                     // [jana-T10] نهاية الكلاس الأب

// ----------------------------------------------------------------------------
// [Student 3 - jana] Task 11/28: ابن بيرث من BaseRiskRule
// ----------------------------------------------------------------------------
class LargeFileRule : public BaseRiskRule {            // [jana-T11][Inheritance] كلاس ابن لملف كبير
public:                                                // [jana-T11] public
    int extraPoints() const override { return 20; }    // [jana-T11][Override] الملف الكبير يزود 20 نقطة
    string ruleName() const override { return "Large File Rule"; } // [jana-T11] اسم القاعدة
};                                                     // [jana-T11] نهاية LargeFileRule

// ----------------------------------------------------------------------------
// [Student 3 - jana] Task 12/28: Function تستخدم الأب والابن (Polymorphism)
// ----------------------------------------------------------------------------
inline int calculateFinalRisk(const FileNote& note, const BaseRiskRule& rule) { // [jana-T12][Function] بتحسب السكور النهائي
    RiskScore score(10);                               // [jana-T12] نبدأ بسكور 10
    if (isValidFileNote(note) && note.sizeKB > 1024) { // [jana-T12] لو الداتا صحيحة والملف كبير
        score.addPoints(rule.extraPoints());           // [jana-T12][Polymorphism] ننادي extraPoints حسب الابن الحقيقي
    }                                                  // [jana-T12] نهاية if
    return score.getScore();                           // [jana-T12] نرجع السكور النهائي
}                                                      // [jana-T12] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 4 - rawan] Task 13/28: ابن تاني من نفس الأب
// ----------------------------------------------------------------------------
class SmallFileRule : public BaseRiskRule {            // [rawan-T13][Inheritance] ابن تاني للملفات الصغيرة
public:                                                // [rawan-T13] public
    int extraPoints() const override { return 5; }     // [rawan-T13][Override] الملف الصغير يزود 5 نقط
    string ruleName() const override { return "Small File Rule"; } // [rawan-T13] اسم القاعدة
};                                                     // [rawan-T13] نهاية SmallFileRule

// ----------------------------------------------------------------------------
// [Student 4 - rawan] Task 14/28: ابن تالت من نفس الأب
// ----------------------------------------------------------------------------
class MediumFileRule : public BaseRiskRule {           // [rawan-T14][Inheritance] ابن تالت للملفات المتوسطة
public:                                                // [rawan-T14] public
    int extraPoints() const override { return 10; }    // [rawan-T14][Override] الملف المتوسط يزود 10 نقط
    string ruleName() const override { return "Medium File Rule"; } // [rawan-T14] اسم القاعدة
};                                                     // [rawan-T14] نهاية MediumFileRule

// ----------------------------------------------------------------------------
// [Student 4 - rawan] Task 15/28: Function تختار نقاط القاعدة حسب الحجم
// ----------------------------------------------------------------------------
inline int rulePointsBySize(int sizeKB) {              // [rawan-T15][Function] تختار النقاط حسب حجم الملف
    if (sizeKB > 1024) { return 20; }                  // [rawan-T15] كبير = 20
    if (sizeKB > 256) { return 10; }                   // [rawan-T15] متوسط = 10
    return 5;                                          // [rawan-T15] صغير = 5
}                                                      // [rawan-T15] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 5 - zeyad] Task 16/28: Function تشيك الملف كبير ولا لأ
// ----------------------------------------------------------------------------
inline bool isLargeFile(const FileNote& note) {        // [zeyad-T16][Function] ترجع true لو الملف كبير
    return note.sizeKB > 1024;                         // [zeyad-T16] نقارن الحجم بـ 1024 KB
}                                                      // [zeyad-T16] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 5 - zeyad] Task 17/28: Function تصنف حجم الملف كنص
// ----------------------------------------------------------------------------
inline string fileCategoryText(const FileNote& note) { // [zeyad-T17][Function] ترجع تصنيف الحجم
    if (isLargeFile(note)) { return "Large"; }         // [zeyad-T17] لو كبير
    if (note.sizeKB > 256) { return "Medium"; }        // [zeyad-T17] لو متوسط
    return "Small";                                    // [zeyad-T17] غير كده صغير
}                                                      // [zeyad-T17] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 5 - zeyad] Task 18/28: Function تبني تقرير بسيط عن الملف
// ----------------------------------------------------------------------------
inline string buildRiskReport(const FileNote& note, int score) { // [zeyad-T18][Function] تبني نص تقرير بسيط
    return note.fileName + " | " + fileCategoryText(note) + " | score=" + to_string(score); // [zeyad-T18] نجمع الاسم والتصنيف والسكور
}                                                      // [zeyad-T18] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Team] Task 19/28: Function تحول السكور لمستوى نصي
// ----------------------------------------------------------------------------
inline string riskLevelText(int score) {               // [T19][Function] تحول السكور لمستوى
    if (score >= 30) { return "High"; }                // [T19] 30 أو أكتر = High
    if (score >= 15) { return "Medium"; }              // [T19] 15 أو أكتر = Medium
    return "Low";                                      // [T19] أقل = Low
}                                                      // [T19] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Team] Task 20/28: Function تشيك هل السكور عالي
// ----------------------------------------------------------------------------
inline bool isHighRiskScore(int score) {               // [T20][Function] ترجع true لو السكور عالي
    return riskLevelText(score) == "High";             // [T20] نستخدم riskLevelText عشان المنطق يبقى مترابط
}                                                      // [T20] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Team] Task 21/28: Function تبني ملخص نهائي
// ----------------------------------------------------------------------------
inline string buildSummary(const FileNote& note, int score) { // [T21][Function] ملخص نهائي للملف
    return note.fileName + " => " + riskLevelText(score); // [T21] اسم الملف + مستوى الخطورة
}                                                      // [T21] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Team] Task 22/28: Function تنظف/تظبط حجم الملف
// ----------------------------------------------------------------------------
inline int clampSizeKB(int sizeKB) {                   // [T22][Function] تمنع القيم السالبة
    if (sizeKB < 0) { return 0; }                      // [T22] لو سالب رجعه صفر
    return sizeKB;                                     // [T22] غير كده رجعه زي ما هو
}                                                      // [T22] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Team] Task 23/28: Function تطبق القاعدة على RiskScore
// ----------------------------------------------------------------------------
inline int applyRuleToScore(RiskScore& score, const BaseRiskRule& rule) { // [T23][Function] تزود نقاط القاعدة على السكور
    score.addPoints(rule.extraPoints());               // [T23] نستخدم Encapsulation + Polymorphism
    return score.getScore();                           // [T23] نرجع السكور بعد التعديل
}                                                      // [T23] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Team] Task 24/28: Function تجمع اللوجيك كله في pipeline
// ----------------------------------------------------------------------------
inline string evaluateFile(const string& name, int sizeKB, const BaseRiskRule& rule) { // [T24][Function] pipeline كاملة
    FileNote note = makeFileNote(name, clampSizeKB(sizeKB)); // [T24] نجهز FileNote ونظبط الحجم
    int finalScore = calculateFinalRisk(note, rule);   // [T24] نحسب السكور النهائي
    return buildSummary(note, finalScore);             // [T24] نرجع ملخص نهائي
}                                                      // [T24] نهاية الفانكشن

// ----------------------------------------------------------------------------
// [Student 8 - mahmoud] Task 25/28: Struct لبيانات تنبيه بسيط
// ----------------------------------------------------------------------------
struct AlertNote {                                     // [mahmoud-T25][Struct] struct بتجمع بيانات Alert
    string message;                               // [mahmoud-T25] نص رسالة التنبيه
    int code = 0;                                      // [mahmoud-T25] كود بسيط للتنبيه
};                                                     // [mahmoud-T25] نهاية struct AlertNote

// ----------------------------------------------------------------------------
// [Student 8 - mahmoud] Task 26/28: Enum Class لمستوى التنبيه (حاجة كمان)
// ----------------------------------------------------------------------------
enum class AlertLevel {                                // [mahmoud-T26][Enum Class] نوع ثابت لمستوى التنبيه
    Low,                                               // [mahmoud-T26] مستوى منخفض
    Medium,                                            // [mahmoud-T26] مستوى متوسط
    High                                               // [mahmoud-T26] مستوى عالي
};                                                     // [mahmoud-T26] نهاية enum class AlertLevel

// ----------------------------------------------------------------------------
// [Student 8 - mahmoud] Task 27/28: Class فيها Encapsulation للتنبيه
// ----------------------------------------------------------------------------
class AlertBox {                                       // [mahmoud-T27][Class][Encapsulation] كلاس بتدير التنبيه
public:                                                // [mahmoud-T27] public عشان نستخدم الدوال
    AlertBox(const AlertNote& note, AlertLevel level)  // [mahmoud-T27][Constructor] بياخد AlertNote ومستوى التنبيه
        : m_note(note), m_level(level) {}              // [mahmoud-T27] نخزن الداتا جوه الكلاس

    string getMessage() const { return m_note.message; } // [mahmoud-T27][Getter] يرجع رسالة التنبيه
    int getCode() const { return m_note.code; }        // [mahmoud-T27][Getter] يرجع كود التنبيه
    AlertLevel getLevel() const { return m_level; }    // [mahmoud-T27][Getter] يرجع مستوى التنبيه

private:                                               // [mahmoud-T27] private للداتا المخفية
    AlertNote m_note;                                  // [mahmoud-T27][Encapsulation] بيانات التنبيه مخفية جوه الكلاس
    AlertLevel m_level = AlertLevel::Low;              // [mahmoud-T27][Encapsulation] المستوى مخفي جوه الكلاس
};                                                     // [mahmoud-T27] نهاية كلاس AlertBox

// ----------------------------------------------------------------------------
// [Student 8 - mahmoud] Task 28/28: Function تبني نص التنبيه
// ----------------------------------------------------------------------------
inline string formatAlert(const AlertBox& alert) {     // [mahmoud-T28][Function] بتاخد AlertBox وترجع نص جاهز
    string levelText = "LOW";                          // [mahmoud-T28] قيمة افتراضية للمستوى
    if (alert.getLevel() == AlertLevel::Medium) {      // [mahmoud-T28] لو المستوى متوسط
        levelText = "MEDIUM";                          // [mahmoud-T28] نغير النص لـ MEDIUM
    } else if (alert.getLevel() == AlertLevel::High) { // [mahmoud-T28] لو المستوى عالي
        levelText = "HIGH";                            // [mahmoud-T28] نغير النص لـ HIGH
    }                                                  // [mahmoud-T28] نهاية شروط المستوى
    return "[" + levelText + "] #" + to_string(alert.getCode()) + " " + alert.getMessage(); // [mahmoud-T28] نركب نص التنبيه النهائي
}                                                      // [mahmoud-T28] نهاية فانكشن formatAlert

} // namespace mds::discussion                          // [End Namespace] نهاية namespace المناقشة


// ============================================================================
// [CLASSES / DECLARATIONS] Common/Models/ThreatTypes.h
// ============================================================================
// ============================================================================
// ThreatTypes.h
// الملف ده فيه الـ enums المشتركة اللي بتوصف أي تهديد بنلاقيه
// الـ Core بيطلعها، والـ Reports بتطبعها، والـ GUI بتعرضها
// ============================================================================

#include <string>                                     // محتاجين string عشان فانكشنز التحويل لنص

namespace mds::common {                               // كل الحاجات المشتركة بين الموديولز جوه الـ namespace ده

// ============================================================================
// [Enums] أنواع ثابتة بنستخدمها في كل حتة
// ============================================================================

// درجة خطورة التهديد (مترتبة من الأقل للأخطر)
enum class Severity {                                 // enum class = أنواع آمنة ومش بتتحول لـ int لوحدها
    None = 0,                                         // مفيش تهديد أصلاً
    Low = 1,                                          // حاجة مريبة بس غالباً مش مؤذية
    Medium = 2,                                       // محتاجة اليوزر يبص عليها
    High = 3,                                         // غالباً ملف خبيث فعلاً
    Critical = 4                                      // ملف خبيث متأكدين منه (متطابق مع الداتابيز)
};                                                    // آخر الـ enum

// الطريقة اللي اكتشفنا بيها التهديد
enum class DetectionType {                            // كل تقنية كشف ليها قيمة هنا
    HashMatch,                                        // الـ SHA-256 بتاع الملف موجود في الداتابيز
    Signature,                                        // لقينا pattern معروف جوه محتوى الملف
    Heuristic,                                        // مؤشرات مريبة بنجمعها في سكور
    FileType,                                         // الامتداد مش زي النوع الحقيقي أو امتداد دبل
    Metadata                                          // خصائص مريبة (exe مستخبي، مكانه في Temp...)
};                                                    // آخر الـ enum

// نوع الفحص اللي اليوزر اختاره
enum class ScanType {                                 // تلات أنواع فحص
    Quick,                                            // فحص سريع للفولدرات الخطيرة (Downloads, Desktop, Temp)
    Full,                                             // فحص فولدر اليوزر كله
    Custom                                            // فولدرات أو ملفات اليوزر بيختارها بنفسه
};                                                    // آخر الـ enum

// ============================================================================
// [Functions] فانكشنز تحويل من enum لنص والعكس
// ============================================================================
string toString(Severity severity);              // بتحول الخطورة لكلمة زي "High"
string toString(DetectionType type);             // بتحول نوع الكشف لكلمة زي "Hash Match"
string toString(ScanType type);                  // بتحول نوع الفحص لكلمة زي "Quick Scan"
Severity severityFromString(const string& text);            // العكس: من كلمة لـ Severity
DetectionType detectionTypeFromString(const string& text);  // العكس: من كلمة لـ DetectionType
ScanType scanTypeFromString(const string& text);            // العكس: من كلمة لـ ScanType

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Models/ThreatInfo.h
// ============================================================================
// ============================================================================
// ThreatInfo.h
// struct بسيط بيوصف تهديد واحد في ملف واحد
// الـ detectors بتعمله، والـ ScanResult بيشيله، والـ GUI والتقارير بتعرضه
// ============================================================================


#include <chrono>                                     // عشان وقت اكتشاف التهديد
#include <string>                                     // عشان النصوص

namespace mds::common {                               // الـ namespace المشترك

// ============================================================================
// [OOP: Struct] struct = class كل حاجة فيه public، بنستخدمه للداتا البسيطة
// ============================================================================
struct ThreatInfo {                                   // بداية تعريف الـ struct
    string threatName;                           // اسم التهديد زي "Heuristic.Suspicious.Score85"
    string filePath;                             // مسار الملف المصاب كامل
    DetectionType detectionType = DetectionType::Heuristic; // التقنية اللي لقته (قيمة افتراضية)
    Severity severity = Severity::Low;                // خطورته (افتراضياً Low)
    string details;                              // شرح لليوزر: ليه اعتبرناه تهديد
    chrono::system_clock::time_point detectedAt = chrono::system_clock::now(); // امتى اتكشف
};                                                    // آخر الـ struct

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Models/ScanResult.h
// ============================================================================
// ============================================================================
// ScanResult.h
// نتيجة جلسة فحص واحدة كاملة
// الـ MalwareScanner بيعملها، والـ ScanHistory بيحفظها، والتقارير والـ GUI بيعرضوها
// الداتا private ومش بتتغير غير عن طريق الفانكشنز (ده الـ Encapsulation)
// ============================================================================


#include <chrono>                                     // للتوقيت
#include <cstddef>                                    // size_t
#include <string>                                     // النصوص
#include <vector>                                     // لستة التهديدات

namespace mds::common {                               // الـ namespace المشترك

// ============================================================================
// [OOP: Class + Encapsulation] كلاس النتيجة
// ============================================================================
class ScanResult {                                    // بداية الكلاس
public:                                               // الجزء اللي أي حد يقدر يستخدمه
    using Clock = chrono::system_clock;          // اسم مختصر للساعة عشان منكتبش الاسم الطويل

    // ---------------- [Constructor] ----------------
    ScanResult();                                     // constructor فاضي: Custom ومبدأش
    explicit ScanResult(ScanType type);               // constructor بياخد نوع الفحص ويبدأ التايمر (explicit = ممنوع التحويل الضمني)

    // ---------------- [Functions] تعديل (السكانر بيستخدمها وهو شغال) ----------------
    void addThreat(const ThreatInfo& threat);         // يضيف تهديد واحد للنتيجة
    void incrementFilesScanned();                     // يزود عداد الملفات اللي اتفحصت 1
    void incrementErrors();                           // يزود عداد الملفات اللي مقدرناش نقراها 1
    void finish(bool cancelled);                      // يوقف التايمر ويحدد الحالة (خلص ولا اتلغى)

    // ---------------- [Functions] استرجاع (لما نحمل الـ history من الملف) ----------------
    void restore(const string& id, ScanType type, Clock::time_point start,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                 Clock::time_point end, size_t files, size_t errors,  // باقي البارامترات بتاعة نفس الفانكشن
                 const string& status);          // يرجع بناء نتيجة قديمة محفوظة

    // ---------------- [Functions] Getters (قراية بس، const = مش بتغير حاجة) ----------------
    const string& id() const { return m_id; }                       // الـ ID الفريد
    ScanType type() const { return m_type; }                             // نوع الفحص
    Clock::time_point startTime() const { return m_start; }              // وقت البداية
    Clock::time_point endTime() const { return m_end; }                  // وقت النهاية
    size_t filesScanned() const { return m_filesScanned; }          // عدد الملفات اللي اتفحصت
    size_t errorCount() const { return m_errors; }                  // عدد الأخطاء
    const vector<ThreatInfo>& threats() const { return m_threats; } // كل التهديدات (reference عشان منعملش نسخة)
    size_t threatCount() const { return m_threats.size(); }         // عدد التهديدات
    size_t infectedFileCount() const;                               // عدد الملفات المصابة (من غير تكرار)
    Severity highestSeverity() const;                                    // أخطر تهديد لقيناه
    double durationSeconds() const;                                      // مدة الفحص بالثواني
    const string& status() const { return m_status; }               // Completed / Cancelled / Running

private:                                              // الجزء المخفي: محدش يلمسه من بره (Encapsulation)
    static string generateId(Clock::time_point when); // [Functions] بتعمل ID زي "SCAN-20261118-225701-042"

    string m_id;                                 // الـ ID الفريد للفحص
    ScanType m_type = ScanType::Custom;               // نوع الفحص
    Clock::time_point m_start;                        // وقت البداية
    Clock::time_point m_end;                          // وقت النهاية
    size_t m_filesScanned = 0;                   // عداد الملفات
    size_t m_errors = 0;                         // عداد الملفات اللي فشلنا نقراها
    vector<ThreatInfo> m_threats;                // كل التهديدات اللي لقيناها
    string m_status = "Running";                 // الحالة الحالية
};                                                    // آخر الكلاس

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Models/FileMetadata.h
// ============================================================================
// ============================================================================
// FileMetadata.h
// كل المعلومات اللي الـ FileAnalyzer بيعرفها عن الملف قبل ما الكشف يبدأ
// والـ AnalysisContext بيجمع المعلومات دي مع البايتس اللي اتقرت
// عشان كل الـ detectors يشتغلوا على نفس الداتا من غير ما نقرا الديسك تاني
// ============================================================================

#include <cstdint>                                    // أنواع أرقام بحجم ثابت زي uint8_t
#include <filesystem>                                 // filesystem::path للمسارات
#include <string>                                     // النصوص
#include <vector>                                     // vector للبايتس

namespace mds::common {                               // الـ namespace المشترك

// ============================================================================
// [OOP: Struct] معلومات الملف
// ============================================================================
struct FileMetadata {                                 // بداية الـ struct
    filesystem::path path;                       // المسار الكامل للملف
    string fileName;                             // اسم الملف بس زي "invoice.pdf.exe"
    string extension;                            // آخر امتداد بحروف صغيرة زي ".exe"
    uintmax_t sizeBytes = 0;                     // حجم الملف الحقيقي على الديسك
    string lastModified;                         // آخر تعديل بالشكل "YYYY-MM-DD HH:MM:SS"
    bool isHidden = false;                            // الملف مستخبي ولا لأ
    bool isReadOnly = false;                          // الملف read-only ولا لأ
    string detectedType;                         // النوع الحقيقي من أول بايتس: "PE Executable", "PDF"...
    bool isExecutableContent = false;                 // true لو المحتوى برنامج فعلاً
    double entropy = 0.0;                             // العشوائية من 0 لـ 8 (عالية = مضغوط أو متشفر)
    string sha256;                               // بصمة الملف (hex بحروف صغيرة)
    bool truncated = false;                           // true لو الملف أكبر من الحد فقرينا جزء منه بس
};                                                    // آخر الـ struct

// ============================================================================
// [OOP: Struct] الـ context اللي بيتبعت لكل detector
// ============================================================================
struct AnalysisContext {                              // بداية الـ struct
    FileMetadata metadata;                            // المعلومات عن الملف
    vector<uint8_t> content;                // البايتس اللي قريناها من الديسك
};                                                    // آخر الـ struct

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Models/AppSettings.h
// ============================================================================
// ============================================================================
// AppSettings.h
// الإعدادات اللي اليوزر يقدر يغيرها، مشتركة بين الـ Core والـ GUI
// الـ GUI بتحفظها بـ QSettings، والـ Core بيقراها بس
// ============================================================================

#include <cstdint>                                    // uintmax_t
#include <set>                                        // set للامتدادات المستبعدة
#include <string>                                     // النصوص

namespace mds::common {                               // الـ namespace المشترك

// ============================================================================
// [OOP: Struct] إعدادات الكشف
// ============================================================================
struct DetectionOptions {                             // بداية الـ struct
    bool enableHash = true;                           // نشغل الكشف بالهاش
    bool enableSignature = true;                      // نشغل الكشف بالسيجنتشر
    bool enableHeuristic = true;                      // نشغل الكشف بالسكور
    bool enableFileType = true;                       // نشغل فحص نوع الملف
    bool enableMetadata = true;                       // نشغل فحص خصائص الملف
    int heuristicThreshold = 40;                      // أقل سكور (من 100) عشان نعتبر الملف تهديد
};                                                    // آخر الـ struct

// ============================================================================
// [OOP: Struct] إعدادات المشي على الملفات
// ============================================================================
struct ScanOptions {                                  // بداية الـ struct
    bool recursive = true;                            // ندخل جوه الفولدرات الفرعية
    uintmax_t maxFileSizeBytes = 50ull * 1024 * 1024; // أقصى حجم نقراه من الملف (50 ميجا)
    bool skipLargeFiles = false;                      // true = نتجاهل الملفات الأكبر من الحد خالص
    set<string> excludedExtensions{".iso", ".vhd", ".vhdx", ".vmdk"}; // امتدادات مش هنفحصها أبداً
};                                                    // آخر الـ struct

// ============================================================================
// [OOP: Composition] struct جواه structs تانية
// ============================================================================
struct AppSettings {                                  // بداية الـ struct
    DetectionOptions detection;                       // ندور على إيه
    ScanOptions scan;                                 // نمشي على الديسك إزاي
    bool scanStartupHistory = true;                   // نحمل الـ history أول ما البرنامج يفتح
};                                                    // آخر الـ struct

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Interfaces/IScanObserver.h
// ============================================================================
// ============================================================================
// IScanObserver.h
// Interface (Observer design pattern)
// السكانر بينادي الفانكشنز دي وهو شغال، ومش عارف مين اللي بيسمع
// الـ GUI بتعمل implement ليها (ScanWorker) وتحولها لـ Qt signals
// فالـ Core عمره ما بيعتمد على Qt
// ============================================================================


#include <cstddef>                                    // size_t
#include <string>                                     // النصوص

namespace mds::common {                               // الـ namespace المشترك

// ============================================================================
// [OOP: Abstraction + Interface] كلاس كله pure virtual = عقد لازم اللي يورثه ينفذه
// ============================================================================
class IScanObserver {                                 // بداية الـ interface
public:                                               // كله public
    // ---------------- [Destructor] ----------------
    virtual ~IScanObserver() = default;               // virtual destructor عشان لو مسحنا object عن طريق pointer للـ base يتمسح صح

    // ---------------- [OOP: Polymorphism] pure virtual functions (= 0 يعني ملهاش تنفيذ هنا) ----------------
    virtual void onScanStarted(size_t totalFiles) = 0;                // لستة الملفات جهزت وعرفنا عددها
    virtual void onFileScanned(const string& path, size_t index,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                               size_t total) = 0;                     // ملف خلص (عشان الـ progress bar)
    virtual void onThreatFound(const ThreatInfo& threat) = 0;              // لقينا تهديد دلوقتي حالاً
    virtual void onScanFinished(const ScanResult& result) = 0;             // الفحص خلص ودي النتيجة النهائية
};                                                    // آخر الـ interface

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Utilities/Sha256.h
// ============================================================================
// ============================================================================
// Sha256.h
// تنفيذ كامل لخوارزمية SHA-256 من غير أي مكتبة خارجية
// طريقة الاستخدام:  Sha256 h; h.update(data, size); string hex = h.finalHex();
// ============================================================================

#include <array>                                      // array مصفوفة بحجم ثابت
#include <cstddef>                                    // size_t
#include <cstdint>                                    // uint32_t و uint8_t و uint64_t
#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::common {                               // الـ namespace المشترك

// ============================================================================
// [OOP: Class + Encapsulation] كلاس الهاش، الحالة الداخلية كلها private
// ============================================================================
class Sha256 {                                        // بداية الكلاس
public:                                               // الجزء العام
    // ---------------- [Constructor] ----------------
    Sha256();                                         // بيجهز القيم الابتدائية للهاش

    // ---------------- [Functions] ----------------
    void update(const uint8_t* data, size_t length); // [Pointers] بياخد pointer لأول بايت وعدد البايتس، وينفع ننادي عليها كذا مرة
    void update(const vector<uint8_t>& data);        // [Overloading] نفس الاسم بس بياخد vector (أسهل)
    string finalHex();                                    // يقفل الحساب ويرجع 64 حرف hex

    static string hashHex(const vector<uint8_t>& data); // static = تتنادي من غير object، بتحسب الهاش في خطوة واحدة

private:                                              // الجزء المخفي
    void transform(const uint8_t* block);        // [Functions] بتعالج بلوك واحد 64 بايت

    array<uint32_t, 8> m_state{};           // [Arrays] الـ 8 أرقام اللي بتمثل الهاش وهو بيتحسب (H0..H7)
    array<uint8_t, 64> m_buffer{};          // [Arrays] بلوك مستني يكمل 64 بايت
    size_t m_bufferLength = 0;                   // كام بايت موجود دلوقتي في الـ buffer
    uint64_t m_totalBits = 0;                    // طول الرسالة كلها بالبتس
    bool m_finished = false;                          // عشان محدش يستخدمه تاني بعد finalHex
};                                                    // آخر الكلاس

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Utilities/StringUtils.h
// ============================================================================
// ============================================================================
// StringUtils.h
// فانكشنز صغيرة للنصوص من غير أي مكتبات، كل الموديولز بتستخدمها
// ============================================================================

#include <chrono>                                     // للوقت
#include <cstdint>                                    // uintmax_t
#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::common::str {                          // namespace فرعي للنصوص

// ============================================================================
// [Functions] فانكشنز النصوص
// ============================================================================
string toLower(string text);                // بتحول "ABC" لـ "abc"
string trim(const string& text);            // بتشيل المسافات من الأول والآخر
vector<string> split(const string& text, char delimiter); // بتقسم "a|b" لـ {"a","b"}
bool startsWith(const string& text, const string& prefix);     // النص بيبدأ بالكلمة دي؟
string formatBytes(uintmax_t bytes);        // 1536 -> "1.50 KB"
string formatTime(chrono::system_clock::time_point tp);        // وقت -> "2026-11-18 22:57:01"
chrono::system_clock::time_point parseTime(const string& text); // العكس: نص -> وقت
string formatDuration(double seconds);           // 75.2 -> "1m 15s"
string escapeField(const string& text);     // بتأمن \t و \n و \\ عشان نحفظ في ملف
string unescapeField(const string& text);   // العكس بتاع escapeField
string pathToUtf8(const wstring& wide);     // نص ويندوز العريض -> UTF-8 (عشان الأسماء العربي)

} // namespace mds::common::str                       // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Common/Utilities/FileUtils.h
// ============================================================================
// ============================================================================
// FileUtils.h
// فانكشنز خصائص الملفات اللي بتشتغل على أي نظام
// (Windows API على ويندوز، و POSIX على لينكس)
// بيستخدمها Core/Analysis و OperatingSystem/FileSystem
// ============================================================================

#include <cstdint>                                    // uint8_t و uintmax_t
#include <filesystem>                                 // filesystem::path
#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::common::fileutil {                     // namespace فرعي للملفات

// ============================================================================
// [Functions] + [OS] فانكشنز بتكلم نظام التشغيل عن الملفات
// ============================================================================
string toUtf8(const filesystem::path& path);     // مسار -> نص UTF-8 (آمن مع الأسماء العربي)
filesystem::path fromUtf8(const string& text);   // نص UTF-8 -> مسار
bool isHidden(const filesystem::path& path);          // الملف مستخبي؟ (attribute في ويندوز أو اسمه بيبدأ بنقطة)
bool isReadOnly(const filesystem::path& path);        // الملف read-only؟
string lastWriteTime(const filesystem::path& path); // آخر تعديل كنص، أو "" لو فيه مشكلة

// بتقرا maxBytes بايت بالكتير من الملف وتحطهم في out، وترجع false لو فشلت
// [References] out و truncated متبعتين by reference عشان الفانكشن تكتب فيهم
bool readFileBytes(const filesystem::path& path, uintmax_t maxBytes,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                   vector<uint8_t>& out, bool& truncated);  // باقي البارامترات بتاعة نفس الفانكشن

// بتكتب بايتس في ملف (وبتعمل الفولدرات لو مش موجودة)، بيستخدمها مولد العينات والتيستات
bool writeFileBytes(const filesystem::path& path, const vector<uint8_t>& data);  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)
bool writeTextFile(const filesystem::path& path, const string& text); // نفس الكلام بس لنص

} // namespace mds::common::fileutil                  // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Common/Models/ThreatTypes.cpp
// ============================================================================
// ============================================================================
// ThreatTypes.cpp
// هنا تنفيذ فانكشنز التحويل بين الـ enums والنص اللي البني آدم يقراه
// ============================================================================

namespace mds::common {                               // نفس الـ namespace بتاع الهيدر

// ============================================================================
// [Functions] من enum لنص
// ============================================================================

string toString(Severity severity) {             // بتاخد درجة خطورة وترجع اسمها
    switch (severity) {                               // بنشوف القيمة إيه
    case Severity::None:     return "None";           // مفيش خطورة
    case Severity::Low:      return "Low";            // خطورة قليلة
    case Severity::Medium:   return "Medium";         // خطورة متوسطة
    case Severity::High:     return "High";           // خطورة عالية
    case Severity::Critical: return "Critical";       // خطورة قصوى
    }                                                 // آخر الـ switch
    return "Unknown";                                 // احتياطي لو جت قيمة غريبة
}                                                     // آخر الفانكشن

string toString(DetectionType type) {            // بتاخد نوع الكشف وترجع اسمه
    switch (type) {                                   // بنشوف النوع
    case DetectionType::HashMatch: return "Hash Match";   // كشف بالهاش
    case DetectionType::Signature: return "Signature";    // كشف بالسيجنتشر
    case DetectionType::Heuristic: return "Heuristic";    // كشف بالسكور
    case DetectionType::FileType:  return "File Type";    // كشف بنوع الملف
    case DetectionType::Metadata:  return "Metadata";     // كشف بخصائص الملف
    }                                                 // آخر الـ switch
    return "Unknown";                                 // احتياطي
}                                                     // آخر الفانكشن

string toString(ScanType type) {                 // بتاخد نوع الفحص وترجع اسمه
    switch (type) {                                   // بنشوف النوع
    case ScanType::Quick:  return "Quick Scan";       // فحص سريع
    case ScanType::Full:   return "Full Scan";        // فحص كامل
    case ScanType::Custom: return "Custom Scan";      // فحص مخصص
    }                                                 // آخر الـ switch
    return "Unknown";                                 // احتياطي
}                                                     // آخر الفانكشن

// ============================================================================
// [Functions] من نص لـ enum (بنستخدمها لما نقرا الـ history من الملف)
// ============================================================================

Severity severityFromString(const string& text) {      // بتاخد كلمة وترجع الخطورة
    if (text == "Low")      return Severity::Low;           // لو الكلمة Low
    if (text == "Medium")   return Severity::Medium;        // لو Medium
    if (text == "High")     return Severity::High;          // لو High
    if (text == "Critical") return Severity::Critical;      // لو Critical
    return Severity::None;                                  // أي حاجة تانية = مفيش خطورة
}                                                           // آخر الفانكشن

DetectionType detectionTypeFromString(const string& text) { // كلمة -> نوع كشف
    if (text == "Hash Match") return DetectionType::HashMatch;   // هاش
    if (text == "Signature")  return DetectionType::Signature;   // سيجنتشر
    if (text == "Heuristic")  return DetectionType::Heuristic;   // هيوريستك
    if (text == "File Type")  return DetectionType::FileType;    // نوع ملف
    return DetectionType::Metadata;                              // الاختيار الوحيد اللي فاضل
}                                                                // آخر الفانكشن

ScanType scanTypeFromString(const string& text) {      // كلمة -> نوع فحص
    if (text == "Quick Scan") return ScanType::Quick;       // سريع
    if (text == "Full Scan")  return ScanType::Full;        // كامل
    return ScanType::Custom;                                // غير كده يبقى مخصص
}                                                           // آخر الفانكشن

} // namespace mds::common                                  // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Common/Models/ScanResult.cpp
// ============================================================================
// ============================================================================
// ScanResult.cpp
// تنفيذ فانكشنز كلاس ScanResult
// ============================================================================

#include <algorithm>                                  // فانكشنز عامة
#include <atomic>                                     // atomic للعداد الآمن بين الـ threads
#include <cstdio>                                     // snprintf لتكوين النص
#include <ctime>                                      // تحويل الوقت لتاريخ
#include <set>                                        // set عشان نشيل التكرار

namespace mds::common {                               // الـ namespace المشترك

// ============================================================================
// [Constructor] الـ Constructors
// ============================================================================

ScanResult::ScanResult() : ScanResult(ScanType::Custom) {}  // delegating constructor: بينادي الـ constructor التاني بـ Custom

ScanResult::ScanResult(ScanType type)                 // الـ constructor الأساسي
    : m_id(generateId(Clock::now())),                 // initializer list: نعمل ID من الوقت دلوقتي
      m_type(type),                                   // نحفظ نوع الفحص
      m_start(Clock::now()),                          // التايمر يبدأ دلوقتي
      m_end(m_start) {}                               // النهاية = البداية لحد ما نعمل finish()

// ============================================================================
// [Functions] فانكشنز التعديل
// ============================================================================

void ScanResult::addThreat(const ThreatInfo& threat) {       // تضيف تهديد
    m_threats.push_back(threat);                             // ننسخ التهديد ونحطه في آخر اللستة
}                                                            // آخر الفانكشن

void ScanResult::incrementFilesScanned() { ++m_filesScanned; } // ملف كمان اتفحص
void ScanResult::incrementErrors() { ++m_errors; }             // ملف كمان فشل

void ScanResult::finish(bool cancelled) {                    // نقفل الفحص
    m_end = Clock::now();                                    // نوقف التايمر
    m_status = cancelled ? "Cancelled" : "Completed";        // لو اتلغى نكتب Cancelled غير كده Completed
}                                                            // آخر الفانكشن

void ScanResult::restore(const string& id, ScanType type, Clock::time_point start,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                         Clock::time_point end, size_t files, size_t errors,  // باقي البارامترات بتاعة نفس الفانكشن
                         const string& status) {        // نرجع نتيجة قديمة من الملف
    m_id = id;                                               // نحافظ على نفس الـ ID القديم
    m_type = type;                                           // نوع الفحص
    m_start = start;                                         // وقت البداية
    m_end = end;                                             // وقت النهاية
    m_filesScanned = files;                                  // عدد الملفات
    m_errors = errors;                                       // عدد الأخطاء
    m_status = status;                                       // الحالة
    m_threats.clear();                                       // نفضي التهديدات، اللي بيحمل هيضيفها تاني بـ addThreat
}                                                            // آخر الفانكشن

// ============================================================================
// [Functions] فانكشنز القراية والحسابات
// ============================================================================

size_t ScanResult::infectedFileCount() const {          // كام ملف مصاب (من غير تكرار)
    set<string> paths;                             // الـ set مبيقبلش تكرار
    for (const auto& t : m_threats) paths.insert(t.filePath); // نحط مسار كل تهديد، الملف المتكرر هيتحط مرة واحدة
    return paths.size();                                     // عدد المسارات المختلفة
}                                                            // آخر الفانكشن

Severity ScanResult::highestSeverity() const {               // أخطر تهديد
    Severity worst = Severity::None;                         // نبدأ بـ "مفيش"
    for (const auto& t : m_threats)                          // نلف على كل التهديدات
        if (static_cast<int>(t.severity) > static_cast<int>(worst)) worst = t.severity; // لو أخطر من اللي معانا نشيله
    return worst;                                            // نرجع الأخطر
}                                                            // آخر الفانكشن

double ScanResult::durationSeconds() const {                 // مدة الفحص
    return chrono::duration<double>(m_end - m_start).count(); // الفرق بين النهاية والبداية بالثواني
}                                                            // آخر الفانكشن

string ScanResult::generateId(Clock::time_point when) { // نعمل ID فريد
    static atomic<int> counter{0};                      // عداد static بيفضل عايش بين النداءات، عشان ميطلعش ID متكرر في نفس الثانية
    time_t t = Clock::to_time_t(when);                  // نحول الوقت لـ time_t بتاع C
    tm tmValue{};                                       // struct هيشيل السنة والشهر واليوم...
#ifdef _WIN32                                                // لو بنعمل compile على ويندوز
    localtime_s(&tmValue, &t);                               // نسخة ويندوز الآمنة مع الـ threads
#else                                                        // غير كده (لينكس)
    localtime_r(&t, &tmValue);                               // نسخة POSIX الآمنة مع الـ threads
#endif                                                       // آخر الشرط
    char buffer[64];                                         // مكان نكتب فيه النص
    snprintf(buffer, sizeof(buffer), "SCAN-%04d%02d%02d-%02d%02d%02d-%03d", // شكل الـ ID
                  tmValue.tm_year + 1900, tmValue.tm_mon + 1, tmValue.tm_mday,  // السنة (من 1900) والشهر (من 0) واليوم
                  tmValue.tm_hour, tmValue.tm_min, tmValue.tm_sec, (counter++ % 1000)); // الساعة والدقيقة والثانية والعداد
    return buffer;                                           // نرجع النص (بيتحول لـ string لوحده)
}                                                            // آخر الفانكشن

} // namespace mds::common                                   // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Common/Utilities/Sha256.cpp
// ============================================================================
// ============================================================================
// Sha256.cpp
// SHA-256 مكتوبة بشكل مقروء (من غير حاجات خاصة بالبروسيسور)
// ============================================================================

#include <cstdio>                                     // snprintf لتحويل الأرقام لـ hex
#include <stdexcept>                                  // logic_error للأخطاء

namespace mds::common {                               // الـ namespace المشترك

namespace {                                           // namespace من غير اسم = الحاجات دي متشافش بره الملف ده
// [Arrays] ثوابت الجولات: أول 32 بت من الكسر بتاع الجذر التكعيبي لأول 64 عدد أولي (من المعيار الرسمي)
constexpr uint32_t kRoundConstants[64] = {       // constexpr = بتتحسب وقت الـ compile
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, // الجولات 0-7
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, // الجولات 8-15
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, // الجولات 16-23
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, // الجولات 24-31
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, // الجولات 32-39
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, // الجولات 40-47
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, // الجولات 48-55
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2}; // الجولات 56-63

inline uint32_t rotr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); } // [Functions] لف البتس يمين n خانة
} // namespace                                        // آخر الـ namespace المجهول

// ============================================================================
// [Constructor]
// ============================================================================
Sha256::Sha256() {                                    // الـ constructor
    m_state = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,   // القيم الابتدائية من المعيار
               0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};  // (جذور تربيعية لأول 8 أعداد أولية)
}                                                     // آخر الـ constructor

// ============================================================================
// [Functions]
// ============================================================================

void Sha256::update(const uint8_t* data, size_t length) { // ندخل بايتس للهاش
    if (m_finished) throw logic_error("Sha256::update after finalHex"); // لو حد استخدمه بعد ما خلص نرمي error
    for (size_t i = 0; i < length; ++i) {        // نلف على كل بايت
        m_buffer[m_bufferLength++] = data[i];         // [Pointers] نقرا البايت من الـ pointer ونحطه في البلوك
        if (m_bufferLength == 64) {                   // لو البلوك اتملى
            transform(m_buffer.data());               // نعالجه
            m_totalBits += 512;                       // 64 بايت = 512 بت
            m_bufferLength = 0;                       // نبدأ بلوك جديد
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

void Sha256::update(const vector<uint8_t>& data) {        // النسخة اللي بتاخد vector
    if (!data.empty()) update(data.data(), data.size());            // لو مش فاضي نبعته للنسخة اللي بتاخد pointer
}                                                                   // آخر الفانكشن

string Sha256::finalHex() {                      // نقفل الحساب ونرجع النتيجة
    uint64_t totalBits = m_totalBits + m_bufferLength * 8ull;  // الطول الكامل للرسالة بالبتس
    m_buffer[m_bufferLength++] = 0x80;                // نحط بت واحد "1" بعد الرسالة (من المعيار)
    if (m_bufferLength > 56) {                        // لو مفيش مكان للطول (8 بايت) في البلوك ده
        while (m_bufferLength < 64) m_buffer[m_bufferLength++] = 0; // نكمل البلوك أصفار
        transform(m_buffer.data());                   // نعالجه
        m_bufferLength = 0;                           // ونبدأ بلوك جديد
    }                                                 // آخر الشرط
    while (m_bufferLength < 56) m_buffer[m_bufferLength++] = 0;     // أصفار لحد البايت 56
    for (int i = 7; i >= 0; --i)                      // نكتب الطول 64 بت من الأكبر للأصغر (big-endian)
        m_buffer[m_bufferLength++] = static_cast<uint8_t>(totalBits >> (i * 8)); // بايت بايت
    transform(m_buffer.data());                       // آخر معالجة
    m_finished = true;                                // خلاص الهاش خلص

    string hex;                                  // هنا هنجمع النتيجة كنص
    char part[9];                                     // [Arrays] 8 حروف + نهاية النص
    for (uint32_t word : m_state) {              // نلف على الـ 8 أرقام
        snprintf(part, sizeof(part), "%08x", word); // كل رقم يبقى 8 حروف hex
        hex += part;                                  // نزوده على النتيجة
    }                                                 // آخر اللوب
    return hex;                                       // 64 حرف
}                                                     // آخر الفانكشن

string Sha256::hashHex(const vector<uint8_t>& data) { // هاش في خطوة واحدة
    Sha256 hasher;                                    // object جديد ([Constructor] بيتنادى هنا)
    hasher.update(data);                              // ندخله الداتا
    return hasher.finalHex();                         // نرجع النتيجة
}                                                     // آخر الفانكشن (والـ object بيتمسح لوحده هنا)

void Sha256::transform(const uint8_t* block) {   // معالجة بلوك 64 بايت (قلب الخوارزمية)
    uint32_t w[64];                              // [Arrays] جدول الرسالة 64 كلمة
    for (int i = 0; i < 16; ++i)                      // أول 16 كلمة من البلوك نفسه
        w[i] = (uint32_t(block[i * 4]) << 24) | (uint32_t(block[i * 4 + 1]) << 16) | // كل 4 بايتس بيعملوا كلمة
               (uint32_t(block[i * 4 + 2]) << 8) | uint32_t(block[i * 4 + 3]);      // بالترتيب big-endian
    for (int i = 16; i < 64; ++i) {                   // باقي الـ 48 كلمة بنحسبهم من اللي قبلهم
        uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3); // معادلة s0 من المعيار
        uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);  // معادلة s1 من المعيار
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;        // الكلمة الجديدة
    }                                                 // آخر اللوب

    uint32_t a = m_state[0], b = m_state[1], c = m_state[2], d = m_state[3]; // متغيرات شغل بنسخ الحالة
    uint32_t e = m_state[4], f = m_state[5], g = m_state[6], h = m_state[7]; // باقي المتغيرات

    for (int i = 0; i < 64; ++i) {                    // 64 جولة ضغط
        uint32_t s1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);      // Σ1
        uint32_t ch = (e & f) ^ (~e & g);                          // choose: يختار بتس من f أو g حسب e
        uint32_t temp1 = h + s1 + ch + kRoundConstants[i] + w[i];  // أول جزء مؤقت
        uint32_t s0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);      // Σ0
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);                // majority: الأغلبية من a,b,c
        uint32_t temp2 = s0 + maj;                                 // تاني جزء مؤقت
        h = g; g = f; f = e; e = d + temp1;           // نزحلق المتغيرات
        d = c; c = b; b = a; a = temp1 + temp2;       // ونكمل الزحلقة
    }                                                 // آخر اللوب

    m_state[0] += a; m_state[1] += b; m_state[2] += c; m_state[3] += d; // نضيف النتيجة على الحالة
    m_state[4] += e; m_state[5] += f; m_state[6] += g; m_state[7] += h; // باقي الحالة
}                                                     // آخر الفانكشن

} // namespace mds::common                            // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Common/Utilities/StringUtils.cpp
// ============================================================================
// ============================================================================
// StringUtils.cpp
// تنفيذ فانكشنز النصوص
// ============================================================================

#include <algorithm>                                  // transform
#include <cctype>                                     // tolower
#include <cstdio>                                     // snprintf
#include <ctime>                                      // تحويل الوقت
#include <iomanip>                                    // get_time لقراية الوقت من نص
#include <sstream>                                    // istringstream

namespace mds::common::str {                          // نفس الـ namespace

// ============================================================================
// [Functions]
// ============================================================================

string toLower(string text) {               // بناخد نسخة من النص (by value) ونعدل فيها
    transform(text.begin(), text.end(), text.begin(),                       // نلف على كل حرف
                   [](unsigned char c) { return static_cast<char>(tolower(c)); }); // lambda بتصغر الحرف
    return text;                                      // نرجع النسخة المتعدلة
}                                                     // آخر الفانكشن

string trim(const string& text) {           // نشيل المسافات
    const char* spaces = " \t\r\n";                   // [Pointers] الحروف اللي نعتبرها مسافات
    auto first = text.find_first_not_of(spaces);      // أول حرف حقيقي
    if (first == string::npos) return {};        // لو النص كله مسافات نرجع نص فاضي
    auto last = text.find_last_not_of(spaces);        // آخر حرف حقيقي
    return text.substr(first, last - first + 1);      // ناخد الجزء اللي في النص
}                                                     // آخر الفانكشن

vector<string> split(const string& text, char delimiter) { // نقسم النص
    vector<string> parts;                   // هنا هنحط الأجزاء
    string current;                              // الجزء اللي بنبنيه دلوقتي
    for (char c : text) {                             // نلف على كل حرف
        if (c == delimiter) { parts.push_back(current); current.clear(); } // لقينا الفاصل: نقفل الجزء ونبدأ جديد
        else current += c;                            // غير كده نزود الحرف على الجزء
    }                                                 // آخر اللوب
    parts.push_back(current);                         // آخر جزء
    return parts;                                     // نرجع الأجزاء
}                                                     // آخر الفانكشن

bool startsWith(const string& text, const string& prefix) { // بيبدأ بـ prefix؟
    return text.size() >= prefix.size() && text.compare(0, prefix.size(), prefix) == 0; // الطول كفاية والبداية زي بعض
}                                                     // آخر الفانكشن

string formatBytes(uintmax_t bytes) {       // نحول البايتس لشكل مقروء
    const char* units[] = {"B", "KB", "MB", "GB", "TB"}; // [Arrays] الوحدات
    double value = static_cast<double>(bytes);        // نحولها double عشان القسمة
    int unit = 0;                                     // بنبدأ بالبايت
    while (value >= 1024.0 && unit < 4) { value /= 1024.0; ++unit; } // نقسم على 1024 لحد ما نوصل لأكبر وحدة مناسبة
    char buffer[32];                                  // مكان النتيجة
    snprintf(buffer, sizeof(buffer), unit == 0 ? "%.0f %s" : "%.2f %s", value, units[unit]); // البايت من غير كسور، الباقي برقمين عشري
    return buffer;                                    // نرجع النص
}                                                     // آخر الفانكشن

string formatTime(chrono::system_clock::time_point tp) { // وقت -> نص
    time_t t = chrono::system_clock::to_time_t(tp);      // نحوله لـ time_t
    tm tmValue{};                                // struct التاريخ
#ifdef _WIN32                                         // ويندوز
    localtime_s(&tmValue, &t);                        // النسخة الآمنة بتاعة ويندوز
#else                                                 // لينكس
    localtime_r(&t, &tmValue);                        // النسخة الآمنة بتاعة POSIX
#endif                                                // آخر الشرط
    char buffer[32];                                  // مكان النتيجة
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tmValue); // الشكل: سنة-شهر-يوم ساعة:دقيقة:ثانية
    return buffer;                                    // نرجع النص
}                                                     // آخر الفانكشن

chrono::system_clock::time_point parseTime(const string& text) { // نص -> وقت
    tm tmValue{};                                // struct فاضي
    istringstream input(text);                   // نحول النص لـ stream عشان نقرا منه
    input >> get_time(&tmValue, "%Y-%m-%d %H:%M:%S"); // نقرا بنفس الشكل اللي كتبنا بيه
    if (input.fail()) return chrono::system_clock::now(); // لو النص بايظ نرجع الوقت دلوقتي
    tmValue.tm_isdst = -1;                            // نخلي مكتبة C تحدد التوقيت الصيفي لوحدها
    return chrono::system_clock::from_time_t(mktime(&tmValue)); // نحوله لـ time_point
}                                                     // آخر الفانكشن

string formatDuration(double seconds) {          // ثواني -> نص مقروء
    if (seconds < 1.0) {                              // لو أقل من ثانية
        char b[32]; snprintf(b, sizeof(b), "%.0f ms", seconds * 1000.0); return b; // نكتبها بالمللي ثانية
    }                                                 // آخر الشرط
    long total = static_cast<long>(seconds + 0.5);    // نقرب لأقرب ثانية
    long minutes = total / 60, secs = total % 60;     // نقسمها دقايق وثواني
    char buffer[32];                                  // مكان النتيجة
    if (minutes > 0) snprintf(buffer, sizeof(buffer), "%ldm %lds", minutes, secs); // فيه دقايق
    else snprintf(buffer, sizeof(buffer), "%lds", secs);                           // ثواني بس
    return buffer;                                    // نرجع النص
}                                                     // آخر الفانكشن

string escapeField(const string& text) {    // نأمن النص قبل الحفظ
    string out;                                  // النتيجة
    for (char c : text) {                             // نلف على كل حرف
        switch (c) {                                  // نشوف الحرف
        case '\\': out += "\\\\"; break;              // الباك سلاش يبقى اتنين
        case '\t': out += "\\t"; break;               // التاب يبقى \t مكتوبة
        case '\n': out += "\\n"; break;               // السطر الجديد يبقى \n مكتوبة
        case '\r': break;                             // نشيل الـ carriage return خالص
        default: out += c;                            // أي حرف تاني زي ما هو
        }                                             // آخر الـ switch
    }                                                 // آخر اللوب
    return out;                                       // نرجع النص الآمن
}                                                     // آخر الفانكشن

string unescapeField(const string& text) {  // نرجع النص الأصلي
    string out;                                  // النتيجة
    for (size_t i = 0; i < text.size(); ++i) {   // نلف على الحروف
        if (text[i] == '\\' && i + 1 < text.size()) { // لو لقينا باك سلاش وبعده حرف
            char next = text[++i];                    // ناخد الحرف اللي بعده
            out += (next == 't') ? '\t' : (next == 'n') ? '\n' : next; // t -> تاب، n -> سطر جديد، غير كده الحرف نفسه
        } else {                                      // حرف عادي
            out += text[i];                           // نضيفه زي ما هو
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
    return out;                                       // نرجع النص
}                                                     // آخر الفانكشن

string pathToUtf8(const wstring& wide) {    // UTF-16 بتاع ويندوز -> UTF-8 (يدوي عشان يشتغل في أي مكان)
    string out;                                  // النتيجة
    for (size_t i = 0; i < wide.size(); ++i) {   // نلف على الحروف العريضة
        uint32_t cp = static_cast<uint32_t>(wide[i]); // رقم الحرف (code point)
        if (sizeof(wchar_t) == 2 && cp >= 0xD800 && cp <= 0xDBFF && i + 1 < wide.size()) { // لو ده نص حرف (surrogate pair)
            uint32_t low = static_cast<uint32_t>(wide[++i]);   // ناخد النص التاني
            cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);        // نجمعهم في حرف واحد
        }                                             // آخر الشرط
        if (cp < 0x80) out += static_cast<char>(cp);  // حرف إنجليزي عادي = بايت واحد
        else if (cp < 0x800) { out += char(0xC0 | (cp >> 6)); out += char(0x80 | (cp & 0x3F)); } // بايتين (زي العربي)
        else if (cp < 0x10000) { out += char(0xE0 | (cp >> 12)); out += char(0x80 | ((cp >> 6) & 0x3F)); out += char(0x80 | (cp & 0x3F)); } // 3 بايتس
        else { out += char(0xF0 | (cp >> 18)); out += char(0x80 | ((cp >> 12) & 0x3F)); out += char(0x80 | ((cp >> 6) & 0x3F)); out += char(0x80 | (cp & 0x3F)); } // 4 بايتس (زي الإيموجي)
    }                                                 // آخر اللوب
    return out;                                       // نرجع النص
}                                                     // آخر الفانكشن

} // namespace mds::common::str                       // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Common/Utilities/FileUtils.cpp
// ============================================================================
// ============================================================================
// FileUtils.cpp
// تنفيذ فانكشنز الملفات
// ============================================================================

#include <chrono>                                     // تحويل الوقت
#include <fstream>                                    // قراية وكتابة الملفات
#include <system_error>                               // error_code عشان منرميش exceptions

#ifdef _WIN32                                         // [OS] الجزء ده لويندوز بس
#ifndef NOMINMAX                                      // لو مش متعرف
#define NOMINMAX                                      // نمنع windows.h إنه يعرف min و max كـ macros (بيبوظوا min)
#endif                                                // آخر الشرط
#include <windows.h>                                  // [OS] Windows API
#endif                                                // آخر جزء ويندوز

namespace fs = filesystem;                       // اسم مختصر

namespace mds::common::fileutil {                     // نفس الـ namespace

// ============================================================================
// [Functions] + [OS]
// ============================================================================

string toUtf8(const fs::path& path) {            // مسار -> UTF-8
#ifdef _WIN32                                         // ويندوز
    return str::pathToUtf8(path.wstring());           // المسارات في ويندوز UTF-16 من جوه فبنحولها
#else                                                 // لينكس
    return path.string();                             // في لينكس المسار أصلاً بايتس UTF-8
#endif                                                // آخر الشرط
}                                                     // آخر الفانكشن

fs::path fromUtf8(const string& text) {          // UTF-8 -> مسار
#ifdef _WIN32                                         // ويندوز
    int len = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0); // [OS] نسأل ويندوز: محتاجين كام حرف؟
    wstring wide(len > 0 ? len - 1 : 0, L'\0');  // نجهز نص عريض بالحجم ده (من غير حرف النهاية)
    if (len > 1) MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, wide.data(), len); // [OS] التحويل الفعلي
    return fs::path(wide);                            // نعمل مسار من النص العريض
#else                                                 // لينكس
    return fs::path(text);                            // مباشرة
#endif                                                // آخر الشرط
}                                                     // آخر الفانكشن

bool isHidden(const fs::path& path) {                 // الملف مستخبي؟
#ifdef _WIN32                                         // ويندوز
    DWORD attrs = GetFileAttributesW(path.wstring().c_str());   // [OS] نجيب خصائص الملف الحقيقية من ويندوز
    if (attrs == INVALID_FILE_ATTRIBUTES) return false;         // لو فشلنا نعتبره مش مستخبي
    return (attrs & FILE_ATTRIBUTE_HIDDEN) != 0;                // نشوف بت الـ hidden
#else                                                 // لينكس
    string name = path.filename().string();      // اسم الملف
    return !name.empty() && name[0] == '.' && name != "." && name != ".."; // في لينكس الملف المستخبي اسمه بيبدأ بنقطة
#endif                                                // آخر الشرط
}                                                     // آخر الفانكشن

bool isReadOnly(const fs::path& path) {               // الملف read-only؟
#ifdef _WIN32                                         // ويندوز
    DWORD attrs = GetFileAttributesW(path.wstring().c_str());   // [OS] خصائص الملف
    if (attrs == INVALID_FILE_ATTRIBUTES) return false;         // فشل = لأ
    return (attrs & FILE_ATTRIBUTE_READONLY) != 0;              // بت الـ read-only
#else                                                 // لينكس
    error_code ec;                               // هنا هيتحط الخطأ لو حصل (بدل exception)
    auto perms = fs::status(path, ec).permissions();  // [OS] صلاحيات الملف
    if (ec) return false;                             // فشل = لأ
    return (perms & fs::perms::owner_write) == fs::perms::none; // لو صاحب الملف مش بيقدر يكتب يبقى read-only
#endif                                                // آخر الشرط
}                                                     // آخر الفانكشن

string lastWriteTime(const fs::path& path) {     // آخر تعديل
    error_code ec;                               // للخطأ
    auto fileTime = fs::last_write_time(path, ec);    // [OS] الوقت بساعة نظام الملفات
    if (ec) return "";                                // فشل = نص فاضي
    // تحويل من ساعة نظام الملفات لساعة النظام العادية (طريقة C++17 اللي بتشتغل في كل حتة)
    auto systemTime = chrono::time_point_cast<chrono::system_clock::duration>(            // نحول لنفس وحدة الساعة العادية
        fileTime - fs::file_time_type::clock::now() + chrono::system_clock::now());           // الفرق عن دلوقتي + دلوقتي بالساعة العادية
    return str::formatTime(systemTime);               // نرجعه كنص
}                                                     // آخر الفانكشن

bool readFileBytes(const fs::path& path, uintmax_t maxBytes,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                   vector<uint8_t>& out, bool& truncated) { // نقرا الملف (قراية بس، عمرنا ما بنشغله)
    out.clear();                                      // نفضي اللي جاي
    truncated = false;                                // لسه معرفناش
    ifstream file(path, ios::binary);       // نفتح binary عشان محدش يغير البايتس
    if (!file) return false;                          // الملف مقفول أو مفيش صلاحية
    error_code ec;                               // للخطأ
    uintmax_t size = fs::file_size(path, ec);    // الحجم الحقيقي
    if (ec) return false;                             // فشل
    uintmax_t toRead = size;                     // هنقرا الملف كله
    if (size > maxBytes) { toRead = maxBytes; truncated = true; } // إلا لو أكبر من الحد، نقرا جزء ونعلم إنه اتقطع
    out.resize(static_cast<size_t>(toRead));     // نحجز المكان مرة واحدة
    if (toRead > 0) file.read(reinterpret_cast<char*>(out.data()), static_cast<streamsize>(toRead)); // [Pointers] نقرا جوه الـ vector مباشرة
    out.resize(static_cast<size_t>(file.gcount())); // نسيب بس اللي اتقرا فعلاً
    return true;                                      // نجحنا
}                                                     // آخر الفانكشن

bool writeFileBytes(const fs::path& path, const vector<uint8_t>& data) { // نكتب بايتس
    error_code ec;                               // للخطأ
    if (path.has_parent_path()) fs::create_directories(path.parent_path(), ec); // نعمل الفولدر لو مش موجود
    ofstream file(path, ios::binary | ios::trunc); // نفتح للكتابة ونمسح القديم
    if (!file) return false;                          // فشلنا نفتح
    file.write(reinterpret_cast<const char*>(data.data()), static_cast<streamsize>(data.size())); // نكتب كل البايتس
    return static_cast<bool>(file);                   // true لو الكتابة نجحت
}                                                     // آخر الفانكشن

bool writeTextFile(const fs::path& path, const string& text) { // نكتب نص
    return writeFileBytes(path, vector<uint8_t>(text.begin(), text.end())); // نحول النص لبايتس ونستخدم الفانكشن اللي فوق
}                                                     // آخر الفانكشن

} // namespace mds::common::fileutil                  // آخر الـ namespace

// ############################################################################
// ##  القسم التاني: Core - موديول كشف الفيروسات                            ##
// ##  هنا الوراثة الحقيقية: ThreatDetector و 5 كلاسات بتورث منه            ##
// ############################################################################

// ============================================================================
// [CLASSES / DECLARATIONS] Core/Analysis/FileAnalyzer.h
// ============================================================================
// ============================================================================
// FileAnalyzer.h
// [Malware Detection Core - Analysis]
// بيقرا الملف مرة واحدة بس (وعمره ما بيشغله) ويطلع كل المعلومات اللي
// الـ detectors محتاجاها: الحجم، الخصائص، النوع الحقيقي، الـ entropy، والـ SHA-256
// الناتج: common::AnalysisContext
// مين بيستخدمه: الـ DetectionEngine بيناديه لكل ملف الـ FileManager لقاه
// ============================================================================


#include <cstdint>                                    // uint8_t و uintmax_t
#include <filesystem>                                 // المسارات
#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// ============================================================================
// [OOP: Class + Encapsulation] كلاس تحليل الملفات
// ============================================================================
class FileAnalyzer {                                  // بداية الكلاس
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit FileAnalyzer(uintmax_t maxReadBytes = 50ull * 1024 * 1024); // بياخد أقصى حجم نقراه (افتراضي 50 ميجا)

    // ---------------- [Functions] ----------------
    // بيبني الـ context كله، ويرجع false لو الملف مش بيتقري
    // [References] context متبعت by reference عشان نملاه، و const في الآخر = الفانكشن مش بتغير الكلاس
    bool analyze(const filesystem::path& path, common::AnalysisContext& context) const;  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)

    void setMaxReadBytes(uintmax_t bytes) { m_maxReadBytes = bytes; } // [Setter] نغير الحد

    // ---------------- [Functions] static = متعلقة بالكلاس مش بـ object، وpublic عشان التيستات ----------------
    static string detectType(const vector<uint8_t>& content, bool& isExecutable); // النوع من أول بايتس (magic bytes)
    static double calculateEntropy(const vector<uint8_t>& content);  // العشوائية من 0 لـ 8
    static bool looksLikeText(const vector<uint8_t>& content);       // معظمه حروف مقروءة؟

private:                                              // المخفي
    uintmax_t m_maxReadBytes;                    // عمرنا ما هنقرا أكتر من كده من ملف واحد
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Detection/ThreatDatabase.h
// ============================================================================
// ============================================================================
// ThreatDatabase.h
// [Malware Detection Core - Detection]
// داتابيز السيجنتشرز المحلية الموثوقة (مش محتاجة نت)
// شكل الملف (كل سطر entry، و '#' يعني كومنت):
//     HASH | <اسم التهديد> | <الخطورة> | <sha256 hex>
//     SIG  | <اسم التهديد> | <الخطورة> | TEXT:<نص>  أو  HEX:<بايتس hex>
//     HEUR | <اسم المؤشر>  | <الوزن 1..100> | TEXT:<نص>  أو  HEX:<بايتس hex>
// بنفضل HEX عشان ملف الداتابيز نفسه ميبقاش فيه النصوص المريبة،
// فلما نفحص فولدر البرنامج ميكتشفش نفسه
// بيتحمل مرة واحدة أول البرنامج، وبعدين الـ detectors بيقروا منه بس (const)
// ============================================================================


#include <cstdint>                                    // uint8_t
#include <filesystem>                                 // المسارات
#include <istream>                                    // istream للقراية من أي مصدر
#include <optional>                                   // optional = قيمة ممكن تكون موجودة أو لأ
#include <string>                                     // النصوص
#include <unordered_map>                              // hash table للبحث السريع
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// ============================================================================
// [OOP: Struct] أنواع الـ entries في الداتابيز
// ============================================================================
struct HashSignature {                                // بصمة ملف خبيث معروف
    string threatName;                           // اسم التهديد
    common::Severity severity;                        // خطورته
    string sha256;                               // الهاش بحروف صغيرة
};                                                    // آخر الـ struct

struct ByteSignature {                                // pattern جوه ملف خبيث معروف
    string threatName;                           // اسم التهديد
    common::Severity severity;                        // خطورته
    vector<uint8_t> pattern;                // البايتس اللي هندور عليها
};                                                    // آخر الـ struct

struct HeuristicIndicator {                           // مؤشر مريب بس مش دليل لوحده
    string name;                                 // اسمه زي "Process injection API"
    int weight;                                       // بيزود السكور قد إيه لو لقيناه (1..100)
    string text;                                 // النص اللي هندور عليه في الملف
};                                                    // آخر الـ struct

// ============================================================================
// [OOP: Class + Encapsulation] كلاس الداتابيز
// ============================================================================
class ThreatDatabase {                                // بداية الكلاس
public:                                               // العام
    // ---------------- [Constructor] ----------------
    ThreatDatabase() = default;                       // constructor افتراضي (الكومبايلر يعمله)

    // ---------------- [Functions] تحميل ----------------
    bool loadFromFile(const filesystem::path& path);   // يحمل من ملف، false لو الملف مش موجود
    size_t loadFromStream(istream& input);        // يحمل من أي stream ويرجع عدد الـ entries السليمة
    void loadBuiltInDefaults();                             // قيم افتراضية آمنة لو مفيش ملف
    void clear();                                           // يمسح كل حاجة

    // ---------------- [Functions] إضافة يدوي (بتستخدمها التيستات) ----------------
    void addHash(const HashSignature& sig);                 // يضيف هاش
    void addSignature(const ByteSignature& sig);            // يضيف سيجنتشر
    void addIndicator(const HeuristicIndicator& indicator); // يضيف مؤشر

    // ---------------- [Functions] بحث وقراية ----------------
    optional<HashSignature> findHash(const string& sha256) const; // يدور على هاش في O(1)
    const vector<ByteSignature>& signatures() const { return m_signatures; }       // كل السيجنتشرز
    const vector<HeuristicIndicator>& indicators() const { return m_indicators; }  // كل المؤشرات

    size_t hashCount() const { return m_hashes.size(); }          // عدد الهاشات
    size_t signatureCount() const { return m_signatures.size(); } // عدد السيجنتشرز
    size_t indicatorCount() const { return m_indicators.size(); } // عدد المؤشرات
    size_t totalEntries() const { return hashCount() + signatureCount() + indicatorCount(); } // المجموع
    const string& sourceDescription() const { return m_source; }  // اتحملت منين
    void setSourceDescription(const string& text) { m_source = text; } // نغير وصف المصدر

    static vector<uint8_t> parseHex(const string& hex);       // "4D5A" -> {0x4D,0x5A}
    static vector<uint8_t> parsePattern(const string& value); // "TEXT:abc" أو "HEX:616263" -> بايتس

private:                                              // المخفي
    bool parseLine(const string& line);          // [Functions] تحول سطر واحد لـ entry

    unordered_map<string, HashSignature> m_hashes; // المفتاح = الـ sha256 (بحث سريع جداً)
    vector<ByteSignature> m_signatures;          // لستة السيجنتشرز
    vector<HeuristicIndicator> m_indicators;     // لستة المؤشرات
    string m_source = "not loaded";              // وصف المصدر
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Detection/ThreatDetector.h
// ============================================================================
// ============================================================================
// ThreatDetector.h
// [Malware Detection Core - Detection]
// ده أهم ملف في المشروع لشرح الـ OOP:
//   * ThreatDetector = Base class مجرد (abstract) فيه pure virtual functions
//   * 5 كلاسات بيورثوا منه، كل واحد بينفذ طريقة كشف مختلفة
//   * الـ DetectionEngine شايل لستة pointers من نوع ThreatDetector وبينادي
//     detect() على كل واحد من غير ما يعرف هو أنهي نوع بالظبط = Polymorphism
// عشان تضيف طريقة كشف جديدة: اعمل كلاس يورث من ThreatDetector ونفذ
// name() و type() و detect() وسجله في DetectionEngine::createDefaultDetectors()
// ============================================================================


#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// ############################################################################
// ##  [OOP: Abstraction] الـ Base Class المجرد                               ##
// ############################################################################
class ThreatDetector {                                // بداية الـ base class
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit ThreatDetector(const ThreatDatabase& database) : m_database(database) {} // بياخد reference للداتابيز المشتركة (مش نسخة)

    // ---------------- [Destructor] ----------------
    virtual ~ThreatDetector() = default;              // virtual ضروري: لما نمسح كلاس ابن عن طريق pointer للأب، destructor الابن يتنادى صح

    // ---------------- منع النسخ ----------------
    ThreatDetector(const ThreatDetector&) = delete;            // copy constructor ممنوع (= delete)
    ThreatDetector& operator=(const ThreatDetector&) = delete; // copy assignment ممنوع

    // ---------------- [OOP: Polymorphism] pure virtual functions (= 0 يعني لازم الابن ينفذها) ----------------
    virtual string name() const = 0;             // اسم الـ detector زي "Hash Detector"
    virtual common::DetectionType type() const = 0;   // نوع التقنية

    // بيفحص ملف واحد متحلل، ويضيف صفر أو أكتر من التهديدات في findings
    virtual void detect(const common::AnalysisContext& context,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                        vector<common::ThreatInfo>& findings) const = 0;  // باقي البارامترات بتاعة نفس الفانكشن

    // ---------------- [Functions] عادية مشتركة لكل الأبناء ----------------
    bool isEnabled() const { return m_enabled; }      // [Getter] الـ detector شغال؟
    void setEnabled(bool enabled) { m_enabled = enabled; } // [Setter] نشغله أو نطفيه من الإعدادات

protected:                                            // protected = الأبناء يشوفوه بس بره لأ
    // [Functions] فانكشن مساعدة كل الأبناء بيستخدموها عشان يعملوا ThreatInfo بنفس الشكل
    common::ThreatInfo makeThreat(const common::AnalysisContext& context, const string& name,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                  common::Severity severity, const string& details) const;  // باقي البارامترات بتاعة نفس الفانكشن

    const ThreatDatabase& m_database;                 // [References] reference للداتابيز (قراية بس)

private:                                              // المخفي حتى عن الأبناء
    bool m_enabled = true;                            // حالة التشغيل
};                                                    // آخر الـ base class

// ############################################################################
// ##  [OOP: Inheritance] الكلاسات اللي بتورث من ThreatDetector               ##
// ##  ": public ThreatDetector" معناها الكلاس ده "نوع من" ThreatDetector       ##
// ##  و override معناها إننا بنكتب نسختنا من الفانكشن الـ virtual            ##
// ############################################################################

// ---------------------------------------------------------------------------
// 1) [Inheritance] الكشف بالهاش: تطابق SHA-256 بالظبط مع الداتابيز
// ---------------------------------------------------------------------------
class HashDetector : public ThreatDetector {          // بيورث من ThreatDetector
public:                                               // العام
    using ThreatDetector::ThreatDetector;             // [Constructor] بنورث الـ constructor بتاع الأب زي ما هو
    string name() const override { return "Hash Detector"; }                              // [Polymorphism] الاسم بتاعه
    common::DetectionType type() const override { return common::DetectionType::HashMatch; }   // [Polymorphism] النوع بتاعه
    void detect(const common::AnalysisContext& context,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                vector<common::ThreatInfo>& findings) const override;                     // [Polymorphism] طريقته في الكشف
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// 2) [Inheritance] الكشف بالسيجنتشر: بيدور على bytes معروفة جوه المحتوى
// ---------------------------------------------------------------------------
class SignatureDetector : public ThreatDetector {     // بيورث من ThreatDetector
public:                                               // العام
    using ThreatDetector::ThreatDetector;             // [Constructor] نفس constructor الأب
    string name() const override { return "Signature Detector"; }                         // الاسم
    common::DetectionType type() const override { return common::DetectionType::Signature; }   // النوع
    void detect(const common::AnalysisContext& context,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                vector<common::ThreatInfo>& findings) const override;                     // طريقة الكشف

    static bool containsPattern(const vector<uint8_t>& data,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                const vector<uint8_t>& pattern); // [Functions] بحث سريع بخوارزمية Boyer-Moore-Horspool
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// 3) [Inheritance] الكشف بالـ Heuristic: بيجمع سكور من كذا مؤشر ضعيف
// ---------------------------------------------------------------------------
class HeuristicDetector : public ThreatDetector {     // بيورث من ThreatDetector
public:                                               // العام
    HeuristicDetector(const ThreatDatabase& database, int threshold); // [Constructor] خاص بيه: بياخد كمان الحد الأدنى للسكور
    string name() const override { return "Heuristic Detector"; }                         // الاسم
    common::DetectionType type() const override { return common::DetectionType::Heuristic; }   // النوع
    void detect(const common::AnalysisContext& context,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                vector<common::ThreatInfo>& findings) const override;                     // طريقة الكشف

    void setThreshold(int threshold) { m_threshold = threshold; } // [Setter] نغير الحد
    int threshold() const { return m_threshold; }                 // [Getter] نقرا الحد

    // [Functions] بيحسب السكور ولستة الأسباب (public عشان التيستات والشرح)
    int computeScore(const common::AnalysisContext& context, vector<string>& reasons) const;  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)

private:                                              // المخفي
    int m_threshold;                                  // أقل سكور عشان نبلغ عن تهديد
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// 4) [Inheritance] فحص نوع الملف: الامتداد ضد المحتوى الحقيقي، والامتداد الدبل
// ---------------------------------------------------------------------------
class FileTypeDetector : public ThreatDetector {      // بيورث من ThreatDetector
public:                                               // العام
    using ThreatDetector::ThreatDetector;             // [Constructor] نفس constructor الأب
    string name() const override { return "File Type Detector"; }                         // الاسم
    common::DetectionType type() const override { return common::DetectionType::FileType; }    // النوع
    void detect(const common::AnalysisContext& context,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                vector<common::ThreatInfo>& findings) const override;                     // طريقة الكشف

    static bool isDocumentOrMediaExtension(const string& ext); // [Functions] .pdf .jpg .txt ... (شكلها بريء)
    static bool isExecutableExtension(const string& ext);      // [Functions] .exe .dll .scr ... (برامج)
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// 5) [Inheritance] تحليل الـ Metadata: برامج مستخبية، أماكن خطيرة، أنواع غريبة
// ---------------------------------------------------------------------------
class MetadataDetector : public ThreatDetector {      // بيورث من ThreatDetector
public:                                               // العام
    using ThreatDetector::ThreatDetector;             // [Constructor] نفس constructor الأب
    string name() const override { return "Metadata Detector"; }                          // الاسم
    common::DetectionType type() const override { return common::DetectionType::Metadata; }    // النوع
    void detect(const common::AnalysisContext& context,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                vector<common::ThreatInfo>& findings) const override;                     // طريقة الكشف
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Detection/DetectionEngine.h
// ============================================================================
// ============================================================================
// DetectionEngine.h
// [Malware Detection Core - Detection]
// المحرك: شايل الداتابيز والـ FileAnalyzer وكل الـ detectors
// analyzeFile(path) = نحلل الملف مرة -> نشغل كل detector شغال -> النتايج
// بيستخدمه الـ MalwareScanner (نداء لكل ملف)، والـ GUI بتظبطه بـ applyOptions()
// الـ Polymorphism بيحصل فعلاً في runDetectors()
// ============================================================================


#include <filesystem>                                 // المسارات
#include <memory>                                     // unique_ptr (smart pointers)
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// ============================================================================
// [OOP: Class + Composition] المحرك "عنده" داتابيز و analyzer و detectors
// ============================================================================
class DetectionEngine {                               // بداية الكلاس
public:                                               // العام
    // ---------------- [Constructor] ----------------
    DetectionEngine();                                // بيعمل الـ 5 detectors الافتراضيين

    // ---------------- [Functions] ----------------
    ThreatDatabase& database() { return m_database; }               // [References] نرجع الداتابيز نفسها عشان نحمل فيها
    const ThreatDatabase& database() const { return m_database; }   // [Overloading] نسخة const للقراية بس

    void applyOptions(const common::DetectionOptions& options, uintmax_t maxReadBytes); // نطبق إعدادات اليوزر

    // [OOP: Nested Struct] نتيجة تحليل ملف واحد
    struct FileVerdict {                              // struct جوه الكلاس
        bool readOk = false;                          // false = مقدرناش نقرا الملف
        common::FileMetadata metadata;                // معلومات الملف
        vector<common::ThreatInfo> threats;      // فاضية = الملف نضيف
    };                                                // آخر الـ struct
    FileVerdict analyzeFile(const filesystem::path& path) const; // نحلل ملف من الديسك

    // نشغل الـ detectors على context جاهز (التيستات بتستخدمها من غير ديسك)
    vector<common::ThreatInfo> runDetectors(const common::AnalysisContext& context) const;  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)

    const vector<unique_ptr<ThreatDetector>>& detectors() const { return m_detectors; } // لستة الـ detectors (قراية)

private:                                              // المخفي
    void createDefaultDetectors();                    // [Functions] بيسجل الـ 5 تقنيات

    ThreatDatabase m_database;                        // لازم يتعرف قبل الـ detectors عشان يتعمل الأول ويتمسح الآخر
    FileAnalyzer m_analyzer;                          // محلل الملفات
    vector<unique_ptr<ThreatDetector>> m_detectors; // [Pointers + Polymorphism] smart pointers لـ base class شايلة objects من الأبناء
    HeuristicDetector* m_heuristic = nullptr;         // [Pointers] pointer عادي (مش مالك) عشان نغير الحد بسرعة
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Scanner/FileManager.h
// ============================================================================
// ============================================================================
// FileManager.h
// [Malware Detection Core - Scanner]
// بيحول "اليوزر عايز يفحص إيه" للستة ملفات حقيقية
// عارف أماكن الـ Quick والـ Full Scan، وبيمشي في الفولدرات بأمان
// (بيعدي الفولدرات الممنوعة والـ symlinks اللي ممكن تعمل لوب) وبيطبق الاستثناءات
// الـ MalwareScanner بيستخدمه قبل ما الفحص يبدأ
// ============================================================================


#include <atomic>                                     // atomic لزرار Stop
#include <filesystem>                                 // المسارات
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// ============================================================================
// [OOP: Class + Encapsulation]
// ============================================================================
class FileManager {                                   // بداية الكلاس
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit FileManager(const common::ScanOptions& options = {}); // بياخد الإعدادات (افتراضياً الإعدادات العادية)

    // ---------------- [Functions] ----------------
    void setOptions(const common::ScanOptions& options) { m_options = options; } // [Setter] نغير الإعدادات

    // بيجمع الملفات من كل مكان، و stopFlag بيخلي اليوزر يلغي لو التجميع طول
    // [Pointers] stopFlag = pointer ممكن يبقى nullptr لو محدش عايز يلغي
    vector<filesystem::path> collectFiles(const vector<filesystem::path>& roots,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                                    const atomic<bool>* stopFlag = nullptr) const;  // باقي البارامترات بتاعة نفس الفانكشن

    static vector<filesystem::path> quickScanLocations(); // [OS] أماكن الفحص السريع: Downloads, Desktop, Temp...
    static vector<filesystem::path> fullScanLocations();  // [OS] فولدر اليوزر كله
    static filesystem::path userHomeDirectory();               // [OS] %USERPROFILE% أو $HOME

private:                                              // المخفي
    bool shouldInclude(const filesystem::path& file) const; // [Functions] الملف ده هيتفحص ولا مستثنى؟

    common::ScanOptions m_options;                    // الإعدادات
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Scanner/MalwareScanner.h
// ============================================================================
// ============================================================================
// MalwareScanner.h
// [Malware Detection Core - Scanner]
// بيدير جلسة فحص كاملة:
//   FileManager (أنهي ملفات) -> DetectionEngine (لكل ملف) -> ScanResult
// بيبلغ الـ GUI بالتقدم عن طريق IScanObserver (اختياري)
// وبيدعم الإلغاء بـ requestStop() (آمنة مع الـ threads بـ atomic)
// الفحص نفسه blocking، والـ GUI بتشغله من worker thread
// ============================================================================


#include <atomic>                                     // atomic
#include <filesystem>                                 // المسارات
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// [OOP: Struct] طلب الفحص
struct ScanRequest {                                  // بداية الـ struct
    common::ScanType type = common::ScanType::Quick;  // نوع الفحص
    vector<filesystem::path> customTargets; // بنستخدمها في الـ Custom بس
};                                                    // آخر الـ struct

// ============================================================================
// [OOP: Class + Composition]
// ============================================================================
class MalwareScanner {                                // بداية الكلاس
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit MalwareScanner(DetectionEngine& engine); // بياخد reference للمحرك (مش بيملكه)

    // ---------------- [Functions] ----------------
    void applySettings(const common::AppSettings& settings); // يوزع الإعدادات على المساعدين

    // يعمل فحص كامل (blocking)، والـ observer ممكن يبقى nullptr
    common::ScanResult scan(const ScanRequest& request, common::IScanObserver* observer = nullptr); // [Pointers + Polymorphism] observer = pointer لـ interface

    void requestStop() { m_stopRequested = true; }    // الـ GUI بتناديها من الـ thread بتاعها
    bool isRunning() const { return m_running; }      // الفحص شغال دلوقتي؟

    vector<filesystem::path> resolveTargets(const ScanRequest& request) const; // الأماكن الفعلية لطلب معين

private:                                              // المخفي
    DetectionEngine& m_engine;                        // [References] المحرك، اللي عامله هو المسؤول عن عمره
    FileManager m_fileManager;                        // مجمع الملفات
    atomic<bool> m_stopRequested{false};         // علامة الإلغاء (atomic = آمنة بين الـ threads)
    atomic<bool> m_running{false};               // true طول ما scan() شغالة
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Scanner/SafeSampleGenerator.h
// ============================================================================
// ============================================================================
// SafeSampleGenerator.h
// [Malware Detection Core - Scanner]
// بيعمل ملفات ديمو آمنة 100% كل واحد فيها بيشغل طريقة كشف مختلفة
// عشان نعرض المشروع من غير أي فيروس حقيقي
// مفيش ولا ملف منهم يقدر يشتغل أو يعمل حاجة: الـ "برامج" مجرد
// حرفين "MZ" وبعدهم أصفار أو داتا عشوائية، والنصوص فيها كلمات علامة بس
// ============================================================================

#include <filesystem>                                 // المسارات
#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// ============================================================================
// [OOP: Class] كلاس فيه static functions بس (utility class)
// ============================================================================
class SafeSampleGenerator {                           // بداية الكلاس
public:                                               // العام
    struct Sample {                                   // [OOP: Nested Struct] معلومات عينة واحدة
        string fileName;                         // اسمها جوه الفولدر
        string expectedDetection;                // المفروض السكانر يقول إيه (للديمو)
    };                                                // آخر الـ struct

    // [Functions] بيكتب كل العينات في الفولدر ويرجع لستة اللي اتعمل
    static vector<Sample> generate(const filesystem::path& folder);  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)

    static string hashSampleContent();           // [Functions] النص بالظبط اللي الـ SHA-256 بتاعه في الداتابيز
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Reports/ReportGenerator.h
// ============================================================================
// ============================================================================
// ReportGenerator.h
// [Malware Detection Core - Reports]
// بيحول ScanResult لتقرير ينفع يتصدر: نص عادي، CSV، أو HTML
// كله static functions من غير حالة -> سهل نعمله test
// بيستخدمه زرار Export في صفحة الـ History والـ CLI
// ============================================================================


#include <filesystem>                                 // المسارات
#include <string>                                     // النصوص

namespace mds::core {                                 // namespace الـ Core

enum class ReportFormat { Text, Csv, Html };          // [Enums] أشكال التقرير

// ============================================================================
// [OOP: Class] كلاس utility كله static
// ============================================================================
class ReportGenerator {                               // بداية الكلاس
public:                                               // العام
    // ---------------- [Functions] ----------------
    static string toText(const common::ScanResult& result);   // ملخص نص مقروء
    static string toCsv(const common::ScanResult& result);    // صف لكل تهديد (يتفتح في Excel)
    static string toHtml(const common::ScanResult& result);   // صفحة HTML متنسقة

    static string generate(const common::ScanResult& result, ReportFormat format); // يختار حسب الشكل
    static bool exportToFile(const common::ScanResult& result, const filesystem::path& path,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                             ReportFormat format);   // يكتب التقرير في ملف
    static ReportFormat formatFromExtension(const filesystem::path& path); // ".csv" -> Csv

private:                                              // المخفي
    static string csvEscape(const string& field);   // يحط "" حوالين الخانة لو فيها فاصلة أو علامة تنصيص
    static string htmlEscape(const string& text);   // يأمن & < > "
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] Core/Reports/ScanHistory.h
// ============================================================================
// ============================================================================
// ScanHistory.h
// [Malware Detection Core - Reports]
// بيشيل كل ScanResult خلص ويحفظهم في ملف نص مفصول بـ tab
// عشان الـ history يفضل موجود لما البرنامج يتقفل ويتفتح
// شكل الملف:
//   SCAN   <tab> id <tab> type <tab> start <tab> end <tab> files <tab> errors <tab> status
//   THREAT <tab> name <tab> path <tab> technique <tab> severity <tab> time <tab> details
// (سطور THREAT تابعة لسطر SCAN اللي فوقها)
// ============================================================================


#include <filesystem>                                 // المسارات
#include <mutex>                                      // mutex للحماية بين الـ threads
#include <optional>                                   // optional
#include <vector>                                     // vector

namespace mds::core {                                 // namespace الـ Core

// ============================================================================
// [OOP: Class + Encapsulation]
// ============================================================================
class ScanHistory {                                   // بداية الكلاس
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit ScanHistory(filesystem::path storageFile = {}); // مسار فاضي = في الذاكرة بس من غير حفظ

    // ---------------- [Functions] ----------------
    void add(const common::ScanResult& result);       // يضيف ويحفظ على طول
    vector<common::ScanResult> all() const;      // الأحدث الأول (نسخة، آمنة مع الـ threads)
    optional<common::ScanResult> findById(const string& id) const; // يدور بالـ ID (نسخة آمنة)
    size_t size() const;                         // العدد
    void clear();                                     // يمسح من الذاكرة ومن الملف

    bool load();                                      // يقرا من الملف
    bool save() const;                                // يكتب في الملف

    // إجماليات للداشبورد
    size_t totalFilesScanned() const;            // مجموع الملفات في كل الفحوصات
    size_t totalThreats() const;                 // مجموع التهديدات

private:                                              // المخفي
    filesystem::path m_file;                     // ملف الحفظ
    vector<common::ScanResult> m_results;        // الأقدم الأول
    mutable mutex m_mutex;                       // mutable = نقدر نقفله حتى جوه فانكشن const، بيحمي الداتا من الـ GUI والـ worker مع بعض
    static constexpr size_t kMaxEntries = 200;   // أقصى عدد عشان الملف ميكبرش أوي
};                                                    // آخر الكلاس

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Analysis/FileAnalyzer.cpp
// ============================================================================
// ============================================================================
// FileAnalyzer.cpp
// [Malware Detection Core - Analysis] تنفيذ تحليل الملف
// ============================================================================


#include <array>                                      // array للعدادات
#include <cmath>                                      // log2 للـ entropy
#include <cstring>                                    // memcmp لمقارنة البايتس
#include <system_error>                               // error_code

// [Alias] الاختصار fs متعرّف فوق خلاص، فمش هنكرره تاني في نفس الملف الواحد

namespace mds::core {                                 // namespace الـ Core

namespace {                                           // حاجات داخلية للملف ده بس
// [Functions] هل الـ buffer بيبدأ بالبايتس دي؟
bool startsWithBytes(const vector<uint8_t>& data, const char* magic, size_t len) { // [Pointers] magic = pointer لأول حرف
    return data.size() >= len && memcmp(data.data(), magic, len) == 0; // الحجم كفاية والبايتس زي بعض
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ============================================================================
// [Constructor]
// ============================================================================
FileAnalyzer::FileAnalyzer(uintmax_t maxReadBytes) : m_maxReadBytes(maxReadBytes) {} // initializer list بتحفظ الحد

// ============================================================================
// [Functions]
// ============================================================================

bool FileAnalyzer::analyze(const fs::path& path, common::AnalysisContext& context) const { // نحلل ملف
    auto& meta = context.metadata;                    // [References] اسم مختصر للـ metadata (مش نسخة)
    meta = common::FileMetadata{};                    // نمسح أي داتا قديمة
    meta.path = path;                                 // المسار
    meta.fileName = common::fileutil::toUtf8(path.filename());   // اسم الملف للعرض
    meta.extension = common::str::toLower(common::fileutil::toUtf8(path.extension())); // الامتداد بحروف صغيرة

    error_code ec;                               // للخطأ
    meta.sizeBytes = fs::file_size(path, ec);         // [OS] الحجم من نظام الملفات
    if (ec) return false;                             // الملف اختفى أو مفيش صلاحية
    meta.lastModified = common::fileutil::lastWriteTime(path); // [OS] آخر تعديل
    meta.isHidden = common::fileutil::isHidden(path);          // [OS] مستخبي؟
    meta.isReadOnly = common::fileutil::isReadOnly(path);      // [OS] read-only؟

    // نقرا البايتس (قراية بس، binary). الملف عمره ما بيتشغل
    if (!common::fileutil::readFileBytes(path, m_maxReadBytes, context.content, meta.truncated)) // لو القراية فشلت
        return false;                                 // نرجع فشل

    meta.detectedType = detectType(context.content, meta.isExecutableContent); // النوع الحقيقي من الـ magic bytes
    meta.entropy = calculateEntropy(context.content); // عشوائية المحتوى
    meta.sha256 = common::Sha256::hashHex(context.content); // البصمة عشان ندور في الداتابيز
    return true;                                      // نجحنا
}                                                     // آخر الفانكشن

string FileAnalyzer::detectType(const vector<uint8_t>& c, bool& isExecutable) { // نعرف النوع من أول البايتس
    isExecutable = false;                             // نفترض إنه مش برنامج
    if (c.empty()) return "Empty";                    // ملف فاضي
    if (startsWithBytes(c, "MZ", 2)) { isExecutable = true; return "PE Executable"; }          // EXE أو DLL بتاع ويندوز
    if (startsWithBytes(c, "\x7F" "ELF", 4)) { isExecutable = true; return "ELF Executable"; } // برنامج لينكس
    if (startsWithBytes(c, "\xCA\xFE\xBA\xBE", 4) || startsWithBytes(c, "\xCF\xFA\xED\xFE", 4)) { // برنامج ماك أو Java class
        isExecutable = true; return "Mach-O Executable";                                        // نعلم إنه برنامج
    }                                                 // آخر الشرط
    if (startsWithBytes(c, "#!", 2)) { isExecutable = true; return "Script"; } // سكريبت بيبدأ بـ shebang
    if (startsWithBytes(c, "%PDF", 4)) return "PDF";                           // PDF
    if (startsWithBytes(c, "PK\x03\x04", 4)) return "ZIP Archive";             // ZIP (وكمان DOCX/XLSX/JAR/APK)
    if (startsWithBytes(c, "Rar!", 4)) return "RAR Archive";                   // RAR
    if (startsWithBytes(c, "7z\xBC\xAF\x27\x1C", 6)) return "7-Zip Archive";   // 7z
    if (startsWithBytes(c, "\xD0\xCF\x11\xE0", 4)) return "OLE Document";      // DOC/XLS القديمة (ممكن فيها macros)
    if (startsWithBytes(c, "\x89PNG", 4)) return "PNG Image";                  // صورة PNG
    if (startsWithBytes(c, "\xFF\xD8\xFF", 3)) return "JPEG Image";            // صورة JPEG
    if (startsWithBytes(c, "GIF8", 4)) return "GIF Image";                     // صورة GIF
    if (startsWithBytes(c, "ID3", 3)) return "MP3 Audio";                      // صوت MP3
    if (c.size() >= 8 && memcmp(c.data() + 4, "ftyp", 4) == 0) return "MP4 Video"; // فيديو MP4 (العلامة بعد 4 بايتس)
    if (looksLikeText(c)) return "Text";              // معظمه حروف = نص
    return "Binary Data";                             // نوع binary مش معروف
}                                                     // آخر الفانكشن

double FileAnalyzer::calculateEntropy(const vector<uint8_t>& content) { // نحسب الـ Shannon entropy
    if (content.empty()) return 0.0;                  // ملف فاضي = صفر
    array<size_t, 256> counts{};            // [Arrays] عداد لكل قيمة بايت ممكنة (0..255)
    for (uint8_t b : content) ++counts[b];       // نعد كل بايت ظهر كام مرة
    double entropy = 0.0;                             // النتيجة
    const double total = static_cast<double>(content.size()); // العدد الكلي
    for (size_t count : counts) {                // نلف على العدادات
        if (count == 0) continue;                     // log(0) مش معرف فنعدي
        double p = count / total;                     // احتمال ظهور البايت ده
        entropy -= p * log2(p);                  // معادلة شانون
    }                                                 // آخر اللوب
    return entropy;                                   // 0 = كله نفس البايت، 8 = عشوائي تماماً
}                                                     // آخر الفانكشن

bool FileAnalyzer::looksLikeText(const vector<uint8_t>& content) { // النص مقروء؟
    size_t sample = content.size() < 4096 ? content.size() : 4096; // نبص على أول 4 كيلو بس
    if (sample == 0) return false;                    // فاضي = مش نص
    size_t printable = 0;                        // عداد الحروف المقروءة
    for (size_t i = 0; i < sample; ++i) {        // نلف على العينة
        uint8_t b = content[i];                  // البايت الحالي
        if (b == 0) return false;                     // لو فيه بايت صفر يبقى binary أكيد
        if (b >= 32 || b == '\n' || b == '\r' || b == '\t') ++printable; // حرف مقروء (والـ UTF-8 كمان بيتحسب)
    }                                                 // آخر اللوب
    return printable * 100 / sample >= 95;            // لو 95% مقروء يبقى نص
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Detection/ThreatDatabase.cpp
// ============================================================================
// ============================================================================
// ThreatDatabase.cpp
// [Malware Detection Core - Detection] تنفيذ الداتابيز
// ============================================================================


#include <cctype>                                     // isspace
#include <fstream>                                    // قراية الملف
#include <sstream>                                    // istringstream

namespace mds::core {                                 // namespace الـ Core

using namespace mds::common;                          // عشان نكتب Severity من غير common::

// ============================================================================
// [Functions] التحميل
// ============================================================================

bool ThreatDatabase::loadFromFile(const filesystem::path& path) { // نحمل من ملف
    ifstream file(path);                         // نفتح الملف كنص
    if (!file) return false;                          // مش موجود، واللي نادى يقرر يعمل إيه
    clear();                                          // نمسح القديم
    loadFromStream(file);                             // نقرا السطور
    m_source = "file: " + common::fileutil::toUtf8(path.filename()); // نسجل المصدر
    return true;                                      // نجحنا
}                                                     // آخر الفانكشن

size_t ThreatDatabase::loadFromStream(istream& input) { // [References] بنقرا من أي stream (ملف أو نص)
    size_t loaded = 0;                           // عداد الـ entries السليمة
    string line;                                 // السطر الحالي
    while (getline(input, line))                 // نقرا سطر سطر
        if (parseLine(line)) ++loaded;                // لو السطر سليم نعده
    return loaded;                                    // نرجع العدد
}                                                     // آخر الفانكشن

void ThreatDatabase::loadBuiltInDefaults() {          // قيم افتراضية
    // نفس محتوى Resources/signatures/signatures.db، والـ patterns مكتوبة HEX
    // عشان ملف البرنامج نفسه (exe) ميبقاش فيه النصوص دي فيكتشف نفسه
    static const char* kDefaults =                    // [Pointers] pointer لنص ثابت طويل
        "HASH|EICAR-Test-File|High|275a021bbfb6489e54d471899f7db9d1663fc695ec2fe2a2c4538aabf651fd0f\n"                       // ملف الاختبار العالمي EICAR
        "HASH|MDS.TestSample.HashMatch|Critical|6c9df04d4b8677028f27b798a37c28008833d8dc6ffec5ecf5cdb848a0c6e1e6\n"           // عينة الهاش الآمنة بتاعتنا
        "SIG|MDS.TestSample.Signature|High|HEX:4D44532D534146452D544553542D5349474E41545552452D37463341\n"                    // سيجنتشر العينة الآمنة
        "SIG|Packer.UPX.Marker|Low|HEX:55505821\n"                                                                           // علامة برنامج مضغوط بـ UPX
        "HEUR|Remote thread creation API|25|HEX:43726561746552656D6F7465546872656164\n"                                       // API بيعمل thread في برنامج تاني
        "HEUR|Cross-process memory write API|25|HEX:577269746550726F636573734D656D6F7279\n"                                   // API بيكتب في ذاكرة برنامج تاني
        "HEUR|Remote memory allocation API|15|HEX:5669727475616C416C6C6F634578\n"                                             // API بيحجز ذاكرة في برنامج تاني
        "HEUR|Keyboard state polling API|20|HEX:4765744173796E634B65795374617465\n"                                           // API بيقرا الكيبورد (keylogger)
        "HEUR|Global hook installation API|20|HEX:53657457696E646F7773486F6F6B4578\n"                                         // API بيركب hook على النظام
        "HEUR|File download API|15|HEX:55524C446F776E6C6F6164546F46696C65\n"                                                  // API بينزل ملفات من النت
        "HEUR|Encoded PowerShell command|30|HEX:706F7765727368656C6C202D656E63\n"                                             // أمر PowerShell متشفر
        "HEUR|Shadow copy deletion command|40|HEX:76737361646D696E2064656C65746520736861646F7773\n"                           // مسح النسخ الاحتياطية (رانسوموير)
        "HEUR|Registry Run-key persistence|20|HEX:43757272656E7456657273696F6E5C52756E\n";                                    // تشغيل تلقائي مع الويندوز
    clear();                                          // نمسح القديم
    istringstream input(kDefaults);              // نحول النص لـ stream
    loadFromStream(input);                            // ونقراه بنفس الطريقة
    m_source = "built-in defaults";                   // المصدر
}                                                     // آخر الفانكشن

void ThreatDatabase::clear() {                        // نمسح كل حاجة
    m_hashes.clear();                                 // الهاشات
    m_signatures.clear();                             // السيجنتشرز
    m_indicators.clear();                             // المؤشرات
}                                                     // آخر الفانكشن

// ============================================================================
// [Functions] الإضافة والبحث
// ============================================================================

void ThreatDatabase::addHash(const HashSignature& sig) {             // نضيف هاش
    m_hashes[str::toLower(sig.sha256)] = sig;                        // المفتاح بحروف صغيرة عشان البحث يبقى موحد
}                                                                    // آخر الفانكشن
void ThreatDatabase::addSignature(const ByteSignature& sig) {        // نضيف سيجنتشر
    if (!sig.pattern.empty()) m_signatures.push_back(sig);           // pattern فاضي هيطابق أي حاجة فبنرفضه
}                                                                    // آخر الفانكشن
void ThreatDatabase::addIndicator(const HeuristicIndicator& indicator) { // نضيف مؤشر
    if (!indicator.text.empty()) m_indicators.push_back(indicator);  // نفس الكلام: الفاضي مرفوض
}                                                                    // آخر الفانكشن

optional<HashSignature> ThreatDatabase::findHash(const string& sha256) const { // ندور على هاش
    auto it = m_hashes.find(str::toLower(sha256));    // بحث في الـ hash table
    if (it == m_hashes.end()) return nullopt;    // مش موجود = ملف مش معروف (nullopt = مفيش قيمة)
    return it->second;                                // موجود: نرجع بياناته
}                                                     // آخر الفانكشن

// ============================================================================
// [Functions] تحليل النصوص
// ============================================================================

vector<uint8_t> ThreatDatabase::parseHex(const string& hex) { // hex -> بايتس
    vector<uint8_t> bytes;                  // النتيجة
    string clean;                                // النص من غير مسافات
    for (char c : hex) if (!isspace(static_cast<unsigned char>(c))) clean += c; // نشيل المسافات
    if (clean.size() % 2 != 0) return {};             // لازم كل بايت يبقى حرفين
    for (size_t i = 0; i < clean.size(); i += 2) { // ناخد كل حرفين
        try {                                         // نجرب نحول (ممكن يرمي exception)
            bytes.push_back(static_cast<uint8_t>(stoi(clean.substr(i, 2), nullptr, 16))); // نحول من base 16
        } catch (...) {                               // لو فيه حرف مش hex
            return {};                                // نرجع فاضي = فشل
        }                                             // آخر الـ try
    }                                                 // آخر اللوب
    return bytes;                                     // البايتس
}                                                     // آخر الفانكشن

vector<uint8_t> ThreatDatabase::parsePattern(const string& value) { // نحول قيمة الـ pattern لبايتس
    if (str::startsWith(value, "HEX:")) return parseHex(value.substr(4));         // لو HEX: نحول من hex
    string text = str::startsWith(value, "TEXT:") ? value.substr(5) : value; // لو TEXT: نشيل الكلمة، غير كده النص زي ما هو
    return vector<uint8_t>(text.begin(), text.end());                   // نص -> بايتس
}                                                     // آخر الفانكشن

bool ThreatDatabase::parseLine(const string& rawLine) { // نحول سطر لـ entry
    string line = str::trim(rawLine);            // نشيل المسافات
    if (line.empty() || line[0] == '#') return false; // سطر فاضي أو كومنت
    auto fields = str::split(line, '|');              // نقسم على |
    if (fields.size() < 4) return false;              // لازم 4 أجزاء على الأقل
    for (auto& f : fields) f = str::trim(f);          // [References] نشيل المسافات من كل جزء (auto& = نعدل في الأصل)
    const string kind = fields[0];               // نوع السطر HASH/SIG/HEUR
    // لو الـ pattern نفسه جواه | نرجع نلزقه تاني
    string value = fields[3];                    // القيمة
    for (size_t i = 4; i < fields.size(); ++i) value += "|" + fields[i]; // نضيف الباقي

    if (kind == "HASH") {                             // سطر هاش
        if (value.size() != 64) return false;         // sha256 لازم 64 حرف
        addHash({fields[1], severityFromString(fields[2]), value}); // نضيفه
        return true;                                  // نجح
    }                                                 // آخر الشرط
    if (kind == "SIG") {                              // سطر سيجنتشر
        vector<uint8_t> pattern = parsePattern(value);    // نحول القيمة لبايتس
        if (pattern.empty()) return false;            // فاضي = غلط
        addSignature({fields[1], severityFromString(fields[2]), pattern}); // نضيفه
        return true;                                  // نجح
    }                                                 // آخر الشرط
    if (kind == "HEUR") {                             // سطر مؤشر
        int weight = 0;                               // الوزن
        try { weight = stoi(fields[2]); } catch (...) { return false; } // نحول الوزن لرقم، لو فشل السطر غلط
        if (weight <= 0) return false;                // الوزن لازم موجب
        vector<uint8_t> pattern = parsePattern(value);    // نحول القيمة
        if (pattern.empty()) return false;            // فاضي = غلط
        addIndicator({fields[1], weight > 100 ? 100 : weight, string(pattern.begin(), pattern.end())}); // نضيفه (الوزن أقصاه 100)
        return true;                                  // نجح
    }                                                 // آخر الشرط
    return false;                                     // نوع مش معروف
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Detection/ThreatDetector.cpp
// ============================================================================
// ============================================================================
// ThreatDetector.cpp
// [Malware Detection Core - Detection]
// تنفيذ طرق الكشف الخمسة، وكل تهديد معاه details بتشرح ليه اتكشف
// ============================================================================


#include <algorithm>                                  // min
#include <array>                                      // array لجدول الإزاحة
#include <cstdio>                                     // snprintf
#include <set>                                        // set للامتدادات

namespace mds::core {                                 // namespace الـ Core

using namespace mds::common;                          // عشان منكتبش common:: كل شوية

// ############################################################################
// ##  [Functions] فانكشن الـ Base Class المساعدة                             ##
// ############################################################################
ThreatInfo ThreatDetector::makeThreat(const AnalysisContext& context, const string& threatName,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                      Severity severity, const string& details) const { // بنبني تهديد
    ThreatInfo info;                                  // object جديد
    info.threatName = threatName;                     // اسمه
    info.filePath = fileutil::toUtf8(context.metadata.path); // مكانه
    info.detectionType = type();                      // [Polymorphism] type() هنا بتنادي نسخة الكلاس الابن الحقيقي
    info.severity = severity;                         // خطورته
    info.details = details;                           // الشرح لليوزر
    info.detectedAt = chrono::system_clock::now(); // الوقت دلوقتي
    return info;                                      // نرجعه
}                                                     // آخر الفانكشن

// ############################################################################
// ##  1) HashDetector::detect                                               ##
// ############################################################################
void HashDetector::detect(const AnalysisContext& context, vector<ThreatInfo>& findings) const { // [Polymorphism] override
    if (context.metadata.truncated) return;           // لو قرينا جزء بس، الهاش هيبقى غلط فنعدي
    auto match = m_database.findHash(context.metadata.sha256); // ندور على الهاش في الداتابيز
    if (!match) return;                               // مش موجود = نضيف
    findings.push_back(makeThreat(context, match->threatName, match->severity,                          // نضيف تهديد
        "SHA-256 " + context.metadata.sha256 + " matches a known threat in the trusted local database.")); // بالشرح
}                                                     // آخر الفانكشن

// ############################################################################
// ##  2) SignatureDetector                                                  ##
// ############################################################################
bool SignatureDetector::containsPattern(const vector<uint8_t>& data,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                        const vector<uint8_t>& pattern) { // بحث Boyer-Moore-Horspool
    const size_t n = data.size(), m = pattern.size(); // n حجم الملف، m حجم الـ pattern
    if (m == 0 || m > n) return false;                // pattern فاضي أو أكبر من الملف = مفيش
    array<size_t, 256> shift;               // [Arrays] جدول "نقفز قد إيه" لكل بايت
    shift.fill(m);                                    // افتراضياً نقفز طول الـ pattern كله
    for (size_t i = 0; i + 1 < m; ++i) shift[pattern[i]] = m - 1 - i; // البايتس اللي في الـ pattern نقفز أقل
    size_t pos = 0;                              // مكاننا في الملف
    while (pos <= n - m) {                            // طول ما فيه مكان للـ pattern
        size_t j = m;                            // نقارن من اليمين للشمال
        while (j > 0 && data[pos + j - 1] == pattern[j - 1]) --j; // طول ما البايتس متطابقة نرجع لورا
        if (j == 0) return true;                      // اتطابق كله = لقيناه
        pos += shift[data[pos + m - 1]];              // مش متطابق: نقفز حسب الجدول (ده اللي بيخليها سريعة)
    }                                                 // آخر اللوب
    return false;                                     // ملقيناهوش
}                                                     // آخر الفانكشن

void SignatureDetector::detect(const AnalysisContext& context, vector<ThreatInfo>& findings) const { // [Polymorphism] override
    for (const auto& sig : m_database.signatures()) { // نلف على كل سيجنتشر معروف
        if (containsPattern(context.content, sig.pattern)) { // لو لقيناه جوه الملف
            findings.push_back(makeThreat(context, sig.threatName, sig.severity,                 // نضيف تهديد
                "File content contains the known byte signature of '" + sig.threatName +         // الشرح
                "' (" + to_string(sig.pattern.size()) + " bytes)."));                       // وحجم السيجنتشر
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

// ############################################################################
// ##  3) HeuristicDetector                                                  ##
// ############################################################################
HeuristicDetector::HeuristicDetector(const ThreatDatabase& database, int threshold) // [Constructor]
    : ThreatDetector(database), m_threshold(threshold) {} // [Inheritance] بننادي constructor الأب الأول، وبعدين نحفظ الحد

int HeuristicDetector::computeScore(const AnalysisContext& context, vector<string>& reasons) const { // نحسب السكور
    int score = 0;                                    // نبدأ من صفر
    const auto& meta = context.metadata;              // [References] اسم مختصر

    for (const auto& indicator : m_database.indicators()) { // نلف على المؤشرات المريبة
        vector<uint8_t> pattern(indicator.text.begin(), indicator.text.end()); // نحول النص لبايتس
        if (SignatureDetector::containsPattern(context.content, pattern)) { // لو لقيناه في الملف
            score += indicator.weight;                // نزود الوزن بتاعه
            reasons.push_back(indicator.name + " (+" + to_string(indicator.weight) + ")"); // ونسجل السبب
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
    if (meta.isExecutableContent && meta.entropy >= 7.2) { // برنامج والـ entropy عالية = غالباً مضغوط أو متشفر
        score += 25;                                  // +25
        char buf[96];                                 // مكان النص
        snprintf(buf, sizeof(buf), "High entropy executable %.2f/8 - possibly packed (+25)", meta.entropy); // السبب بالرقم
        reasons.push_back(buf);                       // نسجله
    }                                                 // آخر الشرط
    if (meta.isExecutableContent && meta.isHidden) {  // برنامج ومستخبي
        score += 15;                                  // +15
        reasons.push_back("Executable is hidden (+15)"); // السبب
    }                                                 // آخر الشرط
    return min(score, 100);                      // أقصى سكور 100
}                                                     // آخر الفانكشن

void HeuristicDetector::detect(const AnalysisContext& context, vector<ThreatInfo>& findings) const { // [Polymorphism] override
    vector<string> reasons;                 // الأسباب
    int score = computeScore(context, reasons);       // نحسب السكور
    if (score < m_threshold) return;                  // أقل من الحد = مش تهديد
    Severity severity = score >= 85 ? Severity::High : (score >= 60 ? Severity::Medium : Severity::Low); // الخطورة حسب السكور
    string details = "Heuristic score " + to_string(score) + "/100 (threshold " +   // نبني الشرح
                          to_string(m_threshold) + "). Indicators: ";                     // بالحد
    for (size_t i = 0; i < reasons.size(); ++i) details += (i ? "; " : "") + reasons[i]; // ونضيف الأسباب بينهم ;
    findings.push_back(makeThreat(context, "Heuristic.Suspicious.Score" + to_string(score), // نضيف التهديد
                                  severity, details));                                         // بالخطورة والشرح
}                                                     // آخر الفانكشن

// ############################################################################
// ##  4) FileTypeDetector                                                   ##
// ############################################################################
bool FileTypeDetector::isDocumentOrMediaExtension(const string& ext) { // امتداد شكله بريء؟
    static const set<string> kSafeLooking{  // static = بيتعمل مرة واحدة بس
        ".pdf", ".doc", ".docx", ".xls", ".xlsx", ".ppt", ".pptx", ".txt", ".rtf", ".csv",  // مستندات
        ".jpg", ".jpeg", ".png", ".gif", ".bmp", ".mp3", ".mp4", ".avi", ".mkv", ".wav", ".zip"}; // صور وصوت وفيديو
    return kSafeLooking.count(ext) > 0;               // موجود في الـ set؟
}                                                     // آخر الفانكشن

bool FileTypeDetector::isExecutableExtension(const string& ext) { // امتداد برنامج؟
    static const set<string> kExecutable{   // الامتدادات اللي بتتشغل
        ".exe", ".dll", ".scr", ".com", ".pif", ".sys", ".cpl", ".bat", ".cmd", ".ps1", ".vbs", ".js", ".msi"}; // لستة البرامج والسكريبتات
    return kExecutable.count(ext) > 0;                // موجود؟
}                                                     // آخر الفانكشن

void FileTypeDetector::detect(const AnalysisContext& context, vector<ThreatInfo>& findings) const { // [Polymorphism] override
    const auto& meta = context.metadata;              // اسم مختصر
    const bool binaryProgram = meta.isExecutableContent && meta.detectedType != "Script"; // برنامج حقيقي مش سكريبت

    // أ) برنامج متنكر في شكل مستند أو صورة: "photo.jpg" وهو بيبدأ بـ "MZ"
    if (binaryProgram && isDocumentOrMediaExtension(meta.extension)) { // برنامج وامتداده بريء
        findings.push_back(makeThreat(context, "FileType.DisguisedExecutable", Severity::High,                  // خطورة عالية
            "Extension '" + meta.extension + "' suggests a harmless document, but the content is a " +          // الشرح
            meta.detectedType + "."));                                                                           // والنوع الحقيقي
    }                                                 // آخر الشرط

    // ب) امتداد دبل: "invoice.pdf.exe"
    string lowerName = str::toLower(meta.fileName); // الاسم بحروف صغيرة
    auto lastDot = lowerName.rfind('.');              // آخر نقطة
    if (lastDot != string::npos && lastDot > 0) { // لو فيه نقطة مش في الأول
        auto prevDot = lowerName.rfind('.', lastDot - 1); // النقطة اللي قبلها
        if (prevDot != string::npos) {           // لو فيه نقطتين
            string innerExt = lowerName.substr(prevDot, lastDot - prevDot); // الامتداد الداخلي زي ".pdf"
            if (isExecutableExtension(meta.extension) && isDocumentOrMediaExtension(innerExt)) { // آخر امتداد برنامج واللي قبله بريء
                findings.push_back(makeThreat(context, "FileType.DoubleExtension", Severity::Medium,             // خطورة متوسطة
                    "File name uses a double extension ('" + innerExt + meta.extension +                         // الشرح
                    "'), a common trick to hide executables."));                                                 // حيلة معروفة
            }                                         // آخر الشرط
        }                                             // آخر الشرط
    }                                                 // آخر الشرط

    // ج) برنامج مزيف: امتداده exe/dll/scr/sys بس المحتوى مش برنامج PE
    static const set<string> kPeExtensions{".exe", ".dll", ".scr", ".sys"}; // امتدادات لازم تبقى PE
    if (kPeExtensions.count(meta.extension) && meta.sizeBytes > 0 && meta.detectedType != "PE Executable") { // الامتداد PE والمحتوى لأ
        findings.push_back(makeThreat(context, "FileType.InvalidExecutable", Severity::Low,                     // خطورة قليلة
            "Extension '" + meta.extension + "' expects a PE executable, but content is '" +                    // الشرح
            meta.detectedType + "' (corrupted or fake file)."));                                                 // بايظ أو مزيف
    }                                                 // آخر الشرط
}                                                     // آخر الفانكشن

// ############################################################################
// ##  5) MetadataDetector::detect                                           ##
// ############################################################################
void MetadataDetector::detect(const AnalysisContext& context, vector<ThreatInfo>& findings) const { // [Polymorphism] override
    const auto& meta = context.metadata;              // اسم مختصر
    if (!meta.isExecutableContent) return;            // القواعد دي للبرامج بس

    if (meta.isHidden) {                              // برنامج مستخبي
        findings.push_back(makeThreat(context, "Metadata.HiddenExecutable", Severity::Medium, // متوسط
            "Executable content with the hidden attribute set."));                            // الشرح
    }                                                 // آخر الشرط
    if (meta.extension == ".scr" || meta.extension == ".pif") { // شاشة توقف أو PIF
        findings.push_back(makeThreat(context, "Metadata.RareExecutableType", Severity::Medium, // متوسط
            "'" + meta.extension + "' executables are rarely legitimate and often used by malware.")); // نادراً ما بيبقوا سليمين
    }                                                 // آخر الشرط
    string lowerPath = str::toLower(fileutil::toUtf8(meta.path)); // المسار بحروف صغيرة
    bool inTemp = lowerPath.find("\\temp\\") != string::npos ||   // فولدر Temp في ويندوز
                  lowerPath.find("/tmp/") != string::npos ||      // أو /tmp في لينكس
                  lowerPath.find("\\appdata\\local\\temp") != string::npos; // أو Temp بتاع اليوزر
    if (inTemp && meta.detectedType == "PE Executable") { // برنامج ويندوز في Temp
        findings.push_back(makeThreat(context, "Metadata.ExecutableInTemp", Severity::Low,     // قليل
            "Program stored in a temporary folder (common drop location for malware)."));      // مكان مشهور للفيروسات
    }                                                 // آخر الشرط
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Detection/DetectionEngine.cpp
// ============================================================================
// ============================================================================
// DetectionEngine.cpp
// [Malware Detection Core - Detection] تنفيذ المحرك
// ============================================================================

namespace mds::core {                                 // namespace الـ Core

using namespace mds::common;                          // اختصار

// ============================================================================
// [Constructor]
// ============================================================================
DetectionEngine::DetectionEngine() {                  // الـ constructor
    createDefaultDetectors();                         // نجهز الـ detectors على طول
}                                                     // آخر الـ constructor

// ============================================================================
// [Functions]
// ============================================================================

void DetectionEngine::createDefaultDetectors() {      // نسجل التقنيات
    m_detectors.clear();                              // نفضي اللستة
    // [OOP: Polymorphism] كل سطر بيعمل object من كلاس ابن ويحطه في لستة نوعها base class
    m_detectors.push_back(make_unique<HashDetector>(m_database));       // أقوى دليل الأول: الهاش
    m_detectors.push_back(make_unique<SignatureDetector>(m_database));  // بعده السيجنتشر
    auto heuristic = make_unique<HeuristicDetector>(m_database, DetectionOptions{}.heuristicThreshold); // الهيوريستك بالحد الافتراضي
    m_heuristic = heuristic.get();                    // [Pointers] ناخد pointer عادي قبل ما نسلم الملكية
    m_detectors.push_back(move(heuristic));      // move = ننقل الملكية للستة (مش نسخ)
    m_detectors.push_back(make_unique<FileTypeDetector>(m_database));   // فحص نوع الملف
    m_detectors.push_back(make_unique<MetadataDetector>(m_database));   // فحص الخصائص
}                                                     // آخر الفانكشن (الـ unique_ptr هتمسح الـ objects لوحدها في الآخر = RAII)

void DetectionEngine::applyOptions(const DetectionOptions& options, uintmax_t maxReadBytes) { // نطبق الإعدادات
    m_analyzer.setMaxReadBytes(maxReadBytes);         // حد القراية لكل ملف
    for (auto& detector : m_detectors) {              // نلف على كل detector
        switch (detector->type()) {                   // [Polymorphism] type() بترجع نوع الابن الحقيقي
        case DetectionType::HashMatch: detector->setEnabled(options.enableHash); break;      // الهاش
        case DetectionType::Signature: detector->setEnabled(options.enableSignature); break; // السيجنتشر
        case DetectionType::Heuristic: detector->setEnabled(options.enableHeuristic); break; // الهيوريستك
        case DetectionType::FileType:  detector->setEnabled(options.enableFileType); break;  // نوع الملف
        case DetectionType::Metadata:  detector->setEnabled(options.enableMetadata); break;  // الخصائص
        }                                             // آخر الـ switch
    }                                                 // آخر اللوب
    if (m_heuristic) m_heuristic->setThreshold(options.heuristicThreshold); // [Pointers] نغير حد السكور
}                                                     // آخر الفانكشن

DetectionEngine::FileVerdict DetectionEngine::analyzeFile(const filesystem::path& path) const { // نحلل ملف
    FileVerdict verdict;                              // النتيجة
    AnalysisContext context;                          // الـ context
    verdict.readOk = m_analyzer.analyze(path, context); // نقرا ونحسب الهاش والنوع والـ entropy
    verdict.metadata = context.metadata;              // ننسخ المعلومات
    if (!verdict.readOk) return verdict;              // مقدرناش نقراه = مفيش كشف
    verdict.threats = runDetectors(context);          // نشغل الـ detectors
    return verdict;                                   // نرجع النتيجة
}                                                     // آخر الفانكشن

vector<ThreatInfo> DetectionEngine::runDetectors(const AnalysisContext& context) const { // نشغل كل الـ detectors
    vector<ThreatInfo> findings;                 // النتايج
    for (const auto& detector : m_detectors) {        // نلف عليهم
        if (!detector->isEnabled()) continue;         // اليوزر طافيه من الإعدادات
        detector->detect(context, findings);          // [OOP: Polymorphism] virtual call: كل detector بيشتغل بطريقته
    }                                                 // آخر اللوب
    return findings;                                  // نرجع كل التهديدات
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Scanner/FileManager.cpp
// ============================================================================
// ============================================================================
// FileManager.cpp
// [Malware Detection Core - Scanner] تنفيذ تجميع الملفات
// ============================================================================


#include <cstdlib>                                    // getenv و free
#include <set>                                        // set لمنع التكرار
#include <system_error>                               // error_code

// [Alias] الاختصار fs متعرّف فوق خلاص، فمش هنكرره تاني في نفس الملف الواحد

namespace mds::core {                                 // namespace الـ Core

namespace {                                           // حاجات داخلية
// [OS] [Functions] بنقرا environment variable كمسار (النسخة العريضة في ويندوز عشان أسماء اليوزر العربي)
fs::path envPath(const char* name) {                  // [Pointers] name = اسم المتغير
#ifdef _WIN32                                         // ويندوز
    wstring wideName(name, name + char_traits<char>::length(name)); // نحول الاسم لنص عريض
    wchar_t* value = nullptr;                         // [Pointers] ويندوز هيحجز ذاكرة ويحط عنوانها هنا
    size_t length = 0;                                // الطول
    if (_wdupenv_s(&value, &length, wideName.c_str()) != 0 || value == nullptr) return {}; // [OS] لو فشل نرجع مسار فاضي
    fs::path result(value);                           // نعمل مسار من القيمة
    free(value);                                 // [Memory] لازم نحرر الذاكرة اللي _wdupenv_s حجزتها
    return result;                                    // نرجع المسار
#else                                                 // لينكس
    const char* value = getenv(name);            // [OS] نقرا المتغير
    return value ? fs::path(value) : fs::path();      // لو موجود نرجعه، لو لأ مسار فاضي
#endif                                                // آخر الشرط
}                                                     // آخر الفانكشن

void addIfExists(vector<fs::path>& list, const fs::path& path) { // نضيف المسار لو موجود بس
    error_code ec;                               // للخطأ
    if (!path.empty() && fs::exists(path, ec)) list.push_back(path); // الفولدرات اللي مش موجودة نتجاهلها
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ============================================================================
// [Constructor]
// ============================================================================
FileManager::FileManager(const common::ScanOptions& options) : m_options(options) {} // نحفظ الإعدادات

// ============================================================================
// [Functions] + [OS]
// ============================================================================

fs::path FileManager::userHomeDirectory() {           // فولدر اليوزر
#ifdef _WIN32                                         // ويندوز
    return envPath("USERPROFILE");                    // C:\Users\<الاسم>
#else                                                 // لينكس
    return envPath("HOME");                           // /home/<الاسم>
#endif                                                // آخر الشرط
}                                                     // آخر الفانكشن

vector<fs::path> FileManager::quickScanLocations() { // أماكن الفحص السريع
    vector<fs::path> list;                       // اللستة
    fs::path home = userHomeDirectory();              // فولدر اليوزر
    addIfExists(list, home / "Downloads");            // أكتر مكان بييجي منه الفيروسات
    addIfExists(list, home / "Desktop");              // سطح المكتب
    addIfExists(list, home / "Documents");            // المستندات
#ifdef _WIN32                                         // ويندوز
    addIfExists(list, envPath("TEMP"));               // فولدر Temp بتاع اليوزر
    addIfExists(list, envPath("APPDATA") / "Microsoft" / "Windows" / "Start Menu" / "Programs" / "Startup"); // البرامج اللي بتشتغل مع الويندوز
#else                                                 // لينكس
    addIfExists(list, "/tmp");                        // الـ temp بتاع لينكس
#endif                                                // آخر الشرط
    return list;                                      // نرجع اللستة
}                                                     // آخر الفانكشن

vector<fs::path> FileManager::fullScanLocations() { // أماكن الفحص الكامل
    vector<fs::path> list;                       // اللستة
    addIfExists(list, userHomeDirectory());           // فولدر اليوزر كله (آمن وسرعته معقولة)
    return list;                                      // نرجعها
}                                                     // آخر الفانكشن

bool FileManager::shouldInclude(const fs::path& file) const { // الملف هيتفحص؟
    string ext = common::str::toLower(common::fileutil::toUtf8(file.extension())); // الامتداد بحروف صغيرة
    if (m_options.excludedExtensions.count(ext)) return false; // في لستة الاستثناءات = لأ
    if (m_options.skipLargeFiles) {                   // لو اليوزر عايز يتجاهل الكبير
        error_code ec;                           // للخطأ
        auto size = fs::file_size(file, ec);          // الحجم
        if (ec || size > m_options.maxFileSizeBytes) return false; // أكبر من الحد أو مقدرناش نعرف = لأ
    }                                                 // آخر الشرط
    return true;                                      // غير كده يتفحص
}                                                     // آخر الفانكشن

vector<fs::path> FileManager::collectFiles(const vector<fs::path>& roots,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                                const atomic<bool>* stopFlag) const { // نجمع الملفات
    vector<fs::path> files;                      // النتيجة
    set<fs::path> seen;                          // عشان مانفحصش نفس الملف مرتين
    auto addFile = [&](const fs::path& p) {           // lambda بتضيف ملف (& = بتشوف المتغيرات اللي بره)
        if (shouldInclude(p) && seen.insert(p).second) files.push_back(p); // لو مسموح ومش متكرر نضيفه
    };                                                // آخر الـ lambda

    for (const auto& root : roots) {                  // نلف على كل مكان
        error_code ec;                           // للخطأ
        if (fs::is_regular_file(root, ec)) { addFile(root); continue; } // اليوزر اختار ملف واحد
        if (!fs::is_directory(root, ec)) continue;    // مسار مش موجود = نعدي

        auto options = fs::directory_options::skip_permission_denied; // متوقفش لو فولدر ممنوع
        if (m_options.recursive) {                    // لو هندخل جوه الفولدرات الفرعية
            fs::recursive_directory_iterator it(root, options, ec), end; // [OS] iterator بيمشي في الشجرة كلها
            while (!ec && it != end) {                // طول ما مفيش خطأ ولسه مخلصناش
                if (stopFlag && stopFlag->load()) return files; // [Pointers] اليوزر داس Stop
                error_code entryEc;              // خطأ العنصر الحالي
                if (it->is_symlink(entryEc)) {        // shortcut/link: عمرنا ما ندخله (ممكن يعمل لوب)
                    if (it->is_directory(entryEc)) it.disable_recursion_pending(); // لو فولدر منخشش جواه
                } else if (it->is_regular_file(entryEc)) { // ملف عادي
                    addFile(it->path());              // نضيفه
                }                                     // آخر الشرط
                it.increment(ec);                     // نروح للي بعده من غير exceptions
                if (ec) { ec.clear(); it.pop(ec); if (ec) break; } // لو فولدر مش بيتقري نطلع منه لفوق
            }                                         // آخر اللوب
        } else {                                      // فولدر واحد بس من غير فرعي
            for (fs::directory_iterator it(root, options, ec), end; !ec && it != end; it.increment(ec)) { // نلف على الفولدر
                error_code entryEc;              // للخطأ
                if (it->is_regular_file(entryEc)) addFile(it->path()); // الملفات بس
            }                                         // آخر اللوب
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
    return files;                                     // نرجع اللستة
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Scanner/MalwareScanner.cpp
// ============================================================================
// ============================================================================
// MalwareScanner.cpp
// [Malware Detection Core - Scanner] تنفيذ جلسة الفحص
// ============================================================================


namespace mds::core {                                 // namespace الـ Core

using namespace mds::common;                          // اختصار

// ============================================================================
// [Constructor]
// ============================================================================
MalwareScanner::MalwareScanner(DetectionEngine& engine) : m_engine(engine) {} // الـ reference لازم يتحط في الـ initializer list

// ============================================================================
// [Functions]
// ============================================================================

void MalwareScanner::applySettings(const AppSettings& settings) { // نطبق الإعدادات
    m_fileManager.setOptions(settings.scan);          // قواعد المشي على الملفات
    m_engine.applyOptions(settings.detection, settings.scan.maxFileSizeBytes); // قواعد الكشف
}                                                     // آخر الفانكشن

vector<filesystem::path> MalwareScanner::resolveTargets(const ScanRequest& request) const { // نحدد الأماكن
    switch (request.type) {                           // حسب نوع الفحص
    case ScanType::Quick: return FileManager::quickScanLocations();  // سريع
    case ScanType::Full:  return FileManager::fullScanLocations();   // كامل
    case ScanType::Custom: return request.customTargets;             // مخصص: اللي اليوزر اختاره
    }                                                 // آخر الـ switch
    return {};                                        // احتياطي
}                                                     // آخر الفانكشن

ScanResult MalwareScanner::scan(const ScanRequest& request, IScanObserver* observer) { // الفحص
    m_stopRequested = false;                          // جلسة جديدة
    m_running = true;                                 // بدأنا
    ScanResult result(request.type);                  // [Constructor] التايمر بيبدأ هنا

    auto files = m_fileManager.collectFiles(resolveTargets(request), &m_stopRequested); // المرحلة 1: نجمع الملفات
    if (observer) observer->onScanStarted(files.size()); // [Polymorphism] نبلغ الـ GUI بالعدد

    for (size_t i = 0; i < files.size(); ++i) {  // المرحلة 2: نحلل ملف ملف
        if (m_stopRequested) break;                   // لو اليوزر داس Stop نقف هنا
        auto verdict = m_engine.analyzeFile(files[i]); // نحلل الملف
        if (!verdict.readOk) {                        // لو مقدرناش نقراه
            result.incrementErrors();                 // ملف مقفول أو ممنوع
        } else {                                      // اتقرا تمام
            result.incrementFilesScanned();           // نعده
            for (const auto& threat : verdict.threats) { // لكل تهديد
                result.addThreat(threat);             // نحفظه
                if (observer) observer->onThreatFound(threat); // ونبلغ الـ GUI فوراً
            }                                         // آخر اللوب
        }                                             // آخر الشرط
        if (observer) observer->onFileScanned(fileutil::toUtf8(files[i]), i + 1, files.size()); // تحديث الـ progress
    }                                                 // آخر اللوب

    result.finish(m_stopRequested.load());            // نوقف التايمر ونحدد الحالة
    m_running = false;                                // خلصنا
    if (observer) observer->onScanFinished(result);   // نبعت النتيجة النهائية
    return result;                                    // ونرجعها
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Scanner/SafeSampleGenerator.cpp
// ============================================================================
// ============================================================================
// SafeSampleGenerator.cpp
// [Malware Detection Core - Scanner]
// الكلمات العلامة بنفكها من HEX وقت التشغيل، عشان ملف البرنامج نفسه
// ميبقاش فيه الكلمات دي مكتوبة (غير كده لو فحصنا فولدر البرنامج هيكتشف نفسه)
// ============================================================================


#include <cstdint>                                    // uint8_t
#include <random>                                     // مولد أرقام عشوائية

namespace mds::core {                                 // namespace الـ Core

namespace {                                           // حاجات داخلية
string fromHex(const char* hex) {                // [Functions] نص hex -> نص عادي
    auto bytes = ThreatDatabase::parseHex(hex);       // نحول لبايتس
    return string(bytes.begin(), bytes.end());   // ونرجعها نص
}                                                     // آخر الفانكشن

vector<uint8_t> fakePeBytes(size_t size, bool randomBody) { // [Functions] "برنامج" مزيف مش بيشتغل
    vector<uint8_t> data(size, 0);          // كله أصفار
    data[0] = 'M'; data[1] = 'Z';                     // أول حرفين بس زي برامج ويندوز
    if (randomBody) {                                 // لو عايزين entropy عالية
        mt19937 rng(12345);                      // مولد عشوائي ببذرة ثابتة = نفس النتيجة كل مرة
        uniform_int_distribution<int> dist(0, 255); // أرقام من 0 لـ 255
        for (size_t i = 2; i < size; ++i) data[i] = static_cast<uint8_t>(dist(rng)); // نملا الباقي عشوائي
    }                                                 // آخر الشرط
    return data;                                      // ده مش برنامج حقيقي خالص
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ============================================================================
// [Functions]
// ============================================================================

string SafeSampleGenerator::hashSampleContent() { // النص اللي هاشه في الداتابيز
    return "MDS hash test sample - harmless file used to demonstrate hash-based detection.\n"; // لازم يفضل زي ما هو حرف بحرف
}                                                     // آخر الفانكشن

vector<SafeSampleGenerator::Sample> SafeSampleGenerator::generate(const filesystem::path& folder) { // نعمل العينات
    namespace fu = mds::common::fileutil;             // اسم مختصر
    vector<Sample> created;                      // اللي اتعمل
    auto add = [&](const string& name, const string& expected, bool ok) { // lambda بتسجل العينة
        if (ok) created.push_back({name, expected});  // لو الكتابة نجحت بس
    };                                                // آخر الـ lambda

    add("hash_match_sample.txt", "Hash Match - Critical",                                   // 1) عينة الهاش
        fu::writeTextFile(folder / "hash_match_sample.txt", hashSampleContent()));           // نكتب النص المعروف

    add("signature_sample.txt", "Signature - High",                                         // 2) عينة السيجنتشر
        fu::writeTextFile(folder / "signature_sample.txt",                                   // نكتب ملف نص
                          "Demo file.\n" + fromHex("4D44532D534146452D544553542D5349474E41545552452D37463341") + "\n")); // فيه كلمة العلامة

    string heuristicText = "Harmless text that only mentions API names:\n";             // 3) عينة الهيوريستك
    heuristicText += fromHex("43726561746552656D6F7465546872656164") + "\n";   // اسم API الـ remote thread
    heuristicText += fromHex("577269746550726F636573734D656D6F7279") + "\n";   // اسم API الكتابة في الذاكرة
    heuristicText += fromHex("5669727475616C416C6C6F634578") + "\n";           // اسم API حجز الذاكرة
    heuristicText += fromHex("4765744173796E634B65795374617465") + "\n";       // اسم API الكيبورد
    add("heuristic_sample.txt", "Heuristic - High (score 85)",                              // السكور هيبقى 25+25+15+20 = 85
        fu::writeTextFile(folder / "heuristic_sample.txt", heuristicText));                  // نكتبه

    add("disguised_document.pdf", "File Type - High (PE content in .pdf)",                  // 4) برنامج متنكر في PDF
        fu::writeFileBytes(folder / "disguised_document.pdf", fakePeBytes(2048, false)));    // بيبدأ بـ MZ

    add("invoice.pdf.exe", "File Type - Medium (double extension)",                         // 5) امتداد دبل
        fu::writeFileBytes(folder / "invoice.pdf.exe", fakePeBytes(2048, false)));           // اسمه .pdf.exe

    add("fake_program.exe", "File Type - Low (.exe that is only text)",                     // 6) exe مزيف
        fu::writeTextFile(folder / "fake_program.exe", "This is plain text, not a program.\n")); // محتواه نص عادي

    add("screensaver.scr", "Metadata - Medium (.scr executable)",                           // 7) شاشة توقف
        fu::writeFileBytes(folder / "screensaver.scr", fakePeBytes(65536, true)));           // MZ وداتا عشوائية

    add("clean_notes.txt", "Clean - no detection",                                          // 8) ملف نضيف
        fu::writeTextFile(folder / "clean_notes.txt", "Meeting notes: nothing suspicious here.\n")); // مفيش فيه حاجة

    return created;                                   // نرجع اللستة
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Reports/ReportGenerator.cpp
// ============================================================================
// ============================================================================
// ReportGenerator.cpp
// [Malware Detection Core - Reports] تنفيذ التقارير
// ============================================================================


#include <sstream>                                    // ostringstream لبناء النص

namespace mds::core {                                 // namespace الـ Core

using namespace mds::common;                          // اختصار

// ============================================================================
// [Functions] تقرير النص
// ============================================================================
string ReportGenerator::toText(const ScanResult& r) { // تقرير نص عادي
    ostringstream out;                           // stream بنكتب فيه
    out << "==============================================\n";                                   // خط فاصل
    out << " MALWARE DETECTION SYSTEM - SCAN REPORT\n";                                         // العنوان
    out << "==============================================\n";                                   // خط فاصل
    out << "Scan ID        : " << r.id() << "\n";                                               // الـ ID
    out << "Scan type      : " << toString(r.type()) << "\n";                                   // النوع
    out << "Status         : " << r.status() << "\n";                                           // الحالة
    out << "Started        : " << str::formatTime(r.startTime()) << "\n";                       // البداية
    out << "Finished       : " << str::formatTime(r.endTime()) << "\n";                         // النهاية
    out << "Duration       : " << str::formatDuration(r.durationSeconds()) << "\n";             // المدة
    out << "Files scanned  : " << r.filesScanned() << "\n";                                     // عدد الملفات
    out << "Unreadable     : " << r.errorCount() << "\n";                                       // اللي مقدرناش نقراه
    out << "Threats found  : " << r.threatCount() << " in " << r.infectedFileCount() << " file(s)\n"; // التهديدات
    out << "Highest risk   : " << toString(r.highestSeverity()) << "\n\n";                      // أخطر حاجة
    int index = 1;                                    // رقم التهديد
    for (const auto& t : r.threats()) {               // بلوك لكل تهديد
        out << "[" << index++ << "] " << t.threatName << "  (" << toString(t.severity) << ")\n"; // الاسم والخطورة
        out << "    File      : " << t.filePath << "\n";                    // الملف
        out << "    Technique : " << toString(t.detectionType) << "\n";     // التقنية
        out << "    Time      : " << str::formatTime(t.detectedAt) << "\n"; // الوقت
        out << "    Details   : " << t.details << "\n\n";                   // الشرح
    }                                                 // آخر اللوب
    if (r.threatCount() == 0) out << "No threats were detected.\n"; // لو مفيش تهديدات
    return out.str();                                 // نرجع النص كله
}                                                     // آخر الفانكشن

// ============================================================================
// [Functions] تقرير الـ CSV
// ============================================================================
string ReportGenerator::csvEscape(const string& field) { // نأمن خانة CSV
    if (field.find_first_of(",\"\n") == string::npos) return field; // مفيش حاجة خطيرة = زي ما هي
    string out = "\"";                           // نفتح علامة تنصيص
    for (char c : field) out += (c == '"') ? string("\"\"") : string(1, c); // علامة التنصيص جوه تتكتب مرتين
    return out + "\"";                                // نقفل علامة التنصيص
}                                                     // آخر الفانكشن

string ReportGenerator::toCsv(const ScanResult& r) { // تقرير CSV
    ostringstream out;                           // الـ stream
    out << "ScanId,ScanType,ThreatName,Severity,DetectionType,FilePath,DetectedAt,Details\n"; // صف العناوين
    for (const auto& t : r.threats()) {               // صف لكل تهديد
        out << csvEscape(r.id()) << ',' << csvEscape(toString(r.type())) << ','              // الـ ID والنوع
            << csvEscape(t.threatName) << ',' << csvEscape(toString(t.severity)) << ','      // الاسم والخطورة
            << csvEscape(toString(t.detectionType)) << ',' << csvEscape(t.filePath) << ','   // التقنية والملف
            << csvEscape(str::formatTime(t.detectedAt)) << ',' << csvEscape(t.details) << '\n'; // الوقت والشرح
    }                                                 // آخر اللوب
    return out.str();                                 // النص
}                                                     // آخر الفانكشن

// ============================================================================
// [Functions] تقرير الـ HTML (بثيم أبيض modern)
// ============================================================================
string ReportGenerator::htmlEscape(const string& text) { // نأمن النص للـ HTML
    string out;                                  // النتيجة
    for (char c : text) {                             // حرف حرف
        switch (c) {                                  // الحروف الخاصة
        case '&': out += "&amp;"; break;              // &
        case '<': out += "&lt;"; break;               // <
        case '>': out += "&gt;"; break;               // >
        case '"': out += "&quot;"; break;             // "
        default: out += c;                            // الباقي زي ما هو
        }                                             // آخر الـ switch
    }                                                 // آخر اللوب
    return out;                                       // النص الآمن
}                                                     // آخر الفانكشن

string ReportGenerator::toHtml(const ScanResult& r) { // تقرير HTML
    ostringstream out;                           // الـ stream
    out << "<!DOCTYPE html><html><head><meta charset='utf-8'><title>Scan Report " << htmlEscape(r.id()) // بداية الصفحة والعنوان
        << "</title><style>body{font-family:Segoe UI,Arial,sans-serif;background:#F5F7FB;color:#0F172A;padding:32px}"        // خلفية فاتحة وخط غامق
           "h1{color:#2563EB;margin-bottom:8px}table{border-collapse:collapse;width:100%;margin-top:18px;background:#fff;"    // العنوان أزرق والجدول أبيض
           "border-radius:12px;overflow:hidden;box-shadow:0 1px 3px rgba(15,23,42,.08)}"                                     // حواف دايرية وظل خفيف
           "th,td{border-bottom:1px solid #E6EAF2;padding:10px;text-align:left;font-size:13px}"                              // خلايا الجدول
           "th{background:#F1F5F9;color:#475569}.Critical{color:#E11D48}.High{color:#EA580C}.Medium{color:#CA8A04}"          // ألوان الخطورة
           ".Low{color:#16A34A}.card{background:#fff;border:1px solid #E6EAF2;padding:12px 18px;border-radius:12px;"         // كروت الملخص
           "display:inline-block;margin:4px}"                                                                                 // جنب بعض
           "</style></head><body>";                                                                                           // آخر الـ head
    out << "<h1>Malware Detection System &mdash; Scan Report</h1>";                            // العنوان
    out << "<div class='card'>Scan: <b>" << htmlEscape(toString(r.type())) << "</b></div>";   // كارت النوع
    out << "<div class='card'>Status: <b>" << htmlEscape(r.status()) << "</b></div>";         // كارت الحالة
    out << "<div class='card'>Files: <b>" << r.filesScanned() << "</b></div>";                // كارت الملفات
    out << "<div class='card'>Threats: <b>" << r.threatCount() << "</b></div>";               // كارت التهديدات
    out << "<div class='card'>Duration: <b>" << str::formatDuration(r.durationSeconds()) << "</b></div>"; // كارت المدة
    out << "<p>ID " << htmlEscape(r.id()) << " &middot; " << str::formatTime(r.startTime()) << "</p>";   // الـ ID والوقت
    out << "<table><tr><th>#</th><th>Threat</th><th>Severity</th><th>Technique</th><th>File</th><th>Details</th></tr>"; // عناوين الجدول
    int i = 1;                                        // الرقم
    for (const auto& t : r.threats()) {               // صف لكل تهديد
        string sev = toString(t.severity);       // اسم الخطورة (وهو كمان اسم الـ CSS class)
        out << "<tr><td>" << i++ << "</td><td>" << htmlEscape(t.threatName) << "</td><td class='" << sev << "'>" // الرقم والاسم
            << sev << "</td><td>" << htmlEscape(toString(t.detectionType)) << "</td><td>" << htmlEscape(t.filePath) // الخطورة والتقنية والملف
            << "</td><td>" << htmlEscape(t.details) << "</td></tr>";                                              // الشرح
    }                                                 // آخر اللوب
    if (r.threatCount() == 0) out << "<tr><td colspan='6'>No threats were detected.</td></tr>"; // لو مفيش
    out << "</table></body></html>";                  // آخر الصفحة
    return out.str();                                 // نرجع الـ HTML
}                                                     // آخر الفانكشن

// ============================================================================
// [Functions] الاختيار والتصدير
// ============================================================================
string ReportGenerator::generate(const ScanResult& result, ReportFormat format) { // نختار الشكل
    switch (format) {                                 // حسب الشكل
    case ReportFormat::Csv:  return toCsv(result);    // CSV
    case ReportFormat::Html: return toHtml(result);   // HTML
    case ReportFormat::Text: break;                   // نص: يكمل تحت
    }                                                 // آخر الـ switch
    return toText(result);                            // نص عادي
}                                                     // آخر الفانكشن

ReportFormat ReportGenerator::formatFromExtension(const filesystem::path& path) { // من الامتداد للشكل
    string ext = str::toLower(fileutil::toUtf8(path.extension())); // الامتداد (آمن مع العربي في ويندوز)
    if (ext == ".csv") return ReportFormat::Csv;      // csv
    if (ext == ".html" || ext == ".htm") return ReportFormat::Html; // html
    return ReportFormat::Text;                        // أي حاجة تانية نص
}                                                     // آخر الفانكشن

bool ReportGenerator::exportToFile(const ScanResult& result, const filesystem::path& path,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                   ReportFormat format) {     // نكتب التقرير
    return fileutil::writeTextFile(path, generate(result, format)); // نولد النص ونكتبه بالفانكشن المشتركة
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] Core/Reports/ScanHistory.cpp
// ============================================================================
// ============================================================================
// ScanHistory.cpp
// [Malware Detection Core - Reports] تنفيذ الـ history
// ============================================================================


#include <fstream>                                    // الملفات
#include <sstream>                                    // streams

namespace mds::core {                                 // namespace الـ Core

using namespace mds::common;                          // اختصار

// ============================================================================
// [Constructor]
// ============================================================================
ScanHistory::ScanHistory(filesystem::path storageFile) : m_file(move(storageFile)) {} // move = ننقل المسار بدل ما ننسخه

// ============================================================================
// [Functions]
// ============================================================================

void ScanHistory::add(const ScanResult& result) {     // نضيف نتيجة
    {                                                 // block عشان القفل يتفك في آخره
        lock_guard<mutex> lock(m_mutex);    // [RAII] بيقفل دلوقتي وبيفك لوحده في آخر الـ block
        m_results.push_back(result);                  // نضيف
        if (m_results.size() > kMaxEntries) m_results.erase(m_results.begin()); // لو زاد نمسح الأقدم
    }                                                 // القفل اتفك هنا قبل الحفظ
    save();                                           // نحفظ
}                                                     // آخر الفانكشن

vector<ScanResult> ScanHistory::all() const {    // كل النتايج
    lock_guard<mutex> lock(m_mutex);        // نقفل
    return vector<ScanResult>(m_results.rbegin(), m_results.rend()); // نسخة معكوسة = الأحدث الأول
}                                                     // آخر الفانكشن

optional<ScanResult> ScanHistory::findById(const string& id) const { // ندور بالـ ID
    lock_guard<mutex> lock(m_mutex);        // نقفل
    for (const auto& r : m_results) if (r.id() == id) return r; // نرجع نسخة وهو مقفول
    return nullopt;                              // مش موجود
}                                                     // آخر الفانكشن

size_t ScanHistory::size() const {               // العدد
    lock_guard<mutex> lock(m_mutex);        // نقفل
    return m_results.size();                          // نرجع الحجم
}                                                     // آخر الفانكشن

void ScanHistory::clear() {                           // نمسح الكل
    { lock_guard<mutex> lock(m_mutex); m_results.clear(); } // نقفل ونمسح ونفك
    save();                                           // نحفظ الملف فاضي
}                                                     // آخر الفانكشن

size_t ScanHistory::totalFilesScanned() const {  // مجموع الملفات
    lock_guard<mutex> lock(m_mutex);        // نقفل
    size_t total = 0;                            // المجموع
    for (const auto& r : m_results) total += r.filesScanned(); // نجمع
    return total;                                     // نرجع
}                                                     // آخر الفانكشن

size_t ScanHistory::totalThreats() const {       // مجموع التهديدات
    lock_guard<mutex> lock(m_mutex);        // نقفل
    size_t total = 0;                            // المجموع
    for (const auto& r : m_results) total += r.threatCount(); // نجمع
    return total;                                     // نرجع
}                                                     // آخر الفانكشن

bool ScanHistory::save() const {                      // نحفظ في الملف
    if (m_file.empty()) return false;                 // مفيش ملف = في الذاكرة بس
    lock_guard<mutex> lock(m_mutex);        // نقفل
    error_code ec;                               // للخطأ
    if (m_file.has_parent_path()) filesystem::create_directories(m_file.parent_path(), ec); // نعمل الفولدر
    ofstream out(m_file, ios::trunc);       // نفتح ونمسح القديم
    if (!out) return false;                           // فشل
    auto e = [](const string& s) { return str::escapeField(s); }; // lambda باسم قصير للـ escape
    for (const auto& r : m_results) {                 // لكل فحص
        out << "SCAN\t" << e(r.id()) << '\t' << e(toString(r.type())) << '\t'                 // سطر SCAN: الـ ID والنوع
            << str::formatTime(r.startTime()) << '\t' << str::formatTime(r.endTime()) << '\t' // البداية والنهاية
            << r.filesScanned() << '\t' << r.errorCount() << '\t' << e(r.status()) << '\n';   // العدادات والحالة
        for (const auto& t : r.threats()) {           // لكل تهديد فيه
            out << "THREAT\t" << e(t.threatName) << '\t' << e(t.filePath) << '\t'             // سطر THREAT: الاسم والملف
                << e(toString(t.detectionType)) << '\t' << e(toString(t.severity)) << '\t'    // التقنية والخطورة
                << str::formatTime(t.detectedAt) << '\t' << e(t.details) << '\n';             // الوقت والشرح
        }                                             // آخر اللوب
    }                                                 // آخر اللوب
    return static_cast<bool>(out);                    // نجحنا؟
}                                                     // آخر الفانكشن

bool ScanHistory::load() {                            // نقرا من الملف
    if (m_file.empty()) return false;                 // مفيش ملف
    ifstream in(m_file);                         // نفتح
    if (!in) return false;                            // أول مرة يشتغل البرنامج: مفيش ملف لسه
    vector<ScanResult> loaded;                   // اللي هنقراه
    string line;                                 // السطر
    while (getline(in, line)) {                  // سطر سطر
        if (!line.empty() && line.back() == '\r') line.pop_back(); // نشيل \r لو الملف بنظام ويندوز
        auto f = str::split(line, '\t');              // نقسم على tab
        for (auto& field : f) field = str::unescapeField(field); // نرجع النصوص الأصلية
        if (f.size() == 8 && f[0] == "SCAN") {        // سطر فحص جديد
            ScanResult r;                             // [Constructor] نتيجة فاضية
            try {                                     // الأرقام ممكن تبقى بايظة
                r.restore(f[1], scanTypeFromString(f[2]), str::parseTime(f[3]), str::parseTime(f[4]), // نرجع البيانات
                          stoul(f[5]), stoul(f[6]), f[7]);                                   // العدادات والحالة
            } catch (...) { continue; }               // سطر بايظ = نعديه
            loaded.push_back(r);                      // نضيفه
        } else if (f.size() == 7 && f[0] == "THREAT" && !loaded.empty()) { // سطر تهديد
            ThreatInfo t;                             // تبع آخر SCAN
            t.threatName = f[1];                      // الاسم
            t.filePath = f[2];                        // الملف
            t.detectionType = detectionTypeFromString(f[3]); // التقنية
            t.severity = severityFromString(f[4]);    // الخطورة
            t.detectedAt = str::parseTime(f[5]);      // الوقت
            t.details = f[6];                         // الشرح
            loaded.back().addThreat(t);               // نضيفه لآخر فحص
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
    lock_guard<mutex> lock(m_mutex);        // نقفل
    m_results = move(loaded);                    // ننقل النتايج من غير نسخ
    return true;                                      // نجحنا
}                                                     // آخر الفانكشن

} // namespace mds::core                              // آخر الـ namespace

// ############################################################################
// ##  القسم التالت: OperatingSystem - موديول نظام التشغيل                  ##
// ##  Interfaces الأول، وبعدين المحاكاة والمراقب الحقيقي                   ##
// ############################################################################

// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/Interfaces/OSTypes.h
// ============================================================================
// ============================================================================
// OSTypes.h
// [OS Module] الأنواع (structs و enums) المشتركة بين interfaces موديول الـ OS
// فرق مهم موجود في الموديول كله:
//   * "Real"      = داتا حقيقية جاية من الـ OS APIs
//                   (RealProcessInfo, SystemSnapshot, FileSystemEntry)
//   * "Simulated" = نماذج تعليمية (PCB, scheduling, memory blocks)
//                   ومش بتمثل الـ scheduler أو الذاكرة الحقيقية بتاعة ويندوز
// ============================================================================

#include <cstdint>                                    // uint32_t و uint64_t
#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::os {                                   // namespace موديول الـ OS

// ############################################################################
// ##  [OS - REAL] داتا حقيقية من نظام التشغيل                               ##
// ############################################################################
struct RealProcessInfo {                              // process واحدة شغالة فعلاً
    uint32_t pid = 0;                            // رقم الـ process الحقيقي
    uint32_t parentPid = 0;                      // رقم الـ process الأب
    string name;                                 // اسم البرنامج
    uint32_t threadCount = 0;                    // عدد الـ threads
    uint64_t workingSetBytes = 0;                // الذاكرة الفعلية اللي واخدها (0 لو مفيش صلاحية)
};                                                    // آخر الـ struct

struct SystemSnapshot {                               // حالة الجهاز كله في لحظة
    double cpuUsagePercent = 0.0;                     // استهلاك المعالج 0..100 (فرق بين قراءتين)
    uint64_t totalMemoryBytes = 0;               // الرامات الكلية
    uint64_t usedMemoryBytes = 0;                // الرامات المستخدمة
    double memoryUsagePercent = 0.0;                  // نسبة الرامات
    uint32_t processCount = 0;                   // عدد الـ processes
    uint32_t logicalCpuCount = 0;                // عدد الأنوية المنطقية
    string platformName;                         // اسم النظام "Windows (Win32 API)"
    bool isRealData = false;                          // false لو النظام مش مدعوم
};                                                    // آخر الـ struct

struct FileSystemEntry {                              // معلومات حقيقية عن ملف أو فولدر
    string path;                                 // المسار
    bool exists = false;                              // موجود؟
    bool isDirectory = false;                         // فولدر؟
    uint64_t sizeBytes = 0;                      // الحجم
    string lastModified;                         // آخر تعديل
    bool isHidden = false;                            // مستخبي؟
    bool isReadOnly = false;                          // read-only؟
    string permissions;                          // الصلاحيات بشكل "rwxr-xr-x"
};                                                    // آخر الـ struct

// ############################################################################
// ##  [OS - SIMULATED] داتا المحاكاة التعليمية                              ##
// ############################################################################

// [OS: Process Management] الـ 5 حالات المشهورة للـ process
enum class ProcessState { New, Ready, Running, Waiting, Terminated }; // جديدة، جاهزة، شغالة، مستنية، خلصت

string toString(ProcessState state);             // [Functions] الحالة -> نص

struct ProcessControlBlock {                          // [OS: PCB] بطاقة الـ process في المحاكاة
    int pid = 0;                                      // رقم محاكاة (مش PID ويندوز)
    string name;                                 // الاسم
    ProcessState state = ProcessState::New;           // الحالة الحالية
    int priority = 0;                                 // الأولوية (الرقم الأقل = أهم)
    int arrivalTime = 0;                              // وقت الوصول
    int burstTime = 0;                                // وقت المعالج الكلي اللي محتاجاه
    int remainingTime = 0;                            // وقت المعالج اللي لسه فاضل
    int programCounter = 0;                           // عداد التعليمات (محاكاة)
    uint64_t memoryRequired = 0;                 // الذاكرة المطلوبة من مدير الذاكرة
    uint64_t memoryBase = 0;                     // عنوان بداية البلوك اللي اتحجز
    bool memoryAllocated = false;                     // اتحجزلها ذاكرة ولا لأ
};                                                    // آخر الـ struct

struct StateTransition {                              // سطر في سجل انتقالات الحالة
    int pid;                                          // رقم الـ process
    string processName;                          // اسمها
    ProcessState from;                                // كانت في حالة إيه
    ProcessState to;                                  // راحت لحالة إيه
    string reason;                               // السبب زي "Scheduler dispatch"
};                                                    // آخر الـ struct

// [OS: CPU Scheduling]
struct SchedulingProcess {                            // صف دخل لمحاكي الجدولة
    string id;                                   // "P1"
    int arrivalTime = 0;                              // وقت الوصول
    int burstTime = 1;                                // وقت التنفيذ
    int priority = 0;                                 // الأولوية (الأقل = أهم)
};                                                    // آخر الـ struct

struct GanttSlice {                                   // عمود واحد في الـ Gantt chart
    string processId;                            // "IDLE" لو المعالج فاضي
    int start = 0;                                    // البداية
    int end = 0;                                      // النهاية
};                                                    // آخر الـ struct

struct ProcessMetrics {                               // صف ناتج من المحاكي
    string id;                                   // الـ ID
    int arrivalTime = 0;                              // AT
    int burstTime = 0;                                // BT
    int priority = 0;                                 // الأولوية
    int completionTime = 0;                           // CT وقت الانتهاء
    int turnaroundTime = 0;                           // TAT = CT - AT
    int waitingTime = 0;                              // WT = TAT - BT
    int responseTime = 0;                             // RT = أول مرة اشتغلت - AT
};                                                    // آخر الـ struct

struct ScheduleResult {                               // نتيجة الجدولة كاملة
    string algorithm;                            // اسم الخوارزمية "Round Robin (q=2)"
    vector<GanttSlice> gantt;                    // الـ Gantt chart
    vector<ProcessMetrics> metrics;              // الأرقام لكل process
    double averageWaitingTime = 0.0;                  // متوسط الانتظار
    double averageTurnaroundTime = 0.0;               // متوسط الـ turnaround
    double averageResponseTime = 0.0;                 // متوسط الـ response
    int totalTime = 0;                                // الوقت الكلي (makespan)
    double cpuUtilization = 0.0;                      // نسبة شغل المعالج
    double throughput = 0.0;                          // عدد الـ processes لكل وحدة وقت
    int contextSwitches = 0;                          // عدد مرات التبديل بين processes
};                                                    // آخر الـ struct

// [OS: Memory Management]
enum class AllocationStrategy { FirstFit, BestFit, WorstFit }; // أول فاضي مناسب، أصغر فاضي مناسب، أكبر فاضي

string toString(AllocationStrategy strategy);    // [Functions] الاستراتيجية -> نص

struct MemoryBlock {                                  // بلوك متصل في الذاكرة المحاكاة
    uint64_t base = 0;                           // عنوان البداية
    uint64_t size = 0;                           // الحجم
    bool free = true;                                 // فاضي؟
    int ownerPid = -1;                                // صاحبه (-1 لو فاضي)
    string ownerName;                            // اسم صاحبه
};                                                    // آخر الـ struct

struct MemoryStatus {                                 // ملخص حالة الذاكرة
    uint64_t totalBytes = 0;                     // الكلي
    uint64_t usedBytes = 0;                      // المستخدم
    uint64_t freeBytes = 0;                      // الفاضي
    uint64_t largestFreeBlock = 0;               // أكبر مكان فاضي متصل
    size_t freeBlockCount = 0;                   // عدد الفراغات (holes)
    double externalFragmentation = 0.0;               // التفتت الخارجي = 1 - أكبر فاضي/الفاضي الكلي (%)
    double usagePercent = 0.0;                        // نسبة الاستخدام
};                                                    // آخر الـ struct

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/Interfaces/OSInterfaces.h
// ============================================================================
// ============================================================================
// OSInterfaces.h
// [OS Module] الـ interfaces المجردة لموديول نظام التشغيل
// الـ GUI بتعتمد على الـ interfaces دي بس (Dependency Inversion)
// فلو ضفنا نظام جديد (لينكس مثلاً) أو خوارزمية جديدة الـ GUI مش هتتغير
//
//   ISystemMonitor   -> داتا حقيقية (Windows API / Linux /proc)
//   IFileSystem      -> معلومات ملفات حقيقية
//   IMemoryManager   -> محاكاة حجز ذاكرة متصلة
//   IProcessManager  -> محاكاة PCB والـ 5 حالات
//   ICPUScheduler    -> محاكاة خوارزميات الجدولة
//   IOSManager       -> facade بيملك ويعرض كل اللي فوق
// ============================================================================


#include <memory>                                     // smart pointers
#include <string>                                     // النصوص
#include <vector>                                     // vector

namespace mds::os {                                   // namespace الـ OS

// ############################################################################
// ##  [OOP: Abstraction + Interfaces] كل كلاس هنا pure virtual بالكامل      ##
// ##  كل interface ليه virtual destructor عشان المسح عن طريق pointer يبقى صح ##
// ############################################################################

// ---------------- [OS - REAL] مراقبة النظام ----------------
class ISystemMonitor {                                // interface
public:                                               // العام
    virtual ~ISystemMonitor() = default;              // [Destructor] virtual
    virtual bool isSupported() const = 0;             // الداتا الحقيقية متاحة على النظام ده؟
    virtual string platformName() const = 0;     // اسم النظام
    virtual SystemSnapshot snapshot() = 0;            // لقطة من الحالة (مش const عشان بتحفظ القراية اللي فاتت للـ CPU)
    virtual vector<RealProcessInfo> processes() = 0; // الـ processes الشغالة
};                                                    // آخر الـ interface

// ---------------- [OS - REAL] نظام الملفات ----------------
class IFileSystem {                                   // interface
public:                                               // العام
    virtual ~IFileSystem() = default;                 // [Destructor] virtual
    virtual FileSystemEntry inspect(const string& utf8Path) const = 0; // معلومات بس، عمره ما بيفتح للكتابة
    virtual vector<FileSystemEntry> listDirectory(const string& utf8Path) const = 0; // محتويات فولدر
};                                                    // آخر الـ interface

// ---------------- [OS - SIMULATED] مدير الذاكرة ----------------
class IMemoryManager {                                // interface
public:                                               // العام
    virtual ~IMemoryManager() = default;              // [Destructor] virtual
    virtual bool allocate(int pid, const string& name, uint64_t size, uint64_t& baseOut) = 0; // يحجز (baseOut by reference = العنوان)
    virtual bool release(int pid) = 0;                // يحرر كل بلوكات الـ pid ده
    virtual MemoryStatus status() const = 0;          // الملخص
    virtual vector<MemoryBlock> blocks() const = 0; // كل البلوكات
    virtual void setStrategy(AllocationStrategy strategy) = 0; // يغير الاستراتيجية
    virtual AllocationStrategy strategy() const = 0;  // الاستراتيجية الحالية
    virtual void reset(uint64_t totalBytes) = 0; // يرجع من الأول
};                                                    // آخر الـ interface

// ---------------- [OS - SIMULATED] مدير الـ processes ----------------
class IProcessManager {                               // interface
public:                                               // العام
    virtual ~IProcessManager() = default;             // [Destructor] virtual
    virtual int createProcess(const string& name, int priority, int burstTime,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                              uint64_t memoryBytes) = 0; // يعمل process ويرجع رقمها أو -1
    virtual bool transition(int pid, ProcessState newState, const string& reason) = 0; // ينقلها لحالة تانية
    virtual bool terminateProcess(int pid) = 0;       // ينهيها
    virtual vector<ProcessControlBlock> processes() const = 0;  // جدول الـ PCBs
    virtual vector<StateTransition> transitionLog() const = 0;  // سجل الانتقالات
    virtual void reset() = 0;                         // يمسح كله
};                                                    // آخر الـ interface

// ---------------- [OS - SIMULATED] خوارزمية جدولة ----------------
class ICPUScheduler {                                 // interface
public:                                               // العام
    virtual ~ICPUScheduler() = default;               // [Destructor] virtual
    virtual string name() const = 0;             // "FCFS"، "Round Robin (q=2)"
    virtual bool isPreemptive() const = 0;            // بتقاطع الـ process الشغالة ولا لأ
    virtual ScheduleResult schedule(const vector<SchedulingProcess>& processes) const = 0; // تشغل المحاكاة
};                                                    // آخر الـ interface

// ---------------- [OS] الـ Facade ----------------
class IOSManager {                                    // interface
public:                                               // العام
    virtual ~IOSManager() = default;                  // [Destructor] virtual
    virtual string platformName() const = 0;     // اسم النظام
    virtual ISystemMonitor& systemMonitor() = 0;      // [References] بيرجع reference للـ interface
    virtual IFileSystem& fileSystem() = 0;            // نظام الملفات
    virtual IMemoryManager& memoryManager() = 0;      // مدير الذاكرة
    virtual IProcessManager& processManager() = 0;    // مدير الـ processes
};                                                    // آخر الـ interface

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/ProcessManagement/ProcessManager.h
// ============================================================================
// ============================================================================
// ProcessManager.h
// [OS Module - Process Management] محاكاة تعليمية (مش processes ويندوز حقيقية)
// بيشيل PCB لكل process وبيطبق الـ 5 حالات المشهورة
// الانتقالات المسموحة بس:
//     New -> Ready                (اتقبلت؛ واتحجزلها ذاكرة)
//     Ready -> Running            (الـ scheduler اختارها)
//     Running -> Ready            (وقتها خلص / اتقاطعت)
//     Running -> Waiting          (طلبت I/O)
//     Waiting -> Ready            (الـ I/O خلص)
//     Running -> Terminated       (خلصت شغلها)
//     New/Ready/Waiting -> Terminated (اليوزر قفلها)
// بيستخدم IMemoryManager للذاكرة، والـ GUI بتعرض جدول الـ PCB والسجل
// ============================================================================


#include <map>                                        // map لجدول الـ processes
#include <mutex>                                      // الحماية

namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [OOP: Inheritance] ProcessManager بيورث من IProcessManager
// ============================================================================
class ProcessManager : public IProcessManager {       // بيورث من الـ interface
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit ProcessManager(IMemoryManager& memory);  // بياخد reference لمدير الذاكرة (مش بيملكه)

    // ---------------- [OOP: Polymorphism] override لفانكشنز الـ interface ----------------
    int createProcess(const string& name, int priority, int burstTime,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                      uint64_t memoryBytes) override;   // نعمل process
    bool transition(int pid, ProcessState newState, const string& reason) override; // ننقلها
    bool terminateProcess(int pid) override;          // ننهيها
    vector<ProcessControlBlock> processes() const override; // الجدول
    vector<StateTransition> transitionLog() const override; // السجل
    void reset() override;                            // نمسح كله

    // ---------------- [Functions] ----------------
    static bool isValidTransition(ProcessState from, ProcessState to); // جدول القواعد اللي فوق

    // بيقدم المحاكاة خطوة: Ready->Running، الشغالة بتتقدم، اللي خلصت بتنتهي
    // ده بيدي الـ GUI عرض حي لـ state machine
    void step(int timeSlice = 2);  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)

private:                                              // المخفي
    bool transitionLocked(int pid, ProcessState newState, const string& reason); // نفس transition بس الـ mutex مقفول قبلها

    IMemoryManager& m_memory;                         // [References + Polymorphism] بنكلم الذاكرة عن طريق الـ interface
    map<int, ProcessControlBlock> m_table;       // جدول الـ processes: pid -> PCB
    vector<StateTransition> m_log;               // تاريخ الانتقالات
    int m_nextPid = 100;                              // أرقام المحاكاة بتبدأ من 100
    int m_clock = 0;                                  // الوقت المحاكي
    mutable mutex m_mutex;                       // الحماية
};                                                    // آخر الكلاس

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/Scheduling/CPUScheduler.h
// ============================================================================
// ============================================================================
// CPUScheduler.h
// [OS Module - CPU Scheduling] Base class لكل خوارزميات الجدولة (محاكاة)
// Design Pattern: Template Method
//   schedule()        = نتأكد من الدخل -> buildTimeline() -> computeMetrics()
//   buildTimeline()   = الجزء الوحيد اللي كل خوارزمية بتكتبه بطريقتها
// الأرقام (waiting, turnaround, response, المتوسطات, utilization) بتتحسب
// مرة واحدة هنا من الـ Gantt chart، فكل الخوارزميات بتتقاس بنفس المعادلات
// ملحوظة: دي محاكاة تعليمية ومش الـ scheduler الحقيقي بتاع ويندوز
// ============================================================================


#include <functional>                                 // function للـ comparator
#include <stdexcept>                                  // invalid_argument

namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [OOP: Inheritance + Abstraction] بيورث من ICPUScheduler وهو نفسه abstract
// ============================================================================
class CPUScheduler : public ICPUScheduler {           // بيورث من الـ interface
public:                                               // العام
    // final = محدش من الأبناء يقدر يغيرها (الخطوات ثابتة)
    ScheduleResult schedule(const vector<SchedulingProcess>& processes) const final;  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)

    static void validate(const vector<SchedulingProcess>& processes); // [Functions] بترمي invalid_argument لو الدخل غلط

protected:                                            // للأبناء بس
    // [OOP: Polymorphism] كل خوارزمية بترجع ترتيب الـ slices (ومعاها IDLE)
    virtual vector<GanttSlice> buildTimeline(const vector<SchedulingProcess>& processes) const = 0;  // [Functions] الإعلان عن الفانكشن (الشرح في الكومنت اللي فوقها)

    // [Functions] مساعد مشترك: محاكاة وحدة بوحدة للخوارزميات الـ preemptive
    // better(a, b, remaining) بترجع true لو a لازم تشتغل قبل b
    using Comparator = function<bool(size_t a, size_t b, const vector<int>& remaining)>;  // نوع فانكشن مقارنة بيتبعت للمحاكاة
    static vector<GanttSlice> simulatePreemptive(const vector<SchedulingProcess>& processes,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                                      const Comparator& better);  // باقي البارامترات بتاعة نفس الفانكشن

    // [Functions] مساعد مشترك: الـ non-preemptive (نختار واحدة ونشغلها لحد ما تخلص)
    static vector<GanttSlice> simulateNonPreemptive(const vector<SchedulingProcess>& processes,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                                         const Comparator& better);  // باقي البارامترات بتاعة نفس الفانكشن

    static void appendSlice(vector<GanttSlice>& gantt, const string& id, int start, int end); // بيضيف ويدمج المتجاورين

private:                                              // المخفي
    static ScheduleResult computeMetrics(const vector<SchedulingProcess>& processes,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                         vector<GanttSlice> gantt, const string& algorithm); // [Functions] الحسابات
};                                                    // آخر الكلاس

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/Scheduling/Schedulers.h
// ============================================================================
// ============================================================================
// Schedulers.h
// [OS Module - CPU Scheduling] الـ 4 خوارزميات الفعلية
// كل واحدة كلاس لوحدها بيورث من CPUScheduler وبيعمل override لـ buildTimeline() بس
// قاعدة التعادل لكل الخوارزميات: الأسبق وصولاً، وبعدين ترتيب الإدخال
// ============================================================================


#include <memory>                                     // unique_ptr للـ factory

namespace mds::os {                                   // namespace الـ OS

// ############################################################################
// ##  [OOP: Inheritance] الخوارزميات كلها بتورث من CPUScheduler             ##
// ############################################################################

// ---------------------------------------------------------------------------
// First-Come, First-Served (non-preemptive): بالترتيب حسب الوصول
// ---------------------------------------------------------------------------
class FCFSScheduler : public CPUScheduler {           // بيورث من CPUScheduler
public:                                               // العام
    string name() const override { return "FCFS"; }       // [Polymorphism] الاسم
    bool isPreemptive() const override { return false; }       // مش بتقاطع
protected:                                            // للأبناء
    vector<GanttSlice> buildTimeline(const vector<SchedulingProcess>& p) const override; // [Polymorphism] طريقتها
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// Shortest Job First. لو preemptive = true تبقى SRTF (أقصر وقت فاضل الأول)
// ---------------------------------------------------------------------------
class SJFScheduler : public CPUScheduler {            // بيورث من CPUScheduler
public:                                               // العام
    explicit SJFScheduler(bool preemptive = false) : m_preemptive(preemptive) {} // [Constructor] بنحدد النوع
    string name() const override { return m_preemptive ? "SJF Preemptive (SRTF)" : "SJF Non-Preemptive"; } // الاسم حسب النوع
    bool isPreemptive() const override { return m_preemptive; } // preemptive؟
protected:                                            // للأبناء
    vector<GanttSlice> buildTimeline(const vector<SchedulingProcess>& p) const override; // طريقتها
private:                                              // المخفي
    bool m_preemptive;                                // النوع
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// Round Robin بـ time quantum ثابت (preemptive)
// ---------------------------------------------------------------------------
class RoundRobinScheduler : public CPUScheduler {     // بيورث من CPUScheduler
public:                                               // العام
    explicit RoundRobinScheduler(int quantum = 2);    // [Constructor] بياخد الـ quantum
    string name() const override { return "Round Robin (q=" + to_string(m_quantum) + ")"; } // الاسم فيه الـ quantum
    bool isPreemptive() const override { return true; } // دايماً بتقاطع
    int quantum() const { return m_quantum; }         // [Getter]
protected:                                            // للأبناء
    vector<GanttSlice> buildTimeline(const vector<SchedulingProcess>& p) const override; // طريقتها
private:                                              // المخفي
    int m_quantum;                                    // الـ quantum
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// Priority (الرقم الأقل = أولوية أعلى)، والـ preemption اختياري
// ---------------------------------------------------------------------------
class PriorityScheduler : public CPUScheduler {       // بيورث من CPUScheduler
public:                                               // العام
    explicit PriorityScheduler(bool preemptive = false) : m_preemptive(preemptive) {} // [Constructor]
    string name() const override { return m_preemptive ? "Priority Preemptive" : "Priority Non-Preemptive"; } // الاسم
    bool isPreemptive() const override { return m_preemptive; } // preemptive؟
protected:                                            // للأبناء
    vector<GanttSlice> buildTimeline(const vector<SchedulingProcess>& p) const override; // طريقتها
private:                                              // المخفي
    bool m_preemptive;                                // النوع
};                                                    // آخر الكلاس

// ############################################################################
// ##  Factory: بيعمل الخوارزمية حسب اختيار الـ GUI (Factory pattern)         ##
// ############################################################################
enum class SchedulingAlgorithm { FCFS, SJF, SRTF, RoundRobin, Priority, PriorityPreemptive }; // الاختيارات

class SchedulerFactory {                              // بداية الكلاس
public:                                               // العام
    static unique_ptr<ICPUScheduler> create(SchedulingAlgorithm algorithm, int quantum = 2); // [Polymorphism] بيرجع pointer للـ interface
    static vector<pair<SchedulingAlgorithm, string>> available(); // اللستة للـ combo box
};                                                    // آخر الكلاس

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/MemoryManagement/MemoryManager.h
// ============================================================================
// ============================================================================
// MemoryManager.h
// [OS Module - Memory Management] محاكاة تعليمية
// محاكاة حجز ذاكرة متصلة: الذاكرة لستة بلوكات، الحجز بيقسم بلوك فاضي
// بيتختار بـ First Fit / Best Fit / Worst Fit، والتحرير بيدمج الفراغات
// اللي جنب بعض (coalescing)، وبيحسب الاستخدام والتفتت الخارجي
// الـ ProcessManager بيحجز لما الـ process تتقبل (New -> Ready) ويحرر لما تخلص
// ============================================================================


#include <list>                                       // list: الإضافة والمسح في النص رخيصين
#include <mutex>                                      // الحماية بين الـ threads

namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [OOP: Inheritance] MemoryManager بيورث من الـ interface وينفذه
// ============================================================================
class MemoryManager : public IMemoryManager {         // بيورث من IMemoryManager
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit MemoryManager(uint64_t totalBytes = 1024ull * 1024 * 1024,     // افتراضياً 1 جيجا محاكاة
                           AllocationStrategy strategy = AllocationStrategy::FirstFit); // وافتراضياً First Fit

    // ---------------- [OOP: Polymorphism] تنفيذ فانكشنز الـ interface (override) ----------------
    bool allocate(int pid, const string& name, uint64_t size, uint64_t& baseOut) override; // حجز
    bool release(int pid) override;                   // تحرير
    MemoryStatus status() const override;             // الملخص
    vector<MemoryBlock> blocks() const override; // البلوكات
    void setStrategy(AllocationStrategy strategy) override; // تغيير الاستراتيجية
    AllocationStrategy strategy() const override;     // الاستراتيجية الحالية
    void reset(uint64_t totalBytes) override;    // من الأول

private:                                              // المخفي
    list<MemoryBlock>::iterator chooseBlock(uint64_t size); // [Functions] قرار الاستراتيجية: أنهي فراغ
    void coalesce();                                  // [Functions] دمج الفراغات اللي جنب بعض

    uint64_t m_total;                            // الحجم الكلي
    AllocationStrategy m_strategy;                    // الاستراتيجية
    list<MemoryBlock> m_blocks;                  // البلوكات بالترتيب
    mutable mutex m_mutex;                       // حماية لما تايمرات الـ GUI تقرا
};                                                    // آخر الكلاس

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/SystemMonitoring/SystemMonitor.h
// ============================================================================
// ============================================================================
// SystemMonitor.h
// [OS Module - System Monitoring] مراقبة حقيقية لنظام التشغيل (مش محاكاة)
//   WindowsSystemMonitor -> Win32 API: Toolhelp32 snapshot, GetSystemTimes,
//                           GlobalMemoryStatusEx, GetProcessMemoryInfo
//   LinuxSystemMonitor   -> /proc/stat, /proc/meminfo, /proc/<pid>/status
//                           (عشان نثبت إن التصميم ينفع يتوسع للينكس)
// createSystemMonitor() بتختار الكلاس الصح وقت الـ compile (Factory)
// استهلاك الـ CPU = الفرق بين قراءتين، فأول نداء بيرجع 0% والنداءات
// اللي بعدها (من تايمر الـ GUI كل ثانية مثلاً) بتبقى مظبوطة
// ============================================================================


#include <cstdint>                                    // uint64_t
#include <memory>                                     // unique_ptr

namespace mds::os {                                   // namespace الـ OS

// ############################################################################
// ##  [OOP: Inheritance] كل monitor بيورث من ISystemMonitor                 ##
// ############################################################################

#ifdef _WIN32                                         // الكلاس ده بيتعمله compile على ويندوز بس
class WindowsSystemMonitor : public ISystemMonitor {  // [Inheritance] بيورث من الـ interface
public:                                               // العام
    bool isSupported() const override { return true; }                               // [Polymorphism] مدعوم
    string platformName() const override { return "Windows (Win32 API)"; }      // الاسم
    SystemSnapshot snapshot() override;               // [OS] لقطة حقيقية
    vector<RealProcessInfo> processes() override; // [OS] الـ processes الحقيقية
private:                                              // المخفي
    uint64_t m_prevIdle = 0, m_prevTotal = 0;    // القراية اللي فاتت عشان نحسب الفرق
};                                                    // آخر الكلاس
#endif                                                // آخر ويندوز

#ifdef __linux__                                      // لينكس بس
class LinuxSystemMonitor : public ISystemMonitor {    // [Inheritance] بيورث من الـ interface
public:                                               // العام
    bool isSupported() const override { return true; }                               // مدعوم
    string platformName() const override { return "Linux (/proc filesystem)"; } // الاسم
    SystemSnapshot snapshot() override;               // لقطة
    vector<RealProcessInfo> processes() override; // الـ processes
private:                                              // المخفي
    uint64_t m_prevIdle = 0, m_prevTotal = 0;    // القراية اللي فاتت
};                                                    // آخر الكلاس
#endif                                                // آخر لينكس

// على أي نظام تاني: بيقول بصراحة إنه مش مدعوم
class UnsupportedSystemMonitor : public ISystemMonitor { // [Inheritance] بيورث من الـ interface
public:                                               // العام
    bool isSupported() const override { return false; }                             // مش مدعوم
    string platformName() const override { return "Unsupported platform"; }    // الاسم
    SystemSnapshot snapshot() override { SystemSnapshot s; s.platformName = platformName(); return s; } // لقطة فاضية
    vector<RealProcessInfo> processes() override { return {}; }                // لستة فاضية
};                                                    // آخر الكلاس

unique_ptr<ISystemMonitor> createSystemMonitor(); // [Functions] Factory للنظام الحالي

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/FileSystem/FileSystemService.h
// ============================================================================
// ============================================================================
// FileSystemService.h
// [OS Module - File System] تعامل حقيقي مع نظام الملفات: الحجم، التواريخ، الخصائص، الصلاحيات
// قراية بس وآمن: عمره ما بيفتح ملف للكتابة أو بيشغله
// ============================================================================


namespace mds::os {                                   // namespace الـ OS

// [OOP: Inheritance] بيورث من IFileSystem
class FileSystemService : public IFileSystem {        // بداية الكلاس
public:                                               // العام
    FileSystemEntry inspect(const string& utf8Path) const override;                 // [Polymorphism] معلومات ملف
    vector<FileSystemEntry> listDirectory(const string& utf8Path) const override; // [Polymorphism] محتويات فولدر
};                                                    // آخر الكلاس

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] OperatingSystem/OSManager.h
// ============================================================================
// ============================================================================
// OSManager.h
// [OS Module] الـ Facade بتاع موديول نظام التشغيل: بيعمل ويملك كل مكونات الـ OS
// وبيعرضها عن طريق الـ interfaces بس (IOSManager)
// الـ GUI بتاخد IOSManager& ومبتشوفش الكلاسات الحقيقية أبداً
// ============================================================================


#include <memory>                                     // unique_ptr

namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [OOP: Inheritance + Composition] بيورث من IOSManager وجواه المكونات
// ============================================================================
class OSManager : public IOSManager {                 // بيورث من الـ interface
public:                                               // العام
    // ---------------- [Constructor] ----------------
    OSManager();                                      // بيعمل كل المكونات

    // ---------------- [Destructor] ----------------
    ~OSManager() override;                            // متعرف في الـ .cpp عشان الـ unique_ptr لأنواع متعرفة هناك

    // ---------------- [OOP: Polymorphism] override ----------------
    string platformName() const override;        // اسم النظام
    ISystemMonitor& systemMonitor() override { return *m_monitor; }       // [Pointers] * = نوصل للـ object اللي الـ pointer شايله
    IFileSystem& fileSystem() override { return *m_fileSystem; }          // نظام الملفات
    IMemoryManager& memoryManager() override { return *m_memory; }        // مدير الذاكرة
    IProcessManager& processManager() override { return *m_processes; }   // مدير الـ processes

    void stepProcessSimulation(int timeSlice);        // [Functions] بيوصل لـ ProcessManager::step

private:                                              // المخفي
    unique_ptr<ISystemMonitor> m_monitor;        // [Pointers - smart] حقيقي
    unique_ptr<IFileSystem> m_fileSystem;        // حقيقي
    unique_ptr<IMemoryManager> m_memory;         // محاكاة (لازم قبل الـ processes عشان يتعمل الأول)
    unique_ptr<IProcessManager> m_processes;     // محاكاة، بيستخدم m_memory
};                                                    // آخر الكلاس

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/Interfaces/OSTypes.cpp
// ============================================================================
// ============================================================================
// OSTypes.cpp
// [OS Module] فانكشنز التحويل لنص
// ============================================================================

namespace mds::os {                                   // namespace الـ OS

// [Functions] حالة الـ process -> نص
string toString(ProcessState state) {            // بتاخد الحالة
    switch (state) {                                  // نشوفها
    case ProcessState::New:        return "New";      // جديدة
    case ProcessState::Ready:      return "Ready";    // جاهزة
    case ProcessState::Running:    return "Running";  // شغالة
    case ProcessState::Waiting:    return "Waiting";  // مستنية I/O
    case ProcessState::Terminated: return "Terminated"; // خلصت
    }                                                 // آخر الـ switch
    return "Unknown";                                 // احتياطي
}                                                     // آخر الفانكشن

// [Functions] استراتيجية الذاكرة -> نص
string toString(AllocationStrategy strategy) {   // بتاخد الاستراتيجية
    switch (strategy) {                               // نشوفها
    case AllocationStrategy::FirstFit: return "First Fit"; // أول مناسب
    case AllocationStrategy::BestFit:  return "Best Fit";  // أفضل مناسب
    case AllocationStrategy::WorstFit: return "Worst Fit"; // أوسع مكان
    }                                                 // آخر الـ switch
    return "Unknown";                                 // احتياطي
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/ProcessManagement/ProcessManager.cpp
// ============================================================================
// ============================================================================
// ProcessManager.cpp
// [OS Module - Process Management] تنفيذ محاكاة الـ processes
// ============================================================================

#include <algorithm>                                  // min

namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [Constructor]
// ============================================================================
ProcessManager::ProcessManager(IMemoryManager& memory) : m_memory(memory) {} // نحفظ الـ reference

// ============================================================================
// [Functions] + [OS: Process States]
// ============================================================================

bool ProcessManager::isValidTransition(ProcessState from, ProcessState to) { // الانتقال ده مسموح؟
    using S = ProcessState;                           // اسم مختصر
    switch (from) {                                   // حسب الحالة الحالية
    case S::New:        return to == S::Ready || to == S::Terminated;                         // الجديدة: تتقبل أو تتقفل
    case S::Ready:      return to == S::Running || to == S::Terminated;                       // الجاهزة: تشتغل أو تتقفل
    case S::Running:    return to == S::Ready || to == S::Waiting || to == S::Terminated;     // الشغالة: تتقاطع أو تستنى أو تخلص
    case S::Waiting:    return to == S::Ready || to == S::Terminated;                         // المستنية: ترجع جاهزة أو تتقفل
    case S::Terminated: return false;                                                         // اللي خلصت مبتروحش في حتة
    }                                                 // آخر الـ switch
    return false;                                     // احتياطي
}                                                     // آخر الفانكشن

int ProcessManager::createProcess(const string& name, int priority, int burstTime,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                  uint64_t memoryBytes) { // نعمل process
    if (burstTime <= 0 || name.empty()) return -1;    // طلب غلط
    lock_guard<mutex> lock(m_mutex);        // نقفل
    ProcessControlBlock pcb;                          // [OS: PCB] بطاقة جديدة
    pcb.pid = m_nextPid++;                            // رقم جديد
    pcb.name = name;                                  // الاسم
    pcb.priority = priority;                          // الأولوية
    pcb.arrivalTime = m_clock;                        // وصلت دلوقتي
    pcb.burstTime = burstTime;                        // الوقت المطلوب
    pcb.remainingTime = burstTime;                    // لسه فاضل كله
    pcb.memoryRequired = memoryBytes;                 // الذاكرة المطلوبة
    pcb.state = ProcessState::New;                    // كل process بتبدأ New
    m_table[pcb.pid] = pcb;                           // نحطها في الجدول
    m_log.push_back({pcb.pid, name, ProcessState::New, ProcessState::New, "Process created (PCB allocated)"}); // نسجل
    return pcb.pid;                                   // نرجع الرقم
}                                                     // آخر الفانكشن

bool ProcessManager::transition(int pid, ProcessState newState, const string& reason) { // ننقل
    lock_guard<mutex> lock(m_mutex);        // نقفل
    return transitionLocked(pid, newState, reason);   // ونستخدم النسخة الداخلية
}                                                     // آخر الفانكشن

bool ProcessManager::transitionLocked(int pid, ProcessState newState, const string& reason) { // النقل الفعلي
    auto it = m_table.find(pid);                      // ندور على الـ process
    if (it == m_table.end()) return false;            // مش موجودة
    ProcessControlBlock& pcb = it->second;            // [References] بنعدل في الأصل
    if (!isValidTransition(pcb.state, newState)) return false; // انتقال ممنوع

    if (pcb.state == ProcessState::New && newState == ProcessState::Ready) { // القبول محتاج ذاكرة
        uint64_t base = 0;                       // العنوان
        if (pcb.memoryRequired > 0 && !m_memory.allocate(pcb.pid, pcb.name, pcb.memoryRequired, base)) // [Polymorphism] نطلب من مدير الذاكرة
            return false;                             // مفيش ذاكرة: تفضل New لحد ما يتحرر مكان
        pcb.memoryBase = base;                        // نحفظ العنوان
        pcb.memoryAllocated = pcb.memoryRequired > 0; // اتحجزلها
    }                                                 // آخر الشرط
    if (newState == ProcessState::Terminated && pcb.memoryAllocated) { // لو بتخلص ومعاها ذاكرة
        m_memory.release(pcb.pid);                    // نرجع الذاكرة
        pcb.memoryAllocated = false;                  // خلاص مبقاش معاها
    }                                                 // آخر الشرط
    m_log.push_back({pcb.pid, pcb.name, pcb.state, newState, reason}); // نسجل الانتقال
    pcb.state = newState;                             // نغير الحالة
    return true;                                      // نجحنا
}                                                     // آخر الفانكشن

bool ProcessManager::terminateProcess(int pid) {      // ننهي process
    lock_guard<mutex> lock(m_mutex);        // نقفل
    return transitionLocked(pid, ProcessState::Terminated, "Killed by user"); // اليوزر قفلها
}                                                     // آخر الفانكشن

void ProcessManager::step(int timeSlice) {            // خطوة محاكاة
    lock_guard<mutex> lock(m_mutex);        // نقفل
    if (timeSlice <= 0) timeSlice = 1;                // أقل حاجة 1

    // 1) الـ process الشغالة بتاخد المعالج لمدة time slice
    for (auto& [pid, pcb] : m_table) {                // structured binding: pid و pcb من كل عنصر
        if (pcb.state != ProcessState::Running) continue; // بندور على الشغالة
        int used = min(timeSlice, pcb.remainingTime); // استخدمت قد إيه
        pcb.remainingTime -= used;                    // اتقدمت
        pcb.programCounter += used * 4;               // كأن كل وحدة وقت = 4 تعليمات
        m_clock += used;                              // الوقت عدى
        if (pcb.remainingTime == 0)                   // خلصت؟
            transitionLocked(pid, ProcessState::Terminated, "Burst completed (exit)"); // تنتهي
        else if ((m_clock / timeSlice + pid) % 3 == 0) // قاعدة ثابتة بتمثل "طلب I/O"
            transitionLocked(pid, ProcessState::Waiting, "I/O request"); // تستنى
        else                                          // غير كده
            transitionLocked(pid, ProcessState::Ready, "Time slice expired (preempted)"); // ترجع الطابور
        break;                                        // معالج واحد = process واحدة شغالة
    }                                                 // آخر اللوب

    // 2) المستنيين بيخلصوا الـ I/O (نجمعهم الأول لأن النقل بيغير الحالات)
    vector<int> waiting;                         // لستة المستنيين
    for (auto& [pid, pcb] : m_table) if (pcb.state == ProcessState::Waiting) waiting.push_back(pid); // نجمعهم

    // 3) نقبل الجديدة لو فيه ذاكرة
    for (auto& [pid, pcb] : m_table)                  // نلف
        if (pcb.state == ProcessState::New) transitionLocked(pid, ProcessState::Ready, "Admitted by long-term scheduler"); // الـ long-term scheduler

    // 4) نشغل الجاهزة اللي أولويتها أعلى (الرقم الأقل يكسب، وبعدين الـ pid الأقل)
    int bestPid = -1;                                 // لسه ملقيناش
    for (auto& [pid, pcb] : m_table) {                // نلف
        if (pcb.state != ProcessState::Ready) continue; // الجاهزة بس
        if (bestPid == -1 || pcb.priority < m_table[bestPid].priority) bestPid = pid; // أعلى أولوية
    }                                                 // آخر اللوب
    if (bestPid != -1) transitionLocked(bestPid, ProcessState::Running, "Dispatched by short-term scheduler"); // الـ short-term scheduler

    for (int pid : waiting) transitionLocked(pid, ProcessState::Ready, "I/O completed"); // المستنيين يرجعوا جاهزين
    if (bestPid == -1) ++m_clock;                     // مفيش حد شغال = tick فاضي
}                                                     // آخر الفانكشن

vector<ProcessControlBlock> ProcessManager::processes() const { // الجدول
    lock_guard<mutex> lock(m_mutex);        // نقفل
    vector<ProcessControlBlock> list;            // النتيجة
    for (const auto& entry : m_table) list.push_back(entry.second); // نسخة مترتبة بالـ pid
    return list;                                      // نرجع
}                                                     // آخر الفانكشن

vector<StateTransition> ProcessManager::transitionLog() const { // السجل
    lock_guard<mutex> lock(m_mutex);        // نقفل
    return m_log;                                     // نسخة
}                                                     // آخر الفانكشن

void ProcessManager::reset() {                        // نمسح كله
    lock_guard<mutex> lock(m_mutex);        // نقفل
    for (auto& [pid, pcb] : m_table)                  // نلف
        if (pcb.memoryAllocated) m_memory.release(pid); // نحرر الذاكرة
    m_table.clear();                                  // نفضي الجدول
    m_log.clear();                                    // نفضي السجل
    m_clock = 0;                                      // الوقت من الأول
    m_nextPid = 100;                                  // الأرقام من الأول
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/MemoryManagement/MemoryManager.cpp
// ============================================================================
// ============================================================================
// MemoryManager.cpp
// [OS Module - Memory Management] تنفيذ محاكاة الذاكرة
// ============================================================================

namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [Constructor]
// ============================================================================
MemoryManager::MemoryManager(uint64_t totalBytes, AllocationStrategy strategy)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : m_total(totalBytes), m_strategy(strategy) {     // نحفظ الحجم والاستراتيجية
    m_blocks.push_back({0, totalBytes, true, -1, ""}); // في الأول الذاكرة كلها فراغ واحد كبير
}                                                     // آخر الـ constructor

// ============================================================================
// [Functions] + [OS: Memory Management]
// ============================================================================

void MemoryManager::reset(uint64_t totalBytes) { // نرجع من الأول
    lock_guard<mutex> lock(m_mutex);        // [RAII] نقفل
    m_total = totalBytes;                             // الحجم الجديد
    m_blocks.clear();                                 // نمسح البلوكات
    m_blocks.push_back({0, totalBytes, true, -1, ""}); // فراغ واحد كبير
}                                                     // آخر الفانكشن

void MemoryManager::setStrategy(AllocationStrategy strategy) { // نغير الاستراتيجية
    lock_guard<mutex> lock(m_mutex);        // نقفل
    m_strategy = strategy;                            // نحفظ
}                                                     // آخر الفانكشن

AllocationStrategy MemoryManager::strategy() const {  // الاستراتيجية الحالية
    lock_guard<mutex> lock(m_mutex);        // نقفل
    return m_strategy;                                // نرجعها
}                                                     // آخر الفانكشن

list<MemoryBlock>::iterator MemoryManager::chooseBlock(uint64_t size) { // نختار فراغ
    auto chosen = m_blocks.end();                     // end() = لسه ملقيناش
    for (auto it = m_blocks.begin(); it != m_blocks.end(); ++it) { // نلف على البلوكات
        if (!it->free || it->size < size) continue;   // لازم يبقى فاضي وكفاية
        if (m_strategy == AllocationStrategy::FirstFit) return it; // First Fit: أول واحد يكسب على طول
        if (chosen == m_blocks.end()) { chosen = it; continue; }   // أول مرشح
        if (m_strategy == AllocationStrategy::BestFit && it->size < chosen->size) chosen = it;  // Best Fit: الأصغر
        if (m_strategy == AllocationStrategy::WorstFit && it->size > chosen->size) chosen = it; // Worst Fit: الأكبر
    }                                                 // آخر اللوب
    return chosen;                                    // المختار
}                                                     // آخر الفانكشن

bool MemoryManager::allocate(int pid, const string& name, uint64_t size, uint64_t& baseOut) { // نحجز
    lock_guard<mutex> lock(m_mutex);        // نقفل
    if (size == 0) return false;                      // صفر مش منطقي
    auto hole = chooseBlock(size);                    // نختار الفراغ
    if (hole == m_blocks.end()) return false;         // مفيش مكان متصل كفاية
    if (hole->size > size) {                          // لو الفراغ أكبر من المطلوب نقسمه
        MemoryBlock rest{hole->base + size, hole->size - size, true, -1, ""}; // الباقي يفضل فاضي
        m_blocks.insert(next(hole), rest);       // نحطه بعده
        hole->size = size;                            // والبلوك ده بالحجم المطلوب بس
    }                                                 // آخر الشرط
    hole->free = false;                               // اتحجز
    hole->ownerPid = pid;                             // صاحبه
    hole->ownerName = name;                           // اسم صاحبه
    baseOut = hole->base;                             // [References] نكتب العنوان للي نادى
    return true;                                      // نجحنا
}                                                     // آخر الفانكشن

bool MemoryManager::release(int pid) {                // نحرر
    lock_guard<mutex> lock(m_mutex);        // نقفل
    bool found = false;                               // لقينا حاجة؟
    for (auto& block : m_blocks) {                    // نلف على البلوكات
        if (!block.free && block.ownerPid == pid) {   // بتاع الـ process دي
            block.free = true;                        // يبقى فاضي
            block.ownerPid = -1;                      // من غير صاحب
            block.ownerName.clear();                  // من غير اسم
            found = true;                             // لقينا
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
    if (found) coalesce();                            // ندمج الفراغات اللي جنب بعض
    return found;                                     // النتيجة
}                                                     // آخر الفانكشن

void MemoryManager::coalesce() {                      // دمج
    for (auto it = m_blocks.begin(); it != m_blocks.end();) { // نلف
        auto nextIt = next(it);                    // البلوك اللي بعده
        if (nextIt != m_blocks.end() && it->free && nextIt->free) { // لو الاتنين فاضيين
            it->size += nextIt->size;                   // الأول ياكل التاني
            m_blocks.erase(nextIt);                     // نمسح التاني ونفضل مكاننا عشان ندمج تاني لو فيه
        } else {                                      // مش فاضيين الاتنين
            ++it;                                     // نروح للي بعده
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

MemoryStatus MemoryManager::status() const {          // الملخص
    lock_guard<mutex> lock(m_mutex);        // نقفل
    MemoryStatus s;                                   // النتيجة
    s.totalBytes = m_total;                           // الكلي
    for (const auto& b : m_blocks) {                  // نلف على البلوكات
        if (b.free) {                                 // فاضي
            s.freeBytes += b.size;                    // نجمع الفاضي
            ++s.freeBlockCount;                       // فراغ كمان
            if (b.size > s.largestFreeBlock) s.largestFreeBlock = b.size; // أكبر فراغ
        } else {                                      // محجوز
            s.usedBytes += b.size;                    // نجمع المستخدم
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
    s.usagePercent = m_total ? 100.0 * s.usedBytes / m_total : 0.0; // نسبة الاستخدام
    s.externalFragmentation = s.freeBytes ? 100.0 * (1.0 - double(s.largestFreeBlock) / s.freeBytes) : 0.0; // التفتت
    return s;                                         // نرجع
}                                                     // آخر الفانكشن

vector<MemoryBlock> MemoryManager::blocks() const { // كل البلوكات
    lock_guard<mutex> lock(m_mutex);        // نقفل
    return vector<MemoryBlock>(m_blocks.begin(), m_blocks.end()); // نسخة للي طلب
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/Scheduling/CPUScheduler.cpp
// ============================================================================
// ============================================================================
// CPUScheduler.cpp
// [OS Module - CPU Scheduling] تنفيذ الأجزاء المشتركة
// ============================================================================

#include <algorithm>                                  // min و max
#include <climits>                                    // INT_MAX
#include <set>                                        // set للتأكد من عدم التكرار

namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [Functions]
// ============================================================================

void CPUScheduler::validate(const vector<SchedulingProcess>& processes) { // نتأكد من الدخل
    if (processes.empty()) throw invalid_argument("At least one process is required."); // لازم process واحدة على الأقل
    set<string> ids;                        // الأسماء اللي شفناها
    for (const auto& p : processes) {                 // نلف
        if (p.id.empty()) throw invalid_argument("Process id must not be empty.");                 // الاسم فاضي
        if (!ids.insert(p.id).second) throw invalid_argument("Duplicate process id: " + p.id);     // اسم متكرر
        if (p.arrivalTime < 0) throw invalid_argument("Arrival time must be >= 0 (" + p.id + ")."); // وقت وصول سالب
        if (p.burstTime <= 0) throw invalid_argument("Burst time must be > 0 (" + p.id + ").");    // burst صفر أو سالب
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

ScheduleResult CPUScheduler::schedule(const vector<SchedulingProcess>& processes) const { // [Template Method]
    validate(processes);                              // 1) نرفض الدخل الغلط بدري
    auto gantt = buildTimeline(processes);            // 2) [Polymorphism] الجزء الخاص بكل خوارزمية (virtual)
    return computeMetrics(processes, move(gantt), name()); // 3) نفس المعادلات للكل
}                                                     // آخر الفانكشن

void CPUScheduler::appendSlice(vector<GanttSlice>& gantt, const string& id, int start, int end) { // نضيف عمود
    if (end <= start) return;                         // عمود فاضي نتجاهله
    if (!gantt.empty() && gantt.back().processId == id && gantt.back().end == start) // لو نفس الـ process ولازق في اللي قبله
        gantt.back().end = end;                       // نطول العمود القديم
    else                                              // غير كده
        gantt.push_back({id, start, end});            // عمود جديد
}                                                     // آخر الفانكشن

vector<GanttSlice> CPUScheduler::simulatePreemptive(const vector<SchedulingProcess>& procs,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                                         const Comparator& better) { // محاكاة preemptive
    vector<GanttSlice> gantt;                    // النتيجة
    vector<int> remaining;                       // الوقت الفاضل لكل process
    for (const auto& p : procs) remaining.push_back(p.burstTime); // في الأول = الـ burst كله
    size_t finished = 0;                         // كام واحدة خلصت
    int time = 0;                                     // الساعة
    while (finished < procs.size()) {                 // لحد ما الكل يخلص
        size_t chosen = procs.size();            // علامة "مفيش"
        for (size_t i = 0; i < procs.size(); ++i) { // ندور على الأحسن
            if (remaining[i] == 0 || procs[i].arrivalTime > time) continue; // خلصت أو لسه موصلتش
            if (chosen == procs.size() || better(i, chosen, remaining)) chosen = i; // الـ comparator بيقرر
        }                                             // آخر اللوب
        if (chosen == procs.size()) {                 // مفيش حد جاهز = المعالج فاضي
            int nextArrival = INT_MAX;                // أقرب وصول جاي
            for (size_t i = 0; i < procs.size(); ++i) // نلف
                if (remaining[i] > 0) nextArrival = min(nextArrival, procs[i].arrivalTime); // أقرب واحدة
            appendSlice(gantt, "IDLE", time, nextArrival); // عمود IDLE
            time = nextArrival;                       // نقفز للوقت ده
            continue;                                 // نكمل
        }                                             // آخر الشرط
        appendSlice(gantt, procs[chosen].id, time, time + 1); // تشتغل وحدة وقت واحدة بالظبط
        ++time;                                       // الساعة تتقدم
        if (--remaining[chosen] == 0) ++finished;     // لو خلصت نعدها
    }                                                 // آخر اللوب
    return gantt;                                     // نرجع الـ Gantt
}                                                     // آخر الفانكشن

vector<GanttSlice> CPUScheduler::simulateNonPreemptive(const vector<SchedulingProcess>& procs,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                                            const Comparator& better) { // محاكاة non-preemptive
    vector<GanttSlice> gantt;                    // النتيجة
    vector<int> remaining;                       // الفاضل
    for (const auto& p : procs) remaining.push_back(p.burstTime); // في الأول الـ burst
    size_t finished = 0;                         // اللي خلصوا
    int time = 0;                                     // الساعة
    while (finished < procs.size()) {                 // لحد ما الكل يخلص
        size_t chosen = procs.size();            // "مفيش"
        for (size_t i = 0; i < procs.size(); ++i) { // ندور
            if (remaining[i] == 0 || procs[i].arrivalTime > time) continue; // مش جاهزة
            if (chosen == procs.size() || better(i, chosen, remaining)) chosen = i; // الأحسن
        }                                             // آخر اللوب
        if (chosen == procs.size()) {                 // فاضي لحد الوصول الجاي
            int nextArrival = INT_MAX;                // أقرب وصول
            for (size_t i = 0; i < procs.size(); ++i) // نلف
                if (remaining[i] > 0) nextArrival = min(nextArrival, procs[i].arrivalTime); // الأقرب
            appendSlice(gantt, "IDLE", time, nextArrival); // IDLE
            time = nextArrival;                       // نقفز
            continue;                                 // نكمل
        }                                             // آخر الشرط
        appendSlice(gantt, procs[chosen].id, time, time + remaining[chosen]); // تشتغل لحد ما تخلص مرة واحدة
        time += remaining[chosen];                    // الساعة تتقدم بالـ burst كله
        remaining[chosen] = 0;                        // خلصت
        ++finished;                                   // نعدها
    }                                                 // آخر اللوب
    return gantt;                                     // نرجع
}                                                     // آخر الفانكشن

ScheduleResult CPUScheduler::computeMetrics(const vector<SchedulingProcess>& procs,  // [Functions] بداية تعريف الفانكشن (البارامترات بتكمل في السطر اللي تحت)
                                            vector<GanttSlice> gantt, const string& algorithm) { // الحسابات
    ScheduleResult result;                            // النتيجة
    result.algorithm = algorithm;                     // الاسم
    result.gantt = move(gantt);                  // ننقل الـ Gantt من غير نسخ

    int busy = 0;                                     // وقت شغل المعالج
    string lastRun;                              // آخر process اشتغلت
    for (const auto& s : result.gantt) {              // نلف على الأعمدة
        if (s.processId == "IDLE") continue;          // الفاضي ميتحسبش
        busy += s.end - s.start;                      // نجمع وقت الشغل
        if (!lastRun.empty() && lastRun != s.processId) ++result.contextSwitches; // اتغيرت الـ process = context switch
        lastRun = s.processId;                        // نفتكرها
    }                                                 // آخر اللوب

    int firstArrival = INT_MAX;                       // أول وصول
    double sumWT = 0, sumTAT = 0, sumRT = 0;          // المجاميع
    for (const auto& p : procs) {                     // لكل process
        ProcessMetrics m;                             // أرقامها
        m.id = p.id;                                  // الاسم
        m.arrivalTime = p.arrivalTime;                // AT
        m.burstTime = p.burstTime;                    // BT
        m.priority = p.priority;                      // الأولوية
        int firstStart = INT_MAX;                     // أول مرة اشتغلت
        for (const auto& s : result.gantt) {          // ندور على أعمدتها
            if (s.processId != p.id) continue;        // مش بتاعتها
            firstStart = min(firstStart, s.start); // أقدم بداية
            m.completionTime = max(m.completionTime, s.end); // آخر نهاية = CT
        }                                             // آخر اللوب
        m.turnaroundTime = m.completionTime - p.arrivalTime; // TAT = CT - AT
        m.waitingTime = m.turnaroundTime - p.burstTime;      // WT  = TAT - BT
        m.responseTime = firstStart - p.arrivalTime;         // RT  = أول تشغيل - AT
        sumWT += m.waitingTime;                       // نجمع
        sumTAT += m.turnaroundTime;                   // نجمع
        sumRT += m.responseTime;                      // نجمع
        firstArrival = min(firstArrival, p.arrivalTime); // أول وصول
        result.metrics.push_back(m);                  // نضيف الصف
    }                                                 // آخر اللوب

    const double n = static_cast<double>(procs.size()); // العدد
    result.averageWaitingTime = sumWT / n;            // متوسط الانتظار
    result.averageTurnaroundTime = sumTAT / n;        // متوسط الـ TAT
    result.averageResponseTime = sumRT / n;           // متوسط الـ RT
    result.totalTime = result.gantt.empty() ? 0 : result.gantt.back().end; // الـ makespan
    int span = result.totalTime - firstArrival;       // من أول وصول لآخر نهاية
    result.cpuUtilization = span > 0 ? 100.0 * busy / span : 0.0; // نسبة الشغل
    result.throughput = span > 0 ? n / span : 0.0;    // processes لكل وحدة وقت
    return result;                                    // نرجع
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/Scheduling/Schedulers.cpp
// ============================================================================
// ============================================================================
// Schedulers.cpp
// [OS Module - CPU Scheduling] تنفيذ الخوارزميات
// ============================================================================

#include <algorithm>                                  // stable_sort و min
#include <climits>                                    // INT_MAX
#include <deque>                                      // deque للطابور
#include <numeric>                                    // iota

namespace mds::os {                                   // namespace الـ OS

// ############################################################################
// ##  FCFS                                                                  ##
// ############################################################################
vector<GanttSlice> FCFSScheduler::buildTimeline(const vector<SchedulingProcess>& p) const { // [Polymorphism] override
    vector<size_t> order(p.size());         // ترتيب التشغيل
    iota(order.begin(), order.end(), 0);         // 0,1,2,...
    stable_sort(order.begin(), order.end(),      // stable = لو متعادلين يفضلوا بترتيب الإدخال
                     [&](size_t a, size_t b) { return p[a].arrivalTime < p[b].arrivalTime; }); // حسب الوصول
    vector<GanttSlice> gantt;                    // النتيجة
    int time = 0;                                     // الساعة
    for (size_t i : order) {                     // بالترتيب
        if (time < p[i].arrivalTime) {                // المعالج فاضي لحد ما توصل
            appendSlice(gantt, "IDLE", time, p[i].arrivalTime); // IDLE
            time = p[i].arrivalTime;                  // نقفز
        }                                             // آخر الشرط
        appendSlice(gantt, p[i].id, time, time + p[i].burstTime); // تشتغل لحد ما تخلص
        time += p[i].burstTime;                       // الساعة تتقدم
    }                                                 // آخر اللوب
    return gantt;                                     // نرجع
}                                                     // آخر الفانكشن

// ############################################################################
// ##  SJF / SRTF                                                            ##
// ############################################################################
vector<GanttSlice> SJFScheduler::buildTimeline(const vector<SchedulingProcess>& p) const { // [Polymorphism] override
    auto shorter = [&](size_t a, size_t b, const vector<int>& rem) { // lambda: مين أقصر
        if (rem[a] != rem[b]) return rem[a] < rem[b]; // أقصر وقت (فاضل)
        if (p[a].arrivalTime != p[b].arrivalTime) return p[a].arrivalTime < p[b].arrivalTime; // تعادل: الأسبق
        return a < b;                                 // تعادل: ترتيب الإدخال
    };                                                // آخر الـ lambda
    return m_preemptive ? simulatePreemptive(p, shorter) : simulateNonPreemptive(p, shorter); // SRTF أو SJF
}                                                     // آخر الفانكشن

// ############################################################################
// ##  Priority                                                              ##
// ############################################################################
vector<GanttSlice> PriorityScheduler::buildTimeline(const vector<SchedulingProcess>& p) const { // [Polymorphism] override
    auto higher = [&](size_t a, size_t b, const vector<int>&) { // lambda: مين أهم
        if (p[a].priority != p[b].priority) return p[a].priority < p[b].priority; // الرقم الأقل أهم
        if (p[a].arrivalTime != p[b].arrivalTime) return p[a].arrivalTime < p[b].arrivalTime; // تعادل: الأسبق
        return a < b;                                 // تعادل: ترتيب الإدخال
    };                                                // آخر الـ lambda
    return m_preemptive ? simulatePreemptive(p, higher) : simulateNonPreemptive(p, higher); // حسب النوع
}                                                     // آخر الفانكشن

// ############################################################################
// ##  Round Robin                                                           ##
// ############################################################################
RoundRobinScheduler::RoundRobinScheduler(int quantum) : m_quantum(quantum > 0 ? quantum : 1) {} // [Constructor] الـ quantum أقله 1

vector<GanttSlice> RoundRobinScheduler::buildTimeline(const vector<SchedulingProcess>& p) const { // [Polymorphism] override
    vector<size_t> order(p.size());         // ترتيب الوصول
    iota(order.begin(), order.end(), 0);         // 0,1,2,...
    stable_sort(order.begin(), order.end(),      // نرتب بالوصول
                     [&](size_t a, size_t b) { return p[a].arrivalTime < p[b].arrivalTime; }); // المقارنة

    vector<int> remaining;                       // الفاضل
    for (const auto& proc : p) remaining.push_back(proc.burstTime); // في الأول الـ burst
    deque<size_t> readyQueue;               // طابور الـ Ready (FIFO)
    vector<GanttSlice> gantt;                    // النتيجة
    size_t nextToArrive = 0;                     // الجاية في ترتيب الوصول
    size_t finished = 0;                         // اللي خلصوا
    int time = 0;                                     // الساعة

    auto admitArrivals = [&](int upTo) {              // lambda: ندخل الطابور كل اللي وصل لحد upTo
        while (nextToArrive < order.size() && p[order[nextToArrive]].arrivalTime <= upTo) // طول ما فيه حد وصل
            readyQueue.push_back(order[nextToArrive++]); // يدخل آخر الطابور
    };                                                // آخر الـ lambda

    admitArrivals(time);                              // اللي وصلوا في الوقت صفر
    while (finished < p.size()) {                     // لحد ما الكل يخلص
        if (readyQueue.empty()) {                     // الطابور فاضي: نقفز للوصول الجاي
            int next = p[order[nextToArrive]].arrivalTime; // الوصول الجاي
            appendSlice(gantt, "IDLE", time, next);   // IDLE
            time = next;                              // نقفز
            admitArrivals(time);                      // ندخلهم
            continue;                                 // نكمل
        }                                             // آخر الشرط
        size_t current = readyQueue.front();     // أول واحد في الطابور
        readyQueue.pop_front();                       // نطلعه
        int run = min(m_quantum, remaining[current]); // يشتغل quantum أو أقل لو فاضله أقل
        appendSlice(gantt, p[current].id, time, time + run); // العمود
        time += run;                                  // الساعة
        remaining[current] -= run;                    // الفاضل يقل
        admitArrivals(time);                          // الجداد يدخلوا الطابور قبل اللي اتقاطع
        if (remaining[current] > 0) readyQueue.push_back(current); // لسه فاضله = يرجع آخر الطابور
        else ++finished;                              // خلص
    }                                                 // آخر اللوب
    return gantt;                                     // نرجع
}                                                     // آخر الفانكشن

// ############################################################################
// ##  Factory                                                               ##
// ############################################################################
unique_ptr<ICPUScheduler> SchedulerFactory::create(SchedulingAlgorithm algorithm, int quantum) { // نعمل الخوارزمية
    switch (algorithm) {                              // حسب الاختيار
    case SchedulingAlgorithm::FCFS:               return make_unique<FCFSScheduler>();                // FCFS
    case SchedulingAlgorithm::SJF:                return make_unique<SJFScheduler>(false);            // SJF
    case SchedulingAlgorithm::SRTF:               return make_unique<SJFScheduler>(true);             // SRTF
    case SchedulingAlgorithm::RoundRobin:         return make_unique<RoundRobinScheduler>(quantum);   // RR
    case SchedulingAlgorithm::Priority:           return make_unique<PriorityScheduler>(false);       // Priority
    case SchedulingAlgorithm::PriorityPreemptive: return make_unique<PriorityScheduler>(true);        // Priority preemptive
    }                                                 // آخر الـ switch
    return make_unique<FCFSScheduler>();         // احتياطي
}                                                     // آخر الفانكشن

vector<pair<SchedulingAlgorithm, string>> SchedulerFactory::available() { // اللستة للـ GUI
    return {{SchedulingAlgorithm::FCFS, "First-Come, First-Served (FCFS)"},                      // FCFS
            {SchedulingAlgorithm::SJF, "Shortest Job First (Non-Preemptive)"},                    // SJF
            {SchedulingAlgorithm::SRTF, "Shortest Remaining Time First (SJF Preemptive)"},        // SRTF
            {SchedulingAlgorithm::RoundRobin, "Round Robin"},                                     // RR
            {SchedulingAlgorithm::Priority, "Priority (Non-Preemptive)"},                         // Priority
            {SchedulingAlgorithm::PriorityPreemptive, "Priority (Preemptive)"}};                  // Priority preemptive
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/SystemMonitoring/WindowsSystemMonitor.cpp
// ============================================================================
// ============================================================================
// WindowsSystemMonitor.cpp
// [OS Module - System Monitoring] داتا حقيقية من Win32 API (ويندوز بس)
// ============================================================================
#ifdef _WIN32                                         // الملف كله لويندوز بس



#ifndef NOMINMAX                                      // لو مش متعرف
#define NOMINMAX                                      // نمنع macros min/max
#endif                                                // آخر الشرط
#include <windows.h>                                  // [OS] Windows API الأساسي
#include <psapi.h>                                    // [OS] GetProcessMemoryInfo
#include <tlhelp32.h>                                 // [OS] CreateToolhelp32Snapshot

namespace mds::os {                                   // namespace الـ OS

namespace {                                           // حاجات داخلية
uint64_t fileTimeToUInt64(const FILETIME& ft) {  // [Functions] FILETIME عبارة عن نصين 32 بت
    return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime; // نلزقهم في رقم 64 بت
}                                                     // آخر الفانكشن

// ============================================================================
// [Memory/RAII] + [Constructor] + [Destructor]
// كلاس صغير بيقفل الـ HANDLE بتاع ويندوز لوحده في الـ destructor
// فمفيش leak حتى لو طلعنا من الفانكشن بدري
// ============================================================================
class HandleGuard {                                   // بداية الكلاس
public:                                               // العام
    explicit HandleGuard(HANDLE h) : m_handle(h) {}   // [Constructor] بياخد الـ handle ويمسكه
    ~HandleGuard() { if (m_handle && m_handle != INVALID_HANDLE_VALUE) CloseHandle(m_handle); } // [Destructor] بيقفله لوحده لما الـ object يموت
    HandleGuard(const HandleGuard&) = delete;         // ممنوع النسخ (عشان منقفلش مرتين)
    HandleGuard& operator=(const HandleGuard&) = delete; // ممنوع النسخ بالـ =
    HANDLE get() const { return m_handle; }           // [Getter] الـ handle
    bool valid() const { return m_handle && m_handle != INVALID_HANDLE_VALUE; } // صالح؟
private:                                              // المخفي
    HANDLE m_handle;                                  // الـ handle نفسه
};                                                    // آخر الكلاس
} // namespace                                        // آخر الـ namespace الداخلي

// ============================================================================
// [Functions] + [OS - REAL]
// ============================================================================

SystemSnapshot WindowsSystemMonitor::snapshot() {     // [Polymorphism] override: لقطة حقيقية
    SystemSnapshot s;                                 // النتيجة
    s.platformName = platformName();                  // الاسم
    s.isRealData = true;                              // داتا حقيقية

    FILETIME idle, kernel, user;                      // أوقات المعالج من أول ما الجهاز اشتغل
    if (GetSystemTimes(&idle, &kernel, &user)) {      // [OS] نسأل ويندوز
        uint64_t idleNow = fileTimeToUInt64(idle);                               // وقت الفراغ
        uint64_t totalNow = fileTimeToUInt64(kernel) + fileTimeToUInt64(user);   // الكلي (الـ kernel فيه الفراغ أصلاً)
        if (m_prevTotal != 0 && totalNow > m_prevTotal) { // لو عندنا قراية قديمة
            uint64_t totalDelta = totalNow - m_prevTotal; // الفرق في الكلي
            uint64_t idleDelta = idleNow - m_prevIdle;    // الفرق في الفراغ
            s.cpuUsagePercent = 100.0 * (1.0 - double(idleDelta) / double(totalDelta)); // نسبة الشغل = 1 - نسبة الفراغ
        }                                             // آخر الشرط
        m_prevIdle = idleNow;                         // نفتكرها للمرة الجاية
        m_prevTotal = totalNow;                       // نفتكرها للمرة الجاية
    }                                                 // آخر الشرط

    MEMORYSTATUSEX mem{};                             // struct الذاكرة
    mem.dwLength = sizeof(mem);                       // ويندوز لازم يعرف الحجم
    if (GlobalMemoryStatusEx(&mem)) {                 // [OS] نسأل عن الرامات
        s.totalMemoryBytes = mem.ullTotalPhys;        // الكلي
        s.usedMemoryBytes = mem.ullTotalPhys - mem.ullAvailPhys; // المستخدم = الكلي - المتاح
        s.memoryUsagePercent = mem.dwMemoryLoad;      // النسبة جاهزة من ويندوز
    }                                                 // آخر الشرط

    SYSTEM_INFO info{};                               // معلومات النظام
    GetSystemInfo(&info);                             // [OS] نسأل
    s.logicalCpuCount = info.dwNumberOfProcessors;    // عدد الأنوية

    HandleGuard snap(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)); // [OS + RAII] صورة من الـ processes
    if (snap.valid()) {                               // لو نجحت
        PROCESSENTRY32W entry{};                      // struct الـ process
        entry.dwSize = sizeof(entry);                 // لازم الحجم
        for (BOOL ok = Process32FirstW(snap.get(), &entry); ok; ok = Process32NextW(snap.get(), &entry)) // نلف عليهم
            ++s.processCount;                         // نعدهم
    }                                                 // آخر الشرط (الـ handle بيتقفل لوحده هنا)
    return s;                                         // نرجع
}                                                     // آخر الفانكشن

vector<RealProcessInfo> WindowsSystemMonitor::processes() { // [Polymorphism] override: الـ processes
    vector<RealProcessInfo> list;                // النتيجة
    HandleGuard snap(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)); // [OS] صورة للقراية بس
    if (!snap.valid()) return list;                   // فشل

    PROCESSENTRY32W entry{};                          // struct الـ process
    entry.dwSize = sizeof(entry);                     // الحجم
    for (BOOL ok = Process32FirstW(snap.get(), &entry); ok; ok = Process32NextW(snap.get(), &entry)) { // نلف
        RealProcessInfo p;                            // process
        p.pid = entry.th32ProcessID;                  // رقمها
        p.parentPid = entry.th32ParentProcessID;      // أبوها
        p.threadCount = entry.cntThreads;             // الـ threads
        p.name = common::str::pathToUtf8(entry.szExeFile); // الاسم بـ UTF-8
        // صلاحية قراية بس: بتنفع مع معظم البرامج، والمحمية بترجع 0
        HandleGuard process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, entry.th32ProcessID)); // [OS + RAII] نفتحها للقراية
        if (process.valid()) {                        // لو اتفتحت
            PROCESS_MEMORY_COUNTERS counters{};       // عدادات الذاكرة
            if (GetProcessMemoryInfo(process.get(), &counters, sizeof(counters))) // [OS] نسأل
                p.workingSetBytes = counters.WorkingSetSize; // الذاكرة الفعلية
        }                                             // آخر الشرط
        list.push_back(p);                            // نضيفها
    }                                                 // آخر اللوب
    return list;                                      // نرجع
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace

#endif // _WIN32                                      // آخر جزء ويندوز
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/SystemMonitoring/LinuxSystemMonitor.cpp
// ============================================================================
// ============================================================================
// LinuxSystemMonitor.cpp
// [OS Module - System Monitoring] داتا حقيقية من /proc في لينكس (لينكس بس)
// بيثبت إن موديول الـ OS ينفع يتوسع لأكتر من ويندوز
// ============================================================================
#ifdef __linux__                                      // الملف كله للينكس بس


#include <cctype>                                     // isdigit
#include <filesystem>                                 // نلف على /proc
#include <fstream>                                    // قراية الملفات
#include <sstream>                                    // istringstream
#include <unistd.h>                                   // [OS] sysconf لعدد الأنوية

namespace mds::os {                                   // namespace الـ OS

namespace {                                           // حاجات داخلية
// [Functions] [OS] بنقرا سطر "cpu" من /proc/stat -> (الفراغ، الكلي)
bool readCpuTimes(uint64_t& idle, uint64_t& total) { // [References] بنكتب النتيجة فيهم
    ifstream stat("/proc/stat");                 // نفتح الملف
    string label;                                // كلمة "cpu"
    uint64_t user, nice, system, idleT, iowait, irq, softirq, steal; // الأرقام
    if (!(stat >> label >> user >> nice >> system >> idleT >> iowait >> irq >> softirq >> steal)) return false; // نقراهم
    idle = idleT + iowait;                            // الانتظار للـ I/O = المعالج مش شغال
    total = user + nice + system + idleT + iowait + irq + softirq + steal; // الكلي
    return true;                                      // نجحنا
}                                                     // آخر الفانكشن

uint64_t readMemInfoKb(const string& key) { // [Functions] [OS] قيمة من /proc/meminfo زي "MemTotal:"
    ifstream info("/proc/meminfo");              // نفتح
    string name;                                 // اسم السطر
    uint64_t value;                              // القيمة
    string unit;                                 // " kB"
    while (info >> name >> value) {                   // نقرا سطر سطر
        getline(info, unit);                     // نعدي باقي السطر
        if (name == key) return value;                // لقيناه
    }                                                 // آخر اللوب
    return 0;                                         // ملقيناهوش
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ============================================================================
// [Functions] + [OS - REAL]
// ============================================================================

SystemSnapshot LinuxSystemMonitor::snapshot() {       // [Polymorphism] override
    SystemSnapshot s;                                 // النتيجة
    s.platformName = platformName();                  // الاسم
    s.isRealData = true;                              // حقيقية

    uint64_t idle = 0, total = 0;                // القراية الحالية
    if (readCpuTimes(idle, total)) {                  // نقرا
        if (m_prevTotal != 0 && total > m_prevTotal)  // لو فيه قراية قديمة
            s.cpuUsagePercent = 100.0 * (1.0 - double(idle - m_prevIdle) / double(total - m_prevTotal)); // نسبة الشغل
        m_prevIdle = idle;                            // نفتكر
        m_prevTotal = total;                          // نفتكر
    }                                                 // آخر الشرط
    uint64_t totalKb = readMemInfoKb("MemTotal:");      // الرامات الكلية
    uint64_t availKb = readMemInfoKb("MemAvailable:");  // المتاحة
    s.totalMemoryBytes = totalKb * 1024;              // بالبايت
    s.usedMemoryBytes = (totalKb - availKb) * 1024;   // المستخدمة
    s.memoryUsagePercent = totalKb ? 100.0 * (totalKb - availKb) / totalKb : 0.0; // النسبة
    long cpus = sysconf(_SC_NPROCESSORS_ONLN);        // [OS] عدد الأنوية الشغالة
    s.logicalCpuCount = cpus > 0 ? static_cast<uint32_t>(cpus) : 1; // على الأقل 1
    s.processCount = static_cast<uint32_t>(processes().size()); // عدد الـ processes
    return s;                                         // نرجع
}                                                     // آخر الفانكشن

vector<RealProcessInfo> LinuxSystemMonitor::processes() { // [Polymorphism] override
    vector<RealProcessInfo> list;                // النتيجة
    error_code ec;                               // للخطأ
    for (const auto& entry : filesystem::directory_iterator("/proc", ec)) { // نلف على /proc
        string dir = entry.path().filename().string(); // اسم الفولدر
        if (dir.empty() || !isdigit(static_cast<unsigned char>(dir[0]))) continue; // فولدرات الأرقام بس = processes
        ifstream status(entry.path() / "status"); // ملف حالة الـ process
        if (!status) continue;                        // ممكن تكون قفلت في النص
        RealProcessInfo p;                            // process
        p.pid = static_cast<uint32_t>(stoul(dir)); // الرقم من اسم الفولدر
        string line;                             // السطر
        while (getline(status, line)) {          // سطر سطر
            istringstream in(line);              // نقرا من السطر
            string key;                          // أول كلمة
            in >> key;                                // نقراها
            if (key == "Name:") in >> p.name;         // الاسم
            else if (key == "PPid:") in >> p.parentPid; // الأب
            else if (key == "Threads:") in >> p.threadCount; // الـ threads
            else if (key == "VmRSS:") { uint64_t kb = 0; in >> kb; p.workingSetBytes = kb * 1024; } // الذاكرة الفعلية
        }                                             // آخر اللوب
        list.push_back(p);                            // نضيفها
    }                                                 // آخر اللوب
    return list;                                      // نرجع
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace

#endif // __linux__                                   // آخر جزء لينكس
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/SystemMonitoring/SystemMonitorFactory.cpp
// ============================================================================
// ============================================================================
// SystemMonitorFactory.cpp
// [OS Module - System Monitoring] بيختار الـ monitor الحقيقي للنظام اللي بنعمله compile
// ============================================================================

namespace mds::os {                                   // namespace الـ OS

// [Functions] Factory: [OOP: Polymorphism] بيرجع pointer للـ interface وجواه الكلاس المناسب
unique_ptr<ISystemMonitor> createSystemMonitor() { // نعمل الـ monitor
#if defined(_WIN32)                                   // ويندوز
    return make_unique<WindowsSystemMonitor>();  // الهدف الأساسي
#elif defined(__linux__)                              // لينكس
    return make_unique<LinuxSystemMonitor>();    // التوسع للمستقبل
#else                                                 // أي حاجة تانية
    return make_unique<UnsupportedSystemMonitor>(); // بصراحة: مش مدعوم
#endif                                                // آخر الشرط
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/FileSystem/FileSystemService.cpp
// ============================================================================
// ============================================================================
// FileSystemService.cpp
// [OS Module - File System] التنفيذ
// ============================================================================


#include <filesystem>                                 // filesystem

// [Alias] الاختصار fs متعرّف فوق خلاص، فمش هنكرره تاني في نفس الملف الواحد

namespace mds::os {                                   // namespace الـ OS

namespace {                                           // حاجات داخلية
string permissionText(fs::perms p) {             // [Functions] صلاحيات زي `ls -l`
    auto bit = [p](fs::perms mask, char c) { return (p & mask) != fs::perms::none ? c : '-'; }; // lambda: الحرف لو البت موجود وإلا -
    string s;                                    // النتيجة
    s += bit(fs::perms::owner_read, 'r');  s += bit(fs::perms::owner_write, 'w');  s += bit(fs::perms::owner_exec, 'x');  // صاحب الملف
    s += bit(fs::perms::group_read, 'r');  s += bit(fs::perms::group_write, 'w');  s += bit(fs::perms::group_exec, 'x');  // الجروب
    s += bit(fs::perms::others_read, 'r'); s += bit(fs::perms::others_write, 'w'); s += bit(fs::perms::others_exec, 'x'); // الباقيين
    return s;                                         // "rwxr-xr-x"
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ============================================================================
// [Functions] + [OS - REAL]
// ============================================================================

FileSystemEntry FileSystemService::inspect(const string& utf8Path) const { // معلومات ملف
    namespace fu = mds::common::fileutil;             // اسم مختصر
    FileSystemEntry e;                                // النتيجة
    e.path = utf8Path;                                // المسار
    fs::path p = fu::fromUtf8(utf8Path);              // نحوله لمسار
    error_code ec;                               // للخطأ
    auto st = fs::status(p, ec);                      // [OS] نداء واحد بيجيب النوع والصلاحيات
    if (ec || !fs::exists(st)) return e;              // مش موجود: exists = false
    e.exists = true;                                  // موجود
    e.isDirectory = fs::is_directory(st);             // فولدر؟
    if (!e.isDirectory) e.sizeBytes = fs::file_size(p, ec); // الحجم للملفات بس
    e.lastModified = fu::lastWriteTime(p);            // آخر تعديل
    e.isHidden = fu::isHidden(p);                     // مستخبي؟
    e.isReadOnly = fu::isReadOnly(p);                 // read-only؟
    e.permissions = permissionText(st.permissions()); // الصلاحيات
    return e;                                         // نرجع
}                                                     // آخر الفانكشن

vector<FileSystemEntry> FileSystemService::listDirectory(const string& utf8Path) const { // محتويات فولدر
    vector<FileSystemEntry> list;                // النتيجة
    error_code ec;                               // للخطأ
    for (const auto& entry : fs::directory_iterator(mds::common::fileutil::fromUtf8(utf8Path), // [OS] نلف على الفولدر
                                                    fs::directory_options::skip_permission_denied, ec)) // ونعدي الممنوع
        list.push_back(inspect(mds::common::fileutil::toUtf8(entry.path()))); // نضيف معلومات كل عنصر
    return list;                                      // نرجع
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] OperatingSystem/OSManager.cpp
// ============================================================================
// ============================================================================
// OSManager.cpp
// [OS Module] تنفيذ الـ Facade
// ============================================================================


namespace mds::os {                                   // namespace الـ OS

// ============================================================================
// [Constructor] الترتيب في الـ initializer list بيمشي بترتيب تعريف الأعضاء في الكلاس
// ============================================================================
OSManager::OSManager()  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : m_monitor(createSystemMonitor()),                               // الـ monitor المناسب للنظام
      m_fileSystem(make_unique<FileSystemService>()),            // نظام الملفات
      m_memory(make_unique<MemoryManager>(1024ull * 1024 * 1024)), // 1 جيجا رامات محاكاة
      m_processes(make_unique<ProcessManager>(*m_memory)) {}     // بيعتمد على الذاكرة (فلازم تتعمل قبله)

// ============================================================================
// [Destructor] = default: الـ unique_ptr بيمسحوا كل حاجة لوحدهم بالترتيب العكسي (RAII)
// ============================================================================
OSManager::~OSManager() = default;                    // الـ processes تتمسح الأول، وبعدين الذاكرة... إلخ

// ============================================================================
// [Functions]
// ============================================================================
string OSManager::platformName() const { return m_monitor->platformName(); } // [Pointers] -> بتنادي فانكشن عن طريق pointer

void OSManager::stepProcessSimulation(int timeSlice) { // خطوة محاكاة
    // dynamic_cast بيتأكد وقت التشغيل إن الـ object فعلاً ProcessManager (step مش في الـ interface لأنها للمحاكاة بس)
    if (auto* pm = dynamic_cast<ProcessManager*>(m_processes.get())) pm->step(timeSlice); // [Polymorphism] تحويل آمن من الأب للابن
}                                                     // آخر الفانكشن

} // namespace mds::os                                // آخر الـ namespace

// ############################################################################
// ############################################################################
// ##                                                                        ##
// ##                  <<<  نهاية جزء الـ OOP (المنطق والكلاسات)  >>>         ##
// ##                                                                        ##
// ##  الجزء اللي جاي بعد كده هو GUI فقط (Qt)                                ##
// ##                                                                        ##
// ############################################################################
// ############################################################################
// ############################################################################
// ############################################################################
// ##                                                                        ##
// ##                 >>>  بداية جزء الـ GUI (واجهة Qt بس)  <<<              ##
// ##                                                                        ##
// ##  الجزء ده فيه كلاسات الواجهة والرسومات والربط بالـ OOP                ##
// ##  مفيش هنا منطق كشف أو محاكاة OS جديدة، بس استدعاء للكلاسات فوق        ##
// ##                                                                        ##
// ############################################################################
// ############################################################################
// ############################################################################
// ##  القسم الرابع: GUI - الواجهة بـ Qt 6                                  ##
// ##  كل كلاس واجهة بيورث من QWidget أو QMainWindow أو QObject             ##
// ##  وكل واحد فيه Q_OBJECT عشان الـ signals والـ slots                    ##
// ############################################################################

// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Common/Theme.h
// ============================================================================
// ============================================================================
// Theme.h
// [GUI] مكان واحد للألوان وملف الـ style (QSS)
// كل الصفحات بتاخد ألوانها من هنا عشان الشكل يفضل متناسق
// الثيم أبيض modern: خلفية فاتحة، كروت بيضا، ولون أساسي أزرق
// ============================================================================


#include <QColor>                                     // QColor
#include <QString>                                    // QString

class QApplication;                                   // forward declaration: بنقول إن الكلاس موجود من غير include كامل

namespace mds::gui {                                  // namespace الـ GUI

// ============================================================================
// [OOP: Class] كلاس كله static functions (مش محتاجين منه object)
// ============================================================================
class Theme {                                         // بداية الكلاس
public:                                               // العام
    static void apply(QApplication& app);             // [Functions] بيطبق Fusion style + الـ palette + ملف الـ QSS

    // ---------------- [Functions] الألوان الأساسية ----------------
    static QColor background() { return QColor("#F5F7FB"); }   // خلفية الشباك (أبيض مزرق خفيف)
    static QColor surface()    { return QColor("#FFFFFF"); }   // الكروت (أبيض)
    static QColor border()     { return QColor("#E6EAF2"); }   // الحدود
    static QColor accent()     { return QColor("#2563EB"); }   // اللون الأساسي (أزرق)
    static QColor blue()       { return QColor("#0EA5E9"); }   // أزرق سماوي
    static QColor text()       { return QColor("#0F172A"); }   // النص الغامق
    static QColor muted()      { return QColor("#64748B"); }   // النص الباهت
    static QColor success()    { return QColor("#059669"); }   // أخضر
    static QColor warning()    { return QColor("#D97706"); }   // برتقالي/أصفر غامق
    static QColor danger()     { return QColor("#E11D48"); }   // أحمر

    static QColor severityColor(common::Severity severity);   // Low=أخضر ... Critical=أحمر
    static QColor seriesColor(int index);                     // ألوان مختلفة للرسومات والـ Gantt
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Common/IconFactory.h
// ============================================================================
// ============================================================================
// IconFactory.h
// [GUI] بيرسم الأيقونات واللوجو بالكود (QPainter) وقت التشغيل
// فالبرنامج مش محتاج ملفات صور، والشكل واحد على أي جهاز
// ============================================================================

#include <QColor>                                     // QColor
#include <QIcon>                                      // QIcon

class QPainter;                                       // forward declaration بره الـ namespace عشان يبقى هو QPainter بتاع Qt

namespace mds::gui {                                  // namespace الـ GUI

// [Enums] أنواع الأيقونات (Logo = لوجو البرنامج الجديد الملون)
enum class IconType { Dashboard, Scan, Threat, Monitor, Scheduling, History, Settings, Shield, ShieldAlert, Folder, File, Logo };  // [Enums] أنواع الأيقونات، و Logo = اللوجو الجديد الملون

// ============================================================================
// [OOP: Class] كلاس static functions بس
// ============================================================================
class IconFactory {                                   // بداية الكلاس
public:                                               // العام
    static QIcon icon(IconType type, const QColor& color, int size = 64);       // [Functions] أيقونة بلون واحد
    static QIcon navIcon(IconType type);                                          // [Functions] رمادي عادي / أزرق لما تتختار
    static QPixmap pixmap(IconType type, const QColor& color, int size = 64);    // [Functions] الصورة نفسها
    static QPixmap logo(int size);                                                // [Functions] اللوجو الملون بالحجم المطلوب

private:                                              // المخفي
    static void paintLogo(QPainter& p);                // [Functions] بيرسم اللوجو على شبكة 64x64
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Common/Widgets.h
// ============================================================================
// ============================================================================
// Widgets.h
// [GUI] قطع صغيرة بنعيد استخدامها في كل الصفحات:
//   StatCard        - كارت رقم (عنوان، رقم كبير، سطر صغير، أيقونة ملونة)
//   SparklineWidget - رسم خطي لايف للـ CPU والرامات
//   MemoryMapWidget - شريط أفقي بيرسم بلوكات الذاكرة المحاكاة
//   helpers         - فانكشنز بتعمل كروت وعناوين وخانات جداول
// ============================================================================


#include <QFrame>                                     // QFrame
#include <QLabel>                                     // QLabel
#include <QTableWidgetItem>                           // خانة الجدول
#include <QVector>                                    // QVector
#include <QWidget>                                    // QWidget

class QVBoxLayout;                                    // forward declaration
class QTableWidget;                                   // forward declaration

namespace mds::gui {                                  // namespace الـ GUI

// ############################################################################
// ##  [OOP: Inheritance] كل widget هنا بيورث من widget بتاع Qt             ##
// ##  Q_OBJECT = ماكرو لازم لأي كلاس Qt عنده signals/slots أو meta info      ##
// ############################################################################

// ---------------------------------------------------------------------------
// StatCard: بيورث من QFrame
// ---------------------------------------------------------------------------
class StatCard : public QFrame {                      // [Inheritance] من QFrame
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    StatCard(const QString& title, IconType icon, const QColor& accent, QWidget* parent = nullptr); // [Constructor] العنوان والأيقونة واللون والأب
    void setValue(const QString& value);              // [Functions] الرقم الكبير
    void setSubtitle(const QString& text);            // [Functions] السطر الصغير تحته
private:                                              // المخفي
    QLabel* m_value = nullptr;                        // [Pointers] label الرقم (الأب Qt هو اللي بيمسحه)
    QLabel* m_subtitle = nullptr;                     // [Pointers] label السطر الصغير
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// SparklineWidget: بيورث من QWidget وبيرسم نفسه
// ---------------------------------------------------------------------------
class SparklineWidget : public QWidget {              // [Inheritance] من QWidget
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit SparklineWidget(const QColor& color, QWidget* parent = nullptr); // [Constructor] لون الخط
    void addValue(double percent);                    // [Functions] نضيف قراية 0..100 ونعيد الرسم
    void setTitle(const QString& title) { m_title = title; update(); } // [Setter] العنوان، و update() بتطلب إعادة رسم
    QSize sizeHint() const override { return {320, 140}; } // [Polymorphism] override: الحجم المقترح
protected:                                            // للأبناء
    void paintEvent(QPaintEvent* event) override;     // [Polymorphism] override: Qt بتناديها لما تحتاج ترسم
private:                                              // المخفي
    QVector<double> m_values;                         // آخر القرايات
    QColor m_color;                                   // لون الخط
    QString m_title;                                  // العنوان
    static constexpr int kMaxSamples = 60;            // أقصى عدد قرايات معروضة
};                                                    // آخر الكلاس

// ---------------------------------------------------------------------------
// MemoryMapWidget: بيورث من QWidget وبيرسم خريطة الذاكرة
// ---------------------------------------------------------------------------
class MemoryMapWidget : public QWidget {              // [Inheritance] من QWidget
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit MemoryMapWidget(QWidget* parent = nullptr); // [Constructor]
    void setBlocks(const vector<os::MemoryBlock>& blocks, uint64_t total); // [Functions] البلوكات الجديدة
    QSize sizeHint() const override { return {600, 70}; } // [Polymorphism] الحجم المقترح
protected:                                            // للأبناء
    void paintEvent(QPaintEvent* event) override;     // [Polymorphism] الرسم
private:                                              // المخفي
    vector<os::MemoryBlock> m_blocks;            // البلوكات
    uint64_t m_total = 1;                        // الحجم الكلي (1 عشان القسمة)
};                                                    // آخر الكلاس

// ############################################################################
// ##  [Functions] فانكشنز مساعدة                                            ##
// ############################################################################
QFrame* makeCard(QWidget* parent = nullptr, const QString& objectName = "Card"); // كارت أبيض بحواف دايرية
QLabel* makeLabel(const QString& text, const QString& objectName, QWidget* parent = nullptr); // label بستايل
QTableWidgetItem* makeItem(const QString& text, Qt::Alignment align = Qt::AlignLeft | Qt::AlignVCenter); // خانة نص read-only
QTableWidgetItem* makeNumberItem(double value, int decimals = 0);  // خانة رقم (بتترتب كأرقام)
void setupTable(QTableWidget* table, const QStringList& headers);  // شكل وسلوك الجداول الموحد
QString toQ(const string& text);                               // string (UTF-8) -> QString

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Common/GanttChartWidget.h
// ============================================================================
// ============================================================================
// GanttChartWidget.h
// [GUI] + [OS] Gantt chart مرسوم بالكود لنتيجة جدولة محاكاة (os::ScheduleResult)
// كل process ليها لون ثابت، ووقت الـ IDLE بيترسم مخطط، وتحت كل حد بين
// عمودين بيتكتب الوقت
// ============================================================================


#include <QMap>                                       // QMap للألوان
#include <QWidget>                                    // QWidget

namespace mds::gui {                                  // namespace الـ GUI

// [OOP: Inheritance] بيورث من QWidget
class GanttChartWidget : public QWidget {             // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit GanttChartWidget(QWidget* parent = nullptr); // [Constructor]
    void setSchedule(const vector<os::GanttSlice>& slices); // [Functions] نعرض جدولة جديدة
    void clear();                                     // [Functions] نفضي الرسم
    QSize sizeHint() const override { return {700, 120}; }        // [Polymorphism] الحجم المقترح
    QSize minimumSizeHint() const override { return {300, 110}; } // [Polymorphism] أقل حجم
protected:                                            // للأبناء
    void paintEvent(QPaintEvent* event) override;     // [Polymorphism] الرسم
private:                                              // المخفي
    QColor colorFor(const QString& processId);        // [Functions] لون ثابت لكل process
    vector<os::GanttSlice> m_slices;             // الأعمدة
    QMap<QString, QColor> m_colors;                   // process -> لون
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Integration/ScanWorker.h
// ============================================================================
// ============================================================================
// ScanWorker.h
// [GUI - Integration] الكوبري بين الـ Core (اللي مفيهوش Qt) والـ GUI (Adapter pattern)
// عايش في QThread في الخلفية، وبيعمل implement لـ common::IScanObserver
// وبيحول كل نداء من الـ Core لـ Qt signal. الـ signals بتعدي بين الـ threads
// بأمان عن طريق queued connections، فالواجهة عمرها ما بتهنج وقت الفحص
// ============================================================================


#include <QElapsedTimer>                              // تايمر لتقليل الـ signals
#include <QMetaType>                                  // تسجيل الأنواع
#include <QObject>                                    // QObject
#include <QString>                                    // QString

Q_DECLARE_METATYPE(mds::common::ThreatInfo)           // بنعرف Qt بالنوع ده عشان يعدي في signal بين threads
Q_DECLARE_METATYPE(mds::common::ScanResult)           // ونفس الكلام للنتيجة

namespace mds::gui {                                  // namespace الـ GUI

// ############################################################################
// ##  [OOP: Multiple Inheritance] بيورث من كلاسين:                         ##
// ##   QObject       -> عشان signals و threads بتاعة Qt                      ##
// ##   IScanObserver -> عشان السكانر يقدر يكلمه (Polymorphism)               ##
// ############################################################################
class ScanWorker : public QObject, public common::IScanObserver { // وراثة متعددة
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit ScanWorker(core::MalwareScanner& scanner, QObject* parent = nullptr); // [Constructor] بياخد السكانر

    void runScan(const core::ScanRequest& request);   // [Functions] بتشتغل جوه الـ worker thread

    // ---------------- [OOP: Polymorphism] تنفيذ IScanObserver (الـ Core بيناديها من الـ worker thread) ----------------
    void onScanStarted(size_t totalFiles) override;                 // البداية
    void onFileScanned(const string& path, size_t index, size_t total) override; // التقدم
    void onThreatFound(const common::ThreatInfo& threat) override;       // تهديد
    void onScanFinished(const common::ScanResult& result) override;     // النهاية

signals:                                              // [GUI] الـ signals = رسايل بتتبعت لأي حد متوصل
    void scanStarted(int totalFiles);                 // بدأ
    void progress(int index, int total, const QString& currentFile); // اتقدم
    void threatFound(const mds::common::ThreatInfo& threat); // لقى تهديد
    void finished(const mds::common::ScanResult& result);   // خلص

private:                                              // المخفي
    core::MalwareScanner& m_scanner;                  // [References] السكانر
    QElapsedTimer m_throttle;                         // بيحدد الـ progress لحوالي 30 مرة في الثانية
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Integration/AppController.h
// ============================================================================
// ============================================================================
// AppController.h
// [GUI - Integration] طبقة الربط (Phase 7). ده الكلاس الوحيد في الـ GUI
// اللي بيعمل objects من الـ Core والـ OS؛ الصفحات بتكلم الـ controller بس
// ومش بتكلم بعض
//   - بيملك DetectionEngine و MalwareScanner و ScanHistory  (Core)
//   - بيملك OSManager (موديول الـ OS، عن طريق IOSManager)
//   - بيشغل الفحص في QThread في الخلفية عن طريق ScanWorker
//   - بيحفظ ويقرا AppSettings بـ QSettings
//   - بيشيل "آخر الأنشطة" للداشبورد
// ============================================================================


#include <QDateTime>                                  // الوقت
#include <QObject>                                    // QObject
#include <QStringList>                                // لستة نصوص
#include <QThread>                                    // الـ thread
#include <QVector>                                    // QVector
#include <memory>                                     // smart pointers
#include <optional>                                   // optional

namespace mds::gui {                                  // namespace الـ GUI

// [OOP: Struct] نشاط واحد في الداشبورد
struct ActivityEntry {                                // بداية الـ struct
    QDateTime time;                                   // امتى
    QString text;                                     // إيه اللي حصل
    QString level;                                    // "info" أو "success" أو "warning" أو "danger"
};                                                    // آخر الـ struct

// ============================================================================
// [OOP: Inheritance + Composition] بيورث من QObject وجواه كل مكونات البرنامج
// ============================================================================
class AppController : public QObject {                // [Inheritance] من QObject
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    // ---------------- [Constructor] ----------------
    explicit AppController(QObject* parent = nullptr); // بيعمل كل حاجة ويشغل الـ thread

    // ---------------- [Destructor] ----------------
    ~AppController() override;                        // بيوقف الـ worker thread بنضافة قبل ما الأعضاء تتمسح

    // ---------------- [Functions] الفحص ----------------
    bool startScan(common::ScanType type, const QStringList& customPaths = {}); // يبدأ فحص
    void stopScan();                                  // يوقف الفحص
    bool isScanning() const { return m_scanning; }    // شغال؟
    const QVector<common::ThreatInfo>& currentThreats() const { return m_currentThreats; } // تهديدات الفحص الحالي (لايف)
    optional<common::ScanResult> lastResult() const; // آخر نتيجة
    QStringList targetsFor(common::ScanType type) const;  // الفولدرات اللي نوع الفحص ده هيغطيها

    // ---------------- [Functions] الـ history والتقارير ----------------
    vector<common::ScanResult> history() const { return m_history.all(); }          // كل الفحوصات
    size_t totalFilesScanned() const { return m_history.totalFilesScanned(); }       // مجموع الملفات
    size_t totalThreats() const { return m_history.totalThreats(); }                 // مجموع التهديدات
    bool exportReport(const QString& scanId, const QString& filePath);                   // تصدير تقرير
    void clearHistory();                                                                  // مسح الـ history

    // ---------------- [Functions] الإعدادات والداتابيز ----------------
    const common::AppSettings& settings() const { return m_settings; }        // الإعدادات الحالية
    void updateSettings(const common::AppSettings& settings);                 // يحفظ ويطبق
    static common::AppSettings defaultSettings() { return {}; }               // الإعدادات الافتراضية
    QString databaseSummary() const;                                          // ملخص الداتابيز
    int databaseEntryCount() const { return static_cast<int>(m_engine.database().totalEntries()); } // عدد الـ entries
    void reloadDatabase();                                                    // يعيد تحميل الداتابيز
    QStringList enabledTechniques() const;                                    // أسماء التقنيات الشغالة
    int generateSafeSamples(const QString& folder);                           // يعمل العينات ويرجع عددها

    // ---------------- [Functions] موديول الـ OS ----------------
    os::IOSManager& osManager() { return m_os; }      // [Polymorphism] بنرجع الـ interface بس مش الكلاس الحقيقي
    void stepProcessSimulation(int timeSlice) { m_os.stepProcessSimulation(timeSlice); } // خطوة محاكاة

    // ---------------- [Functions] الأنشطة ----------------
    const QVector<ActivityEntry>& activity() const { return m_activity; } // اللستة
    void logActivity(const QString& text, const QString& level = "info"); // نضيف نشاط

signals:                                              // [GUI] الـ signals اللي الصفحات بتسمعها
    void scanStarted(mds::common::ScanType type, int totalFiles);        // الفحص بدأ
    void scanProgress(int index, int total, const QString& currentFile); // تقدم
    void threatDetected(const mds::common::ThreatInfo& threat);          // تهديد جديد
    void scanFinished(const mds::common::ScanResult& result);            // خلص
    void historyChanged();                                               // الـ history اتغير
    void settingsChanged();                                              // الإعدادات اتغيرت
    void databaseChanged();                                              // الداتابيز اتغيرت
    void activityAdded(const mds::gui::ActivityEntry& entry);            // نشاط جديد

private slots:                                        // [GUI] slots = فانكشنز بتستقبل signals
    void handleWorkerStarted(int totalFiles);                        // الـ worker بدأ
    void handleWorkerThreat(const mds::common::ThreatInfo& threat);  // الـ worker لقى تهديد
    void handleWorkerFinished(const mds::common::ScanResult& result); // الـ worker خلص

private:                                              // المخفي
    void loadSettings();                              // [Functions] QSettings -> m_settings
    void saveSettings() const;                        // [Functions] m_settings -> QSettings
    static QString dataDirectory();                   // [Functions] فولدر %APPDATA%/<org>/<app>

    core::DetectionEngine m_engine;                   // لازم قبل السكانر لأنه بيعتمد عليه
    core::MalwareScanner m_scanner;                   // السكانر
    core::ScanHistory m_history;                      // الـ history
    os::OSManager m_os;                               // موديول الـ OS
    common::AppSettings m_settings;                   // الإعدادات

    QThread m_scanThread;                             // thread الخلفية للفحص
    ScanWorker* m_worker = nullptr;                   // [Pointers] الـ worker عايش جوه m_scanThread
    bool m_scanning = false;                          // فيه فحص شغال؟
    common::ScanType m_currentType = common::ScanType::Quick; // نوع الفحص الحالي
    QVector<common::ThreatInfo> m_currentThreats;     // تهديدات الفحص الحالي
    QVector<ActivityEntry> m_activity;                // الأنشطة
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace

Q_DECLARE_METATYPE(mds::gui::ActivityEntry)           // نعرف Qt بالنوع ده
Q_DECLARE_METATYPE(mds::common::ScanType)             // ونفس الكلام
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Dashboard/DashboardPage.h
// ============================================================================
// ============================================================================
// DashboardPage.h
// [GUI - Page] الصفحة الرئيسية: حالة الحماية، كروت الأرقام (الملفات،
// التهديدات، آخر فحص، الداتابيز)، آخر الأنشطة، وملخص الأمان
// (التقنيات الشغالة + حالة موديول الـ OS)
// ============================================================================

#include <QWidget>                                    // QWidget

class QLabel;                                         // forward declarations
class QListWidget;                                    // عشان نقلل الـ includes
class QPushButton;                                    // في الهيدر

namespace mds::gui {                                  // namespace الـ GUI

class AppController;                                  // forward declaration
class StatCard;                                       // forward declaration
struct ActivityEntry;                                 // forward declaration

// [OOP: Inheritance] الصفحة بتورث من QWidget
class DashboardPage : public QWidget {                // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit DashboardPage(AppController& controller, QWidget* parent = nullptr); // [Constructor] بيبني الصفحة كلها

signals:                                              // [GUI] signals للـ MainWindow
    void quickScanRequested();                        // اليوزر داس Quick Scan
    void openThreatsRequested();                      // اليوزر عايز يشوف التهديدات

public slots:                                         // [GUI] slots
    void refresh();                                   // يقرا كل حاجة تاني من الـ controller

private:                                              // المخفي
    void addActivityItem(const ActivityEntry& entry, bool atTop); // [Functions] يضيف نشاط للستة

    AppController& m_controller;                      // [References] الـ controller
    QLabel* m_heroIcon = nullptr;                     // [Pointers] أيقونة الحالة الكبيرة
    QLabel* m_heroTitle = nullptr;                    // عنوان الحالة
    QLabel* m_heroText = nullptr;                     // شرح الحالة
    QPushButton* m_heroButton = nullptr;              // زرار الحالة
    StatCard* m_filesCard = nullptr;                  // كارت الملفات
    StatCard* m_threatsCard = nullptr;                // كارت التهديدات
    StatCard* m_lastScanCard = nullptr;               // كارت آخر فحص
    StatCard* m_databaseCard = nullptr;               // كارت الداتابيز
    QListWidget* m_activityList = nullptr;            // لستة الأنشطة
    QLabel* m_techniquesLabel = nullptr;              // التقنيات الشغالة
    QLabel* m_osLabel = nullptr;                      // حالة الـ OS
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/ScanCenter/ScanCenterPage.h
// ============================================================================
// ============================================================================
// ScanCenterPage.h
// [GUI - Page] مركز الفحص: اختيار Quick / Full / Custom، إدارة الأماكن
// المخصصة، Start / Stop، شريط التقدم اللايف، العدادات، وسجل لايف
// ============================================================================


#include <QElapsedTimer>                              // تايمر المدة
#include <QStringList>                                // لستة نصوص
#include <QWidget>                                    // QWidget

class QButtonGroup;                                   // forward declarations
class QLabel;                                         //
class QListWidget;                                    //
class QPlainTextEdit;                                 //
class QProgressBar;                                   //
class QPushButton;                                    //
class QTimer;                                         //

namespace mds::gui {                                  // namespace الـ GUI

class AppController;                                  // forward declaration

// [OOP: Inheritance] من QWidget
class ScanCenterPage : public QWidget {               // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit ScanCenterPage(AppController& controller, QWidget* parent = nullptr); // [Constructor]

public slots:                                         // [GUI] slots عامة
    void startQuickScan();                            // زرار الداشبورد بيناديها

private slots:                                        // [GUI] slots خاصة
    void startSelectedScan();                         // زرار Start
    void onScanStarted(int totalFiles);               // الفحص بدأ
    void onProgress(int index, int total, const QString& file); // تقدم
    void onThreat(const mds::common::ThreatInfo& threat); // تهديد
    void onFinished(const mds::common::ScanResult& result); // خلص
    void updateTargetsPreview();                      // تحديث لستة الأماكن

private:                                              // المخفي
    void setScanningUi(bool scanning);                // [Functions] تفعيل/تعطيل الزراير
    void appendLog(const QString& text, const QString& color = QString()); // [Functions] سطر في السجل
    common::ScanType selectedType() const;            // [Functions] النوع المختار

    AppController& m_controller;                      // [References] الـ controller
    QButtonGroup* m_typeGroup = nullptr;              // [Pointers] جروب أنواع الفحص
    QListWidget* m_targets = nullptr;                 // لستة الأماكن
    QPushButton* m_addFolder = nullptr;               // زرار إضافة فولدر
    QPushButton* m_addFile = nullptr;                 // زرار إضافة ملف
    QPushButton* m_removeTarget = nullptr;            // زرار الحذف
    QLabel* m_targetsHint = nullptr;                  // تلميح
    QPushButton* m_startButton = nullptr;             // Start
    QPushButton* m_stopButton = nullptr;              // Stop
    QProgressBar* m_progress = nullptr;               // شريط التقدم
    QLabel* m_currentFile = nullptr;                  // الملف الحالي
    QLabel* m_filesLabel = nullptr;                   // عداد الملفات
    QLabel* m_threatsLabel = nullptr;                 // عداد التهديدات
    QLabel* m_elapsedLabel = nullptr;                 // المدة
    QPlainTextEdit* m_log = nullptr;                  // السجل
    QTimer* m_clock = nullptr;                        // تايمر كل ثانية
    QElapsedTimer m_elapsed;                          // بيعد المدة
    int m_threatCount = 0;                            // عدد التهديدات
    QStringList m_customTargets;                      // الأماكن المخصصة (بتتفتكر حتى لو اخترنا نوع تاني)
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/ThreatCenter/ThreatCenterPage.h
// ============================================================================
// ============================================================================
// ThreatCenterPage.h
// [GUI - Page] مركز التهديدات: جدول بالتهديدات (الاسم، الخطورة، التقنية،
// الملف، الوقت) مع فلتر بالخطورة والمصدر، بحث بالنص، ولوحة تفاصيل
// بتشرح ليه كل ملف اتكشف
// ============================================================================


#include <QVector>                                    // QVector
#include <QWidget>                                    // QWidget

class QComboBox;                                      // forward declarations
class QLabel;                                         //
class QLineEdit;                                      //
class QPushButton;                                    //
class QTableWidget;                                   //
class QTextBrowser;                                   //

namespace mds::gui {                                  // namespace الـ GUI

class AppController;                                  // forward declaration
class StatCard;                                       // forward declaration

// [OOP: Inheritance] من QWidget
class ThreatCenterPage : public QWidget {             // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit ThreatCenterPage(AppController& controller, QWidget* parent = nullptr); // [Constructor]

public slots:                                         // [GUI] slots عامة
    void reload();                                    // يعيد بناء اللستة من المصدر المختار

private slots:                                        // [GUI] slots خاصة
    void applyFilter();                               // يطبق الفلتر والبحث
    void showDetails();                               // يعرض تفاصيل الصف المختار

private:                                              // المخفي
    void appendRow(const common::ThreatInfo& threat, int sourceIndex); // [Functions] صف جديد
    void updateCounters();                            // [Functions] كروت العدد

    AppController& m_controller;                      // [References] الـ controller
    QComboBox* m_source = nullptr;                    // [Pointers] آخر فحص / كل الـ history
    QComboBox* m_severityFilter = nullptr;            // فلتر الخطورة
    QLineEdit* m_search = nullptr;                    // البحث
    QTableWidget* m_table = nullptr;                  // الجدول
    QTextBrowser* m_details = nullptr;                // التفاصيل
    QPushButton* m_openLocation = nullptr;            // افتح مكان الملف
    QPushButton* m_copyPath = nullptr;                // انسخ المسار
    StatCard* m_criticalCard = nullptr;               // كارت Critical
    StatCard* m_highCard = nullptr;                   // كارت High
    StatCard* m_mediumCard = nullptr;                 // كارت Medium
    StatCard* m_lowCard = nullptr;                    // كارت Low
    QVector<common::ThreatInfo> m_threats;            // الداتا اللي ورا صفوف الجدول
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/SystemMonitor/SystemMonitorPage.h
// ============================================================================
// ============================================================================
// SystemMonitorPage.h
// [GUI - Page] + [OS] مراقب النظام، فيه 3 تابات منفصلين بوضوح:
//   1) Real System        - CPU و رامات و processes حقيقية (Windows API)
//   2) Process Simulation - محاكاة: جدول PCB + الـ 5 حالات
//   3) Memory Simulation  - محاكاة: حجز First/Best/Worst-Fit
// كل تاب فيه شريط بيقول الداتا حقيقية ولا محاكاة
// الـ GUI بتستخدم interfaces الـ IOSManager بس (مش الكلاسات الحقيقية)
// ============================================================================

#include <QWidget>                                    // QWidget

class QCheckBox;                                      // forward declarations
class QComboBox;                                      //
class QLabel;                                         //
class QLineEdit;                                      //
class QListWidget;                                    //
class QSpinBox;                                       //
class QTableWidget;                                   //
class QTimer;                                         //

namespace mds::gui {                                  // namespace الـ GUI

class AppController;                                  // forward declarations
class MemoryMapWidget;                                //
class SparklineWidget;                                //
class StatCard;                                       //

// [OOP: Inheritance] من QWidget
class SystemMonitorPage : public QWidget {            // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit SystemMonitorPage(AppController& controller, QWidget* parent = nullptr); // [Constructor]

protected:                                            // للأبناء
    void showEvent(QShowEvent* event) override;       // [Polymorphism] الصفحة ظهرت: نشغل التايمر
    void hideEvent(QHideEvent* event) override;       // [Polymorphism] الصفحة اختفت: نوقفه

private slots:                                        // [GUI] slots
    void refreshRealData();                           // التايمر: CPU/رامات/processes
    void refreshProcessList();                        // جدول الـ processes الحقيقية
    void refreshSimulation();                         // جدول الـ PCB والسجل وخريطة الذاكرة

private:                                              // المخفي
    QWidget* buildRealTab();                          // [Functions] تاب الحقيقي
    QWidget* buildProcessTab();                       // [Functions] تاب محاكاة الـ processes
    QWidget* buildMemoryTab();                        // [Functions] تاب محاكاة الذاكرة

    AppController& m_controller;                      // [References] الـ controller
    QTimer* m_realTimer = nullptr;                    // [Pointers] تايمر الداتا الحقيقية
    QTimer* m_simTimer = nullptr;                     // تايمر الـ Auto-run
    int m_tick = 0;                                   // عداد التحديثات

    // ---- التاب الحقيقي ----
    StatCard* m_cpuCard = nullptr;                    // CPU
    StatCard* m_memCard = nullptr;                    // رامات
    StatCard* m_procCard = nullptr;                   // عدد processes
    StatCard* m_platformCard = nullptr;               // النظام
    SparklineWidget* m_cpuGraph = nullptr;            // رسم الـ CPU
    SparklineWidget* m_memGraph = nullptr;            // رسم الرامات
    QTableWidget* m_processTable = nullptr;           // جدول الـ processes
    QLineEdit* m_processFilter = nullptr;             // فلتر

    // ---- تاب محاكاة الـ processes ----
    QLineEdit* m_procName = nullptr;                  // الاسم
    QSpinBox* m_procPriority = nullptr;               // الأولوية
    QSpinBox* m_procBurst = nullptr;                  // الـ burst
    QSpinBox* m_procMemory = nullptr;                 // الذاكرة
    QSpinBox* m_timeSlice = nullptr;                  // الـ time slice
    QCheckBox* m_autoRun = nullptr;                   // تشغيل تلقائي
    QTableWidget* m_pcbTable = nullptr;               // جدول الـ PCB
    QListWidget* m_transitionLog = nullptr;           // سجل الانتقالات
    int m_processCounter = 1;                         // عشان نقترح اسم

    // ---- تاب محاكاة الذاكرة ----
    QComboBox* m_strategy = nullptr;                  // الاستراتيجية
    MemoryMapWidget* m_memoryMap = nullptr;           // الخريطة
    QTableWidget* m_blockTable = nullptr;             // جدول البلوكات
    QLabel* m_memoryStatus = nullptr;                 // الملخص
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/SchedulingView/SchedulingPage.h
// ============================================================================
// ============================================================================
// SchedulingPage.h
// [GUI - Page] + [OS] لوحة جدولة المعالج (محاكاة):
//   اختيار الخوارزمية، الـ time quantum، جدول processes بيتعدل،
//   Gantt chart، أرقام كل process، المتوسطات، وجدول مقارنة لكل الخوارزميات
//   بيستخدم os::SchedulerFactory و ICPUScheduler بس
// ============================================================================


#include <QWidget>                                    // QWidget

class QComboBox;                                      // forward declarations
class QLabel;                                         //
class QSpinBox;                                       //
class QTableWidget;                                   //

namespace mds::gui {                                  // namespace الـ GUI

class GanttChartWidget;                               // forward declarations
class StatCard;                                       //

// [OOP: Inheritance] من QWidget
class SchedulingPage : public QWidget {               // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit SchedulingPage(QWidget* parent = nullptr); // [Constructor]

private slots:                                        // [GUI] slots
    void runSimulation();                             // تشغيل المحاكاة
    void compareAll();                                // مقارنة كل الخوارزميات
    void addProcessRow(int arrival = 0, int burst = 4, int priority = 1); // صف جديد (بقيم افتراضية)
    void removeSelectedRow();                         // حذف صف
    void loadExample();                               // مثال الكتاب
    void randomize();                                 // داتا عشوائية
    void updateQuantumState();                        // الـ quantum للـ RR بس

private:                                              // المخفي
    bool readProcesses(vector<os::SchedulingProcess>& out); // [Functions] نقرا الجدول ونتأكد منه
    void showResult(const os::ScheduleResult& result); // [Functions] نعرض النتيجة

    QComboBox* m_algorithm = nullptr;                 // [Pointers] الخوارزمية
    QSpinBox* m_quantum = nullptr;                    // الـ quantum
    QTableWidget* m_inputTable = nullptr;             // جدول الدخل
    GanttChartWidget* m_gantt = nullptr;              // الـ Gantt
    QTableWidget* m_metricsTable = nullptr;           // الأرقام
    QTableWidget* m_compareTable = nullptr;           // المقارنة
    StatCard* m_avgWaiting = nullptr;                 // متوسط الانتظار
    StatCard* m_avgTurnaround = nullptr;              // متوسط الـ turnaround
    StatCard* m_avgResponse = nullptr;                // متوسط الـ response
    StatCard* m_utilization = nullptr;                // نسبة الشغل
    QLabel* m_algorithmLabel = nullptr;               // عنوان الـ Gantt
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/History/ScanHistoryPage.h
// ============================================================================
// ============================================================================
// ScanHistoryPage.h
// [GUI - Page] سجل الفحوصات: كل فحص قديم (التاريخ، النوع، الملفات،
// التهديدات، المدة، الحالة)، ملخص الفحص المختار، وتصدير التقرير (HTML/CSV/TXT)
// ============================================================================

#include <QWidget>                                    // QWidget

class QPushButton;                                    // forward declarations
class QTableWidget;                                   //
class QTextBrowser;                                   //

namespace mds::gui {                                  // namespace الـ GUI

class AppController;                                  // forward declaration

// [OOP: Inheritance] من QWidget
class ScanHistoryPage : public QWidget {              // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit ScanHistoryPage(AppController& controller, QWidget* parent = nullptr); // [Constructor]

public slots:                                         // [GUI] slots عامة
    void reload();                                    // نعيد ملا الجدول

private slots:                                        // [GUI] slots خاصة
    void showSelected();                              // ملخص المختار
    void exportSelected();                            // تصدير
    void clearAll();                                  // مسح الكل

private:                                              // المخفي
    QString selectedId() const;                       // [Functions] الـ ID بتاع الصف المختار

    AppController& m_controller;                      // [References] الـ controller
    QTableWidget* m_table = nullptr;                  // [Pointers] الجدول
    QTextBrowser* m_summary = nullptr;                // الملخص
    QPushButton* m_export = nullptr;                  // تصدير
    QPushButton* m_clear = nullptr;                   // مسح
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/FileManager/FileManagerPage.h
// ============================================================================
// ============================================================================
// FileManagerPage.h
// [GUI - Page] + [OS] إدارة ملفات حقيقية: بنتصفح الدريبات والفولدرات
// ونقرا بيانات كل ملف من الـ OS نفسه (QFileInfo / QDir / QStorageInfo)
// مفيش محاكاة هنا، ومفيش تشغيل لأي ملف.
// ============================================================================

#include <QWidget>                                    // QWidget

class QComboBox;                                      // forward declarations
class QLabel;                                         //
class QLineEdit;                                      //
class QTableWidget;                                   //

namespace mds::gui {                                  // namespace الـ GUI

// [OOP: Inheritance] من QWidget
class FileManagerPage : public QWidget {              // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit FileManagerPage(QWidget* parent = nullptr); // [Constructor]

private slots:                                        // [GUI] slots
    void chooseDirectory();                           // نختار فولدر من الـ OS
    void goUp();                                      // نطلع فولدر لفوق
    void goHome();                                    // نروح فولدر اليوزر
    void reload();                                    // نعيد قراية الفولدر
    void navigateToTypedPath();                       // المسار المكتوب في الخانة
    void driveChanged(int index);                     // تغيير الدرايف
    void showSelection();                             // نعرض بيانات المختار
    void openSelectedLocation();                      // نفتح مكان الملف في الـ Explorer
    void copySelectedPath();                          // ننسخ المسار
    void createFolder();                              // فولدر جديد
    void renameSelected();                            // نغير اسم المختار
    void deleteSelected();                            // ننقل المختار للسلة

private:                                              // المخفي
    void fillDrives();                                // نقرا الدريبات من الـ OS
    void loadDirectory(const QString& path);          // نقرا فولدر ونعرضه
    void updateDetails(const QString& path);          // بيانات العنصر المختار
    void updateDiskInfo(const QString& path);         // مساحة الدريْف
    void selectRowForPath(const QString& path);       // نختار صف بمساره
    QString selectedPath() const;                     // مسار الصف المختار

    QComboBox* m_driveCombo = nullptr;                // [Pointers] الدريبات
    QLineEdit* m_pathEdit = nullptr;                  // المسار الحالي
    QTableWidget* m_table = nullptr;                  // جدول الملفات
    QLabel* m_details = nullptr;                      // تفاصيل العنصر
    QLabel* m_diskLabel = nullptr;                    // مساحة الدريْف
    QLabel* m_summaryLabel = nullptr;                 // ملخص الفولدر
    QLabel* m_statusLabel = nullptr;                  // حالة آخر عملية
    QString m_currentPath;                            // المسار الحالي
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/Settings/SettingsPage.h
// ============================================================================
// ============================================================================
// SettingsPage.h
// [GUI - Page] الإعدادات: تفضيلات الفحص، خيارات الكشف، معلومات الداتابيز،
// مولد العينات الآمنة، ومعلومات البرنامج
// بيعدل نسخة من AppSettings ويديها للـ controller لما ندوس Save
// ============================================================================


#include <QWidget>                                    // QWidget

class QCheckBox;                                      // forward declarations
class QLabel;                                         //
class QLineEdit;                                      //
class QSlider;                                        //
class QSpinBox;                                       //

namespace mds::gui {                                  // namespace الـ GUI

class AppController;                                  // forward declaration

// [OOP: Inheritance] من QWidget
class SettingsPage : public QWidget {                 // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit SettingsPage(AppController& controller, QWidget* parent = nullptr); // [Constructor]

private slots:                                        // [GUI] slots
    void loadFromController();                        // الإعدادات -> الخانات
    void save();                                      // الخانات -> الإعدادات
    void restoreDefaults();                           // الافتراضي
    void generateSamples();                           // العينات الآمنة

private:                                              // المخفي
    void showSettings(const common::AppSettings& s);  // [Functions] نعرض إعدادات في الخانات

    AppController& m_controller;                      // [References] الـ controller
    QCheckBox* m_recursive = nullptr;                 // [Pointers] فرعي
    QSpinBox* m_maxSize = nullptr;                    // الحد
    QCheckBox* m_skipLarge = nullptr;                 // تجاهل الكبير
    QLineEdit* m_excluded = nullptr;                  // الاستثناءات
    QCheckBox* m_hash = nullptr;                      // الهاش
    QCheckBox* m_signature = nullptr;                 // السيجنتشر
    QCheckBox* m_heuristic = nullptr;                 // الهيوريستك
    QCheckBox* m_fileType = nullptr;                  // نوع الملف
    QCheckBox* m_metadata = nullptr;                  // الخصائص
    QSlider* m_threshold = nullptr;                   // الحد
    QLabel* m_thresholdLabel = nullptr;               // قيمة الحد
    QLabel* m_databaseLabel = nullptr;                // ملخص الداتابيز
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [CLASSES / DECLARATIONS] GUI/MainWindow.h
// ============================================================================
// ============================================================================
// MainWindow.h
// [GUI] الشباك الرئيسي: سايد بار على الشمال + شريط فوق + الصفحات
// بيعمل كل الصفحات ويديلهم نفس الـ AppController
// ============================================================================

#include <QMainWindow>                                // QMainWindow

class QButtonGroup;                                   // forward declarations
class QLabel;                                         //
class QStackedWidget;                                 //

namespace mds::gui {                                  // namespace الـ GUI

class AppController;                                  // forward declarations
class ScanCenterPage;                                 //

// [OOP: Inheritance] بيورث من QMainWindow
class MainWindow : public QMainWindow {               // بداية الكلاس
    Q_OBJECT                                          // ماكرو Qt
public:                                               // العام
    explicit MainWindow(AppController& controller, QWidget* parent = nullptr); // [Constructor] بيبني الشباك كله

protected:                                            // للأبناء
    void closeEvent(QCloseEvent* event) override;     // [Polymorphism] بيسأل لو فيه فحص شغال قبل القفل

private:                                              // المخفي
    enum Page { DashboardIdx, ScanIdx, ThreatsIdx, MonitorIdx, FileManagerIdx, SchedulingIdx, HistoryIdx, SettingsIdx }; // [Enums] أرقام الصفحات

    QWidget* buildSidebar();                          // [Functions] السايد بار
    QWidget* buildTopBar();                           // [Functions] الشريط اللي فوق
    void switchTo(int index);                         // [Functions] ننقل لصفحة
    void setScanStatus(const QString& text, bool scanning); // [Functions] حالة الفحص فوق

    AppController& m_controller;                      // [References] الـ controller
    QStackedWidget* m_stack = nullptr;                // [Pointers] الصفحات فوق بعض
    QButtonGroup* m_nav = nullptr;                    // زراير السايد بار
    QLabel* m_title = nullptr;                        // عنوان الصفحة
    QLabel* m_subtitle = nullptr;                     // الشرح تحته
    QLabel* m_statusPill = nullptr;                   // حالة الفحص
    ScanCenterPage* m_scanPage = nullptr;             // صفحة الفحص (عشان الداشبورد يبدأ منها)
};                                                    // آخر الكلاس

} // namespace mds::gui                               // آخر الـ namespace

// ############################################################################
// ##  [GUI - Resources] الـ QSS مدمج هنا كنص كبير داخل الكود              ##
// ##  عشان المشروع يبقى ملف واحد من غير resources.qrc أو ملف .qss خارجي   ##
// ############################################################################
static const char* kLightStyleSheet =                // [Resources] نص الـ QSS مدمج سطر سطر وكل سطر جنبه كومنت عربي
    R"QSS(/* ==========================================================================)QSS" "\n"             // [QSS] سطر ستايل رقم 1
    R"QSS(   light.qss - ثيم أبيض modern (خلفية فاتحة + كروت بيضا + لون أساسي أزرق))QSS" "\n"             // [QSS] سطر ستايل رقم 2
    R"QSS(   الألوان:  الخلفية #F5F7FB | الكروت #FFFFFF | الحدود #E6EAF2)QSS" "\n"             // [QSS] سطر ستايل رقم 3
    R"QSS(             الأساسي #2563EB | السماوي #06B6D4 | النص #0F172A | الباهت #64748B)QSS" "\n"             // [QSS] سطر ستايل رقم 4
    R"QSS(   ملف QSS زي CSS بس لـ Qt: بنختار الـ widget بالنوع أو بالـ objectName (#الاسم))QSS" "\n"             // [QSS] سطر ستايل رقم 5
    R"QSS(   ========================================================================== */)QSS" "\n"             // [QSS] سطر ستايل رقم 6
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 7
    R"QSS(/* ---------- الخط العام لكل الـ widgets ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 8
    R"QSS(* { font-family: "Segoe UI Variable", "Segoe UI", "Inter", "Roboto", sans-serif; font-size: 10pt; color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 9
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 10
    R"QSS(/* ---------- خلفية الشباك والصفحات ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 11
    R"QSS(QMainWindow, #CentralArea { background: #F5F7FB; })QSS" "\n"             // [QSS] سطر ستايل رقم 12
    R"QSS(QWidget#PageRoot { background: #F5F7FB; })QSS" "\n"             // [QSS] سطر ستايل رقم 13
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 14
    R"QSS(/* ---------- السايد بار (القايمة الشمال) ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 15
    R"QSS(#Sidebar { background: #FFFFFF; border-right: 1px solid #E6EAF2; })QSS" "\n"             // [QSS] سطر ستايل رقم 16
    R"QSS(#BrandTitle { font-size: 14pt; font-weight: 700; color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 17
    R"QSS(#BrandSubtitle { font-size: 7.5pt; color: #94A3B8; letter-spacing: 1px; font-weight: 600; })QSS" "\n"             // [QSS] سطر ستايل رقم 18
    R"QSS(#NavButton {)QSS" "\n"             // [QSS] سطر ستايل رقم 19
    R"QSS(    text-align: left; padding: 10px 14px; border: none; border-radius: 10px;)QSS" "\n"             // [QSS] سطر ستايل رقم 20
    R"QSS(    background: transparent; color: #64748B; font-size: 10pt; font-weight: 500;)QSS" "\n"             // [QSS] سطر ستايل رقم 21
    R"QSS(})QSS" "\n"             // [QSS] سطر ستايل رقم 22
    R"QSS(#NavButton:hover { background: #F1F5F9; color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 23
    R"QSS(#NavButton:checked { background: #EFF6FF; color: #2563EB; font-weight: 600; })QSS" "\n"             // [QSS] سطر ستايل رقم 24
    R"QSS(#SidebarFooter { color: #94A3B8; font-size: 8pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 25
    R"QSS(#ProtectionPill { background: #ECFDF5; color: #059669; border: 1px solid #A7F3D0; border-radius: 11px; padding: 5px 12px; font-size: 8pt; font-weight: 600; })QSS" "\n"             // [QSS] سطر ستايل رقم 26
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 27
    R"QSS(/* ---------- الشريط اللي فوق ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 28
    R"QSS(#TopBar { background: #FFFFFF; border-bottom: 1px solid #E6EAF2; })QSS" "\n"             // [QSS] سطر ستايل رقم 29
    R"QSS(#TopTitle { font-size: 15pt; font-weight: 700; color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 30
    R"QSS(#TopSubtitle { color: #64748B; font-size: 9pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 31
    R"QSS(#StatusPill { background: #F1F5F9; border: 1px solid #E2E8F0; border-radius: 12px; padding: 5px 14px; color: #475569; font-size: 9pt; font-weight: 500; })QSS" "\n"             // [QSS] سطر ستايل رقم 32
    R"QSS(#StatusPill[scanning="true"] { background: #EFF6FF; border-color: #BFDBFE; color: #2563EB; })QSS" "\n"             // [QSS] سطر ستايل رقم 33
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 34
    R"QSS(/* ---------- الكروت ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 35
    R"QSS(#Card, #StatCard, #HeroCard {)QSS" "\n"             // [QSS] سطر ستايل رقم 36
    R"QSS(    background: #FFFFFF; border: 1px solid #E6EAF2; border-radius: 16px;)QSS" "\n"             // [QSS] سطر ستايل رقم 37
    R"QSS(})QSS" "\n"             // [QSS] سطر ستايل رقم 38
    R"QSS(#HeroCard { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #FFFFFF, stop:1 #EEF4FF); border: 1px solid #DBE5F6; })QSS" "\n"             // [QSS] سطر ستايل رقم 39
    R"QSS(#HeroTitle { font-size: 18pt; font-weight: 700; color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 40
    R"QSS(#HeroText { color: #475569; font-size: 10pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 41
    R"QSS(#CardTitle { font-size: 11pt; font-weight: 600; color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 42
    R"QSS(#StatTitle { color: #64748B; font-size: 9pt; font-weight: 500; })QSS" "\n"             // [QSS] سطر ستايل رقم 43
    R"QSS(#StatValue { font-size: 21pt; font-weight: 700; color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 44
    R"QSS(#StatSubtitle { color: #94A3B8; font-size: 8pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 45
    R"QSS(#MutedLabel { color: #64748B; })QSS" "\n"             // [QSS] سطر ستايل رقم 46
    R"QSS(#HintLabel { color: #94A3B8; font-size: 8pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 47
    R"QSS(#SimulationBanner { background: #FFFBEB; border: 1px solid #FDE68A; color: #92400E; border-radius: 10px; padding: 9px 14px; font-size: 9pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 48
    R"QSS(#RealDataBanner { background: #ECFDF5; border: 1px solid #A7F3D0; color: #065F46; border-radius: 10px; padding: 9px 14px; font-size: 9pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 49
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 50
    R"QSS(/* ---------- الزراير ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 51
    R"QSS(QPushButton {)QSS" "\n"             // [QSS] سطر ستايل رقم 52
    R"QSS(    background: #FFFFFF; border: 1px solid #D9E0EA; border-radius: 10px;)QSS" "\n"             // [QSS] سطر ستايل رقم 53
    R"QSS(    padding: 8px 16px; color: #0F172A; font-weight: 500;)QSS" "\n"             // [QSS] سطر ستايل رقم 54
    R"QSS(})QSS" "\n"             // [QSS] سطر ستايل رقم 55
    R"QSS(QPushButton:hover { background: #F8FAFC; border-color: #B8C4D6; })QSS" "\n"             // [QSS] سطر ستايل رقم 56
    R"QSS(QPushButton:pressed { background: #F1F5F9; })QSS" "\n"             // [QSS] سطر ستايل رقم 57
    R"QSS(QPushButton:disabled { color: #A0AEC0; background: #F8FAFC; border-color: #EDF1F6; })QSS" "\n"             // [QSS] سطر ستايل رقم 58
    R"QSS(QPushButton#PrimaryButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #2563EB, stop:1 #3B82F6); border: 1px solid #2563EB; color: #FFFFFF; font-weight: 600; })QSS" "\n"             // [QSS] سطر ستايل رقم 59
    R"QSS(QPushButton#PrimaryButton:hover { background: #1D4ED8; })QSS" "\n"             // [QSS] سطر ستايل رقم 60
    R"QSS(QPushButton#PrimaryButton:disabled { background: #BFD3F8; border-color: #BFD3F8; color: #FFFFFF; })QSS" "\n"             // [QSS] سطر ستايل رقم 61
    R"QSS(QPushButton#DangerButton { background: #FFF1F2; border: 1px solid #FECDD3; color: #E11D48; })QSS" "\n"             // [QSS] سطر ستايل رقم 62
    R"QSS(QPushButton#DangerButton:hover { background: #FFE4E6; })QSS" "\n"             // [QSS] سطر ستايل رقم 63
    R"QSS(QPushButton#DangerButton:disabled { background: #FFF7F8; border-color: #FBE3E6; color: #F3A6B4; })QSS" "\n"             // [QSS] سطر ستايل رقم 64
    R"QSS(QPushButton#ScanOption {)QSS" "\n"             // [QSS] سطر ستايل رقم 65
    R"QSS(    background: #FFFFFF; border: 1px solid #E6EAF2; border-radius: 16px; padding: 16px;)QSS" "\n"             // [QSS] سطر ستايل رقم 66
    R"QSS(    text-align: left; font-size: 10pt; color: #0F172A;)QSS" "\n"             // [QSS] سطر ستايل رقم 67
    R"QSS(})QSS" "\n"             // [QSS] سطر ستايل رقم 68
    R"QSS(QPushButton#ScanOption:hover { border-color: #93C5FD; background: #FAFCFF; })QSS" "\n"             // [QSS] سطر ستايل رقم 69
    R"QSS(QPushButton#ScanOption:checked { background: #EFF6FF; border: 2px solid #2563EB; color: #1E3A8A; })QSS" "\n"             // [QSS] سطر ستايل رقم 70
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 71
    R"QSS(/* ---------- خانات الإدخال ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 72
    R"QSS(QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox {)QSS" "\n"             // [QSS] سطر ستايل رقم 73
    R"QSS(    background: #FFFFFF; border: 1px solid #D9E0EA; border-radius: 8px; padding: 6px 10px;)QSS" "\n"             // [QSS] سطر ستايل رقم 74
    R"QSS(    selection-background-color: #BFDBFE; selection-color: #0F172A;)QSS" "\n"             // [QSS] سطر ستايل رقم 75
    R"QSS(})QSS" "\n"             // [QSS] سطر ستايل رقم 76
    R"QSS(QLineEdit:focus, QSpinBox:focus, QComboBox:focus { border: 1px solid #2563EB; })QSS" "\n"             // [QSS] سطر ستايل رقم 77
    R"QSS(QComboBox::drop-down { border: none; width: 24px; })QSS" "\n"             // [QSS] سطر ستايل رقم 78
    R"QSS(QComboBox QAbstractItemView { background: #FFFFFF; border: 1px solid #E2E8F0; selection-background-color: #EFF6FF; selection-color: #1D4ED8; outline: 0; })QSS" "\n"             // [QSS] سطر ستايل رقم 79
    R"QSS(QCheckBox { spacing: 8px; })QSS" "\n"             // [QSS] سطر ستايل رقم 80
    R"QSS(QCheckBox::indicator { width: 18px; height: 18px; border-radius: 5px; border: 1px solid #CBD5E1; background: #FFFFFF; })QSS" "\n"             // [QSS] سطر ستايل رقم 81
    R"QSS(QCheckBox::indicator:hover { border-color: #2563EB; })QSS" "\n"             // [QSS] سطر ستايل رقم 82
    R"QSS(QCheckBox::indicator:checked { background: #2563EB; border-color: #2563EB; })QSS" "\n"             // [QSS] سطر ستايل رقم 83
    R"QSS(QSlider::groove:horizontal { height: 6px; background: #E2E8F0; border-radius: 3px; })QSS" "\n"             // [QSS] سطر ستايل رقم 84
    R"QSS(QSlider::sub-page:horizontal { background: #2563EB; border-radius: 3px; })QSS" "\n"             // [QSS] سطر ستايل رقم 85
    R"QSS(QSlider::handle:horizontal { background: #FFFFFF; border: 2px solid #2563EB; width: 14px; margin: -6px 0; border-radius: 9px; })QSS" "\n"             // [QSS] سطر ستايل رقم 86
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 87
    R"QSS(/* ---------- شريط التقدم ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 88
    R"QSS(QProgressBar { background: #EEF2F7; border: none; border-radius: 7px; height: 14px; text-align: center; color: #0F172A; font-size: 8pt; font-weight: 600; })QSS" "\n"             // [QSS] سطر ستايل رقم 89
    R"QSS(QProgressBar::chunk { border-radius: 7px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #2563EB, stop:1 #06B6D4); })QSS" "\n"             // [QSS] سطر ستايل رقم 90
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 91
    R"QSS(/* ---------- الجداول واللستات ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 92
    R"QSS(QTableWidget, QTableView, QListWidget, QPlainTextEdit, QTextBrowser {)QSS" "\n"             // [QSS] سطر ستايل رقم 93
    R"QSS(    background: #FFFFFF; border: 1px solid #E6EAF2; border-radius: 12px;)QSS" "\n"             // [QSS] سطر ستايل رقم 94
    R"QSS(    gridline-color: #F1F5F9; alternate-background-color: #FAFBFD;)QSS" "\n"             // [QSS] سطر ستايل رقم 95
    R"QSS(    selection-background-color: #EFF6FF; selection-color: #1D4ED8;)QSS" "\n"             // [QSS] سطر ستايل رقم 96
    R"QSS(})QSS" "\n"             // [QSS] سطر ستايل رقم 97
    R"QSS(QHeaderView::section { background: #F8FAFC; color: #64748B; border: none; border-bottom: 1px solid #E6EAF2; padding: 8px 10px; font-weight: 600; font-size: 9pt; })QSS" "\n"             // [QSS] سطر ستايل رقم 98
    R"QSS(QTableCornerButton::section { background: #F8FAFC; border: none; })QSS" "\n"             // [QSS] سطر ستايل رقم 99
    R"QSS(QListWidget::item { padding: 7px 6px; border-bottom: 1px solid #F1F5F9; })QSS" "\n"             // [QSS] سطر ستايل رقم 100
    R"QSS(QPlainTextEdit { font-family: "Cascadia Mono", "Consolas", monospace; font-size: 9pt; color: #334155; background: #FBFCFE; })QSS" "\n"             // [QSS] سطر ستايل رقم 101
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 102
    R"QSS(/* ---------- التابات ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 103
    R"QSS(QTabWidget::pane { border: 1px solid #E6EAF2; border-radius: 14px; background: #FFFFFF; top: -1px; })QSS" "\n"             // [QSS] سطر ستايل رقم 104
    R"QSS(QTabBar::tab { background: transparent; color: #64748B; padding: 9px 18px; border: none; margin-right: 4px; font-weight: 500; })QSS" "\n"             // [QSS] سطر ستايل رقم 105
    R"QSS(QTabBar::tab:selected { color: #2563EB; border-bottom: 2px solid #2563EB; font-weight: 600; })QSS" "\n"             // [QSS] سطر ستايل رقم 106
    R"QSS(QTabBar::tab:hover { color: #0F172A; })QSS" "\n"             // [QSS] سطر ستايل رقم 107
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 108
    R"QSS(/* ---------- الجروبات (صفحة الإعدادات) ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 109
    R"QSS(QGroupBox { background: #FFFFFF; border: 1px solid #E6EAF2; border-radius: 14px; margin-top: 16px; padding: 16px 14px 14px 14px; font-weight: 600; })QSS" "\n"             // [QSS] سطر ستايل رقم 110
    R"QSS(QGroupBox::title { subcontrol-origin: margin; left: 14px; padding: 0 6px; color: #2563EB; })QSS" "\n"             // [QSS] سطر ستايل رقم 111
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 112
    R"QSS(/* ---------- السكرول بار ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 113
    R"QSS(QScrollArea { border: none; background: transparent; })QSS" "\n"             // [QSS] سطر ستايل رقم 114
    R"QSS(QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; })QSS" "\n"             // [QSS] سطر ستايل رقم 115
    R"QSS(QScrollBar::handle:vertical { background: #D5DCE6; border-radius: 4px; min-height: 30px; })QSS" "\n"             // [QSS] سطر ستايل رقم 116
    R"QSS(QScrollBar::handle:vertical:hover { background: #B8C4D6; })QSS" "\n"             // [QSS] سطر ستايل رقم 117
    R"QSS(QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; })QSS" "\n"             // [QSS] سطر ستايل رقم 118
    R"QSS(QScrollBar::handle:horizontal { background: #D5DCE6; border-radius: 4px; min-width: 30px; })QSS" "\n"             // [QSS] سطر ستايل رقم 119
    R"QSS(QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; })QSS" "\n"             // [QSS] سطر ستايل رقم 120
    R"QSS(QScrollBar::add-page, QScrollBar::sub-page { background: none; })QSS" "\n"             // [QSS] سطر ستايل رقم 121
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 122
    R"QSS(/* ---------- حاجات تانية ---------- */)QSS" "\n"             // [QSS] سطر ستايل رقم 123
    R"QSS(QToolTip { background: #0F172A; color: #F8FAFC; border: none; padding: 6px 8px; border-radius: 6px; })QSS" "\n"             // [QSS] سطر ستايل رقم 124
    R"QSS(QMessageBox { background: #FFFFFF; })QSS" "\n"             // [QSS] سطر ستايل رقم 125
    R"QSS(QSplitter::handle { background: #F5F7FB; })QSS" "\n"             // [QSS] سطر ستايل رقم 126
    R"QSS()QSS" "\n"             // [QSS] سطر ستايل رقم 127
    ;                                                  // [Resources] نهاية نص الـ QSS المدمج

// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Common/Theme.cpp
// ============================================================================
// ============================================================================
// Theme.cpp
// [GUI] تنفيذ الثيم الأبيض
// ============================================================================

#include <QApplication>                               // QApplication
#include <QFile>                                      // نقرا ملف الـ QSS
#include <QPalette>                                   // ألوان Qt الافتراضية
#include <QStyleFactory>                              // نختار Fusion style

namespace mds::gui {                                  // namespace الـ GUI

// ============================================================================
// [Functions]
// ============================================================================

void Theme::apply(QApplication& app) {                // نطبق الثيم على البرنامج كله
    app.setStyle(QStyleFactory::create("Fusion"));    // Fusion = شكل ثابت على كل الأنظمة

    QPalette palette;                                 // palette للـ widgets اللي الـ QSS مش بيغطيها
    palette.setColor(QPalette::Window, background()); // خلفية الشبابيك
    palette.setColor(QPalette::WindowText, text());   // نص الشبابيك
    palette.setColor(QPalette::Base, surface());      // خلفية خانات الكتابة والجداول
    palette.setColor(QPalette::AlternateBase, QColor("#FAFBFD")); // الصف التاني في الجداول
    palette.setColor(QPalette::Text, text());         // النص
    palette.setColor(QPalette::Button, surface());    // الزراير
    palette.setColor(QPalette::ButtonText, text());   // نص الزراير
    palette.setColor(QPalette::Highlight, QColor("#DBEAFE")); // التحديد
    palette.setColor(QPalette::HighlightedText, QColor("#1D4ED8")); // نص التحديد
    palette.setColor(QPalette::ToolTipBase, text());  // خلفية التلميح (غامقة)
    palette.setColor(QPalette::ToolTipText, surface()); // نص التلميح (أبيض)
    app.setPalette(palette);                          // نطبقها
    app.setStyleSheet(QString::fromUtf8(kLightStyleSheet)); // الـ QSS مدمج جوه نفس الملف (مفيش ملف موارد خارجي)
}                                                     // آخر الفانكشن

QColor Theme::severityColor(common::Severity severity) { // لون الخطورة (غامق كفاية يتقري على الأبيض)
    switch (severity) {                               // حسب الخطورة
    case common::Severity::Critical: return QColor("#E11D48"); // أحمر
    case common::Severity::High:     return QColor("#EA580C"); // برتقالي
    case common::Severity::Medium:   return QColor("#CA8A04"); // أصفر غامق
    case common::Severity::Low:      return QColor("#16A34A"); // أخضر
    case common::Severity::None:     break;           // مفيش
    }                                                 // آخر الـ switch
    return muted();                                   // رمادي
}                                                     // آخر الفانكشن

QColor Theme::seriesColor(int index) {                // لون رقم index
    static const QColor colors[] = {QColor("#3B82F6"), QColor("#8B5CF6"), QColor("#EC4899"), QColor("#10B981"), // [Arrays] 10 ألوان
                                    QColor("#F59E0B"), QColor("#06B6D4"), QColor("#F43F5E"), QColor("#84CC16"), // متميزين
                                    QColor("#A855F7"), QColor("#14B8A6")};                                      // عن بعض
    const int count = static_cast<int>(sizeof(colors) / sizeof(colors[0])); // عدد الألوان
    return colors[((index % count) + count) % count]; // نلف عليهم (وآمن حتى لو index سالب)
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Common/IconFactory.cpp
// ============================================================================
// ============================================================================
// IconFactory.cpp
// [GUI] كل أيقونة بتترسم على شبكة 64x64 وبعدين بتتكبر/تتصغر للحجم المطلوب
// ============================================================================


#include <QLinearGradient>                            // تدرج لوني خطي
#include <QPainter>                                   // الرسام
#include <QPainterPath>                               // الأشكال المعقدة (المنحنيات)
#include <QPixmap>                                    // الصورة
#include <QRadialGradient>                            // تدرج دايري (للتوهج)
#include <QTransform>                                 // تكبير/تصغير الأشكال
#include <QtMath>                                     // qCos و qSin
#include <initializer_list>                           // لستة نقط بين أقواس {}

namespace mds::gui {                                  // namespace الـ GUI

namespace {                                           // حاجات داخلية
// [Functions] بتعمل خط متكسر من لستة نقط (بلوب عادي عشان منقعش في لخبطة الـ constructors)
QPolygonF points(initializer_list<QPointF> list) { // بتاخد النقط
    QPolygonF polygon;                                // الشكل
    for (const QPointF& point : list) polygon << point; // نضيف كل نقطة
    return polygon;                                   // نرجعه
}                                                     // آخر الفانكشن

QPainterPath shieldPath() {                           // [Functions] شكل الدرع للأيقونات العادية
    QPainterPath p;                                   // المسار
    p.moveTo(32, 6);                                  // قمة الدرع
    p.lineTo(54, 14);                                 // الكتف اليمين
    p.cubicTo(54, 36, 46, 50, 32, 58);                // منحنى لحد السن تحت
    p.cubicTo(18, 50, 10, 36, 10, 14);                // منحنى للكتف الشمال
    p.closeSubpath();                                 // نقفل الشكل
    return p;                                         // نرجعه
}                                                     // آخر الفانكشن

QPainterPath logoShieldPath() {                       // [Functions] شكل الدرع بتاع اللوجو (أنحف شوية)
    QPainterPath p;                                   // المسار
    p.moveTo(32, 12);                                 // القمة
    p.lineTo(47, 17);                                 // الكتف اليمين
    p.cubicTo(47, 37, 41, 48, 32, 54);                // منحنى اليمين لتحت
    p.cubicTo(23, 48, 17, 37, 17, 17);                // منحنى الشمال لفوق
    p.closeSubpath();                                 // نقفل
    return p;                                         // نرجعه
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ############################################################################
// ##  [GUI] اللوجو الجديد: مربع بحواف دايرية متدرج (أزرق -> سماوي)         ##
// ##  + لمعة فوق + مدار (orbit) حوالين الدرع + درع أبيض بظل + درع داخلي     ##
// ##  متدرج + علامة صح بيضا + نقطة منورة على المدار (إحساس "مسح/حماية")     ##
// ############################################################################
void IconFactory::paintLogo(QPainter& p) {            // [References] بنرسم على الرسام اللي جايلنا
    p.setRenderHint(QPainter::Antialiasing);          // حواف ناعمة

    QPainterPath tile;                                // 1) المربع الأساسي
    tile.addRoundedRect(QRectF(2, 2, 60, 60), 16, 16); // حواف دايرية 16
    QLinearGradient tileGradient(QPointF(2, 2), QPointF(62, 62)); // تدرج قطري
    tileGradient.setColorAt(0.0, QColor("#1D4ED8"));  // أزرق غامق فوق الشمال
    tileGradient.setColorAt(1.0, QColor("#06B6D4"));  // سماوي تحت اليمين
    p.fillPath(tile, tileGradient);                   // نملا المربع

    QLinearGradient gloss(QPointF(0, 2), QPointF(0, 34)); // 2) لمعة خفيفة في النص اللي فوق
    gloss.setColorAt(0.0, QColor(255, 255, 255, 60)); // أبيض شفاف فوق
    gloss.setColorAt(1.0, QColor(255, 255, 255, 0));  // بيختفي لتحت
    p.fillPath(tile, gloss);                          // نرسمها على المربع بس

    p.save();                                         // 3) المدار: نحفظ حالة الرسام
    p.translate(32, 33);                              // نخلي المركز في نص اللوجو
    p.rotate(-24);                                    // نميل المدار
    p.setPen(QPen(QColor(255, 255, 255, 150), 2.0));  // خط أبيض نص شفاف
    p.setBrush(Qt::NoBrush);                          // من غير ملا
    p.drawEllipse(QPointF(0, 0), 26, 8.5);            // بيضاوي كامل (الدرع هيغطي النص)
    p.restore();                                      // نرجع حالة الرسام

    QPainterPath shield = logoShieldPath();           // 4) الدرع الأبيض
    p.fillPath(shield.translated(0, 2), QColor(15, 23, 42, 55)); // ظل خفيف تحته
    p.fillPath(shield, Qt::white);                    // الدرع نفسه

    QTransform shrink;                                // 5) الدرع الداخلي: نصغر نفس الشكل
    shrink.translate(32, 33);                         // حوالين المركز
    shrink.scale(0.74, 0.74);                         // 74% من الحجم
    shrink.translate(-32, -33);                       // نرجع المركز مكانه
    QLinearGradient innerGradient(QPointF(20, 18), QPointF(44, 50)); // تدرج جوه الدرع
    innerGradient.setColorAt(0.0, QColor("#2563EB")); // أزرق
    innerGradient.setColorAt(1.0, QColor("#06B6D4")); // سماوي
    p.fillPath(shrink.map(shield), innerGradient);    // نملا الدرع الصغير

    p.setPen(QPen(Qt::white, 3.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)); // 6) علامة الصح
    p.drawPolyline(points({QPointF(25.5, 33), QPointF(30.5, 38), QPointF(39.5, 27.5)})); // ✓

    p.save();                                         // 7) الجزء الأمامي من المدار فوق الدرع
    p.translate(32, 33);                              // نفس المركز
    p.rotate(-24);                                    // نفس الميل
    p.setPen(QPen(QColor(255, 255, 255, 150), 2.0));  // نفس الخط
    p.drawArc(QRectF(-26, -8.5, 52, 17), -20 * 16, -140 * 16); // القوس اللي تحت بس (الزوايا بـ 1/16 درجة)
    const double a = qDegreesToRadians(-40.0);        // 8) مكان النقطة المنورة على المدار
    QPointF dot(26 * qCos(a), 8.5 * qSin(a));         // معادلة البيضاوي
    QRadialGradient glow(dot, 4.5);                   // توهج دايري
    glow.setColorAt(0.0, QColor(255, 255, 255, 160)); // منور في النص
    glow.setColorAt(1.0, QColor(255, 255, 255, 0));   // بيختفي برة
    p.setPen(Qt::NoPen);                              // من غير حدود
    p.setBrush(glow);                                 // الملا = التوهج
    p.drawEllipse(dot, 4.5, 4.5);                     // التوهج
    p.setBrush(Qt::white);                            // النقطة نفسها بيضا
    p.drawEllipse(dot, 2.3, 2.3);                     // النقطة
    p.restore();                                      // نرجع الحالة
}                                                     // آخر الفانكشن

QPixmap IconFactory::logo(int size) {                 // اللوجو بأي حجم
    QPixmap pm(size, size);                           // صورة فاضية
    pm.fill(Qt::transparent);                         // شفافة
    QPainter p(&pm);                                  // [Pointers] الرسام بيرسم على الصورة دي
    p.scale(size / 64.0, size / 64.0);                // نرسم بأرقام 64x64 وهو يكبر/يصغر
    paintLogo(p);                                     // نرسم
    return pm;                                        // نرجع الصورة (الرسام بيخلص لوحده هنا = destructor)
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [GUI] الأيقونات الخطية العادية                                        ##
// ############################################################################
QPixmap IconFactory::pixmap(IconType type, const QColor& color, int size) { // نرسم أيقونة
    if (type == IconType::Logo) return logo(size);    // اللوجو ليه رسمة خاصة ملونة
    QPixmap pm(size, size);                           // صورة
    pm.fill(Qt::transparent);                         // شفافة
    QPainter p(&pm);                                  // رسام
    p.setRenderHint(QPainter::Antialiasing);          // ناعمة
    p.scale(size / 64.0, size / 64.0);                // شبكة 64x64
    QPen pen(color, 4.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin); // القلم: سميك وأطرافه مدورة
    p.setPen(pen);                                    // نستخدمه
    p.setBrush(Qt::NoBrush);                          // من غير ملا

    switch (type) {                                   // حسب الأيقونة
    case IconType::Dashboard:                         // 4 مربعات
        p.drawRoundedRect(QRectF(8, 8, 20, 20), 4, 4);   // فوق شمال
        p.drawRoundedRect(QRectF(36, 8, 20, 20), 4, 4);  // فوق يمين
        p.drawRoundedRect(QRectF(8, 36, 20, 20), 4, 4);  // تحت شمال
        p.drawRoundedRect(QRectF(36, 36, 20, 20), 4, 4); // تحت يمين
        break;                                        // خلصنا
    case IconType::Scan:                              // عدسة مكبرة
        p.drawEllipse(QPointF(27, 27), 16, 16);       // الدايرة
        p.drawLine(QPointF(39, 39), QPointF(55, 55)); // الإيد
        break;                                        // خلصنا
    case IconType::Threat: {                          // مثلث تحذير بعلامة !
        QPainterPath tri;                             // المثلث
        tri.moveTo(32, 8); tri.lineTo(57, 54); tri.lineTo(7, 54); tri.closeSubpath(); // 3 نقط
        p.drawPath(tri);                              // نرسمه
        p.drawLine(QPointF(32, 24), QPointF(32, 38)); // خط الـ !
        p.drawPoint(QPointF(32, 46));                 // نقطة الـ !
        break;                                        // خلصنا
    }                                                 // آخر الـ case
    case IconType::Monitor:                           // شاشة وجواها نبض
        p.drawRoundedRect(QRectF(6, 10, 52, 36), 5, 5);  // الشاشة
        p.drawLine(QPointF(24, 56), QPointF(40, 56));    // القاعدة
        p.drawLine(QPointF(32, 46), QPointF(32, 56));    // الرجل
        p.setPen(QPen(color, 3.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)); // قلم أرفع للنبض
        p.drawPolyline(points({QPointF(13, 30), QPointF(22, 30), QPointF(27, 20), QPointF(34, 38), QPointF(39, 28), QPointF(51, 28)})); // النبض
        break;                                        // خلصنا
    case IconType::Scheduling:                        // أعمدة Gantt
        p.drawLine(QPointF(10, 16), QPointF(34, 16)); // عمود 1
        p.drawLine(QPointF(22, 32), QPointF(54, 32)); // عمود 2
        p.drawLine(QPointF(14, 48), QPointF(42, 48)); // عمود 3
        break;                                        // خلصنا
    case IconType::History:                           // ساعة
        p.drawEllipse(QPointF(32, 32), 24, 24);       // الدايرة
        p.drawLine(QPointF(32, 32), QPointF(32, 18)); // عقرب الدقايق
        p.drawLine(QPointF(32, 32), QPointF(42, 38)); // عقرب الساعات
        break;                                        // خلصنا
    case IconType::Settings: {                        // ترس
        p.drawEllipse(QPointF(32, 32), 8, 8);         // الدايرة الصغيرة
        p.drawEllipse(QPointF(32, 32), 18, 18);       // الدايرة الكبيرة
        for (int i = 0; i < 8; ++i) {                 // 8 سنون
            double a = qDegreesToRadians(i * 45.0);   // كل سنة 45 درجة
            p.drawLine(QPointF(32 + 18 * qCos(a), 32 + 18 * qSin(a)), QPointF(32 + 26 * qCos(a), 32 + 26 * qSin(a))); // السنة
        }                                             // آخر اللوب
        break;                                        // خلصنا
    }                                                 // آخر الـ case
    case IconType::Shield:                            // درع وجواه صح
        p.drawPath(shieldPath());                     // الدرع
        p.drawPolyline(points({QPointF(22, 31), QPointF(29, 38), QPointF(43, 24)})); // الصح
        break;                                        // خلصنا
    case IconType::ShieldAlert:                       // درع وجواه !
        p.drawPath(shieldPath());                     // الدرع
        p.drawLine(QPointF(32, 20), QPointF(32, 34)); // خط الـ !
        p.drawPoint(QPointF(32, 43));                 // نقطة الـ !
        break;                                        // خلصنا
    case IconType::Folder: {                          // فولدر
        QPainterPath f;                               // الشكل
        f.moveTo(8, 18); f.lineTo(26, 18); f.lineTo(31, 24); f.lineTo(56, 24); // الحافة اللي فوق
        f.lineTo(56, 52); f.lineTo(8, 52); f.closeSubpath();                   // الجسم
        p.drawPath(f);                                // نرسمه
        break;                                        // خلصنا
    }                                                 // آخر الـ case
    case IconType::File: {                            // ملف
        QPainterPath f;                               // الشكل
        f.moveTo(16, 6); f.lineTo(38, 6); f.lineTo(50, 18); f.lineTo(50, 58); f.lineTo(16, 58); f.closeSubpath(); // ورقة بركن مطوي
        p.drawPath(f);                                // نرسمها
        p.drawLine(QPointF(24, 34), QPointF(42, 34)); // سطر 1
        p.drawLine(QPointF(24, 44), QPointF(42, 44)); // سطر 2
        break;                                        // خلصنا
    }                                                 // آخر الـ case
    case IconType::Logo:                              // اتعملت فوق
        break;                                        // مش هنوصل هنا
    }                                                 // آخر الـ switch
    return pm;                                        // نرجع الصورة
}                                                     // آخر الفانكشن

QIcon IconFactory::icon(IconType type, const QColor& color, int size) { // أيقونة بلون واحد
    return QIcon(pixmap(type, color, size));          // نحول الصورة لأيقونة
}                                                     // آخر الفانكشن

QIcon IconFactory::navIcon(IconType type) {           // أيقونة السايد بار
    QIcon icon;                                       // أيقونة فاضية
    icon.addPixmap(pixmap(type, Theme::muted()), QIcon::Normal, QIcon::Off);  // مش مختارة: رمادي
    icon.addPixmap(pixmap(type, Theme::accent()), QIcon::Normal, QIcon::On);  // مختارة: أزرق
    icon.addPixmap(pixmap(type, Theme::text()), QIcon::Active, QIcon::Off);   // الماوس عليها: غامق
    icon.addPixmap(pixmap(type, Theme::accent()), QIcon::Active, QIcon::On);  // مختارة والماوس عليها: أزرق
    return icon;                                      // نرجعها
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Common/Widgets.cpp
// ============================================================================
// ============================================================================
// Widgets.cpp
// [GUI] تنفيذ القطع المشتركة
// ============================================================================


#include <QGraphicsDropShadowEffect>                  // ظل خفيف للكروت (شكل modern)
#include <QHBoxLayout>                                // ترتيب أفقي
#include <QHeaderView>                                // رأس الجدول
#include <QPainter>                                   // الرسم
#include <QPainterPath>                               // المسارات
#include <QTableWidget>                               // الجدول
#include <QVBoxLayout>                                // ترتيب رأسي

namespace mds::gui {                                  // namespace الـ GUI

// ############################################################################
// ##  [Functions] الفانكشنز المساعدة                                        ##
// ############################################################################
QString toQ(const string& text) { return QString::fromStdString(text); } // string عندنا UTF-8 دايماً

QFrame* makeCard(QWidget* parent, const QString& objectName) { // كارت
    auto* card = new QFrame(parent);                  // [Pointers] new: الأب هيمسحه لما يتمسح (Qt parent-child)
    card->setObjectName(objectName);                  // الـ QSS بيختار بالاسم (من غير ظل عشان الجداول جواه تفضل سريعة وحادة)
    return card;                                      // نرجعه
}                                                     // آخر الفانكشن

QLabel* makeLabel(const QString& text, const QString& objectName, QWidget* parent) { // label
    auto* label = new QLabel(text, parent);           // نعمله
    label->setObjectName(objectName);                 // الاسم للستايل
    return label;                                     // نرجعه
}                                                     // آخر الفانكشن

QTableWidgetItem* makeItem(const QString& text, Qt::Alignment align) { // خانة نص
    auto* item = new QTableWidgetItem(text);          // نعملها
    item->setFlags(item->flags() & ~Qt::ItemIsEditable); // نشيل صلاحية التعديل (read-only)
    item->setTextAlignment(align);                    // المحاذاة
    item->setToolTip(text);                           // لما الماوس يقف عليها يظهر النص كامل
    return item;                                      // نرجعها
}                                                     // آخر الفانكشن

QTableWidgetItem* makeNumberItem(double value, int decimals) { // خانة رقم
    auto* item = new QTableWidgetItem;                // نعملها
    item->setData(Qt::DisplayRole, decimals == 0 ? QVariant(qlonglong(value)) : QVariant(value)); // نخزن رقم مش نص عشان الترتيب يبقى صح
    if (decimals > 0) item->setText(QString::number(value, 'f', decimals)); // عدد الأرقام العشرية
    item->setFlags(item->flags() & ~Qt::ItemIsEditable); // read-only
    item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter); // الأرقام يمين
    return item;                                      // نرجعها
}                                                     // آخر الفانكشن

void setupTable(QTableWidget* table, const QStringList& headers) { // [Pointers] بنعدل الجدول اللي جايلنا
    table->setColumnCount(headers.size());            // عدد الأعمدة
    table->setHorizontalHeaderLabels(headers);        // العناوين
    table->verticalHeader()->setVisible(false);       // من غير أرقام صفوف
    table->setSelectionBehavior(QAbstractItemView::SelectRows); // الاختيار بالصف كله
    table->setSelectionMode(QAbstractItemView::SingleSelection); // صف واحد بس
    table->setAlternatingRowColors(true);             // صف أبيض وصف رمادي فاتح جداً
    table->setShowGrid(false);                        // من غير خطوط شبكة (شكل أنضف)
    table->setWordWrap(false);                        // من غير لف الكلام
    table->horizontalHeader()->setStretchLastSection(true); // آخر عمود يملا الباقي
    table->horizontalHeader()->setHighlightSections(false); // الرأس ميتلونش لما نختار
    table->verticalHeader()->setDefaultSectionSize(36); // ارتفاع صف مريح
}                                                     // آخر الفانكشن

// ############################################################################
// ##  StatCard                                                              ##
// ############################################################################
StatCard::StatCard(const QString& title, IconType icon, const QColor& accent, QWidget* parent) // [Constructor]
    : QFrame(parent) {                                // [Inheritance] بننادي constructor الأب QFrame
    setObjectName("StatCard");                        // اسم الستايل
    setMinimumHeight(110);                            // أقل ارتفاع
    auto* shadow = new QGraphicsDropShadowEffect(this); // ظل ناعم
    shadow->setBlurRadius(24);                        // النعومة
    shadow->setOffset(0, 4);                          // الإزاحة
    shadow->setColor(QColor(15, 23, 42, 18));         // اللون
    setGraphicsEffect(shadow);                        // نطبقه
    auto* layout = new QHBoxLayout(this);             // ترتيب أفقي: أيقونة | نصوص
    layout->setContentsMargins(18, 16, 18, 16);       // الهوامش
    layout->setSpacing(14);                           // المسافة

    auto* iconLabel = new QLabel(this);               // فقاعة الأيقونة
    iconLabel->setFixedSize(46, 46);                  // حجمها
    iconLabel->setAlignment(Qt::AlignCenter);         // الأيقونة في النص
    iconLabel->setPixmap(IconFactory::pixmap(icon, accent, 26)); // الأيقونة باللون
    QColor bubble = accent;                           // لون الفقاعة من نفس اللون
    bubble.setAlpha(28);                              // شفاف خالص
    iconLabel->setStyleSheet(QString("background: rgba(%1,%2,%3,%4); border-radius: 14px;") // ستايل الفقاعة
                                 .arg(bubble.red()).arg(bubble.green()).arg(bubble.blue()).arg(bubble.alpha())); // الأرقام
    layout->addWidget(iconLabel, 0, Qt::AlignTop);    // نحطها فوق

    auto* texts = new QVBoxLayout;                    // النصوص فوق بعض
    texts->setSpacing(2);                             // قريبين
    texts->addWidget(makeLabel(title, "StatTitle", this)); // العنوان
    m_value = makeLabel("0", "StatValue", this);      // الرقم الكبير
    texts->addWidget(m_value);                        // نضيفه
    m_subtitle = makeLabel("", "StatSubtitle", this); // السطر الصغير
    texts->addWidget(m_subtitle);                     // نضيفه
    texts->addStretch();                              // مسافة مرنة تحت
    layout->addLayout(texts, 1);                      // النصوص تاخد الباقي
}                                                     // آخر الـ constructor

void StatCard::setValue(const QString& value) { m_value->setText(value); }       // [Pointers] -> نغير النص
void StatCard::setSubtitle(const QString& text) { m_subtitle->setText(text); }   // نغير السطر الصغير

// ############################################################################
// ##  SparklineWidget                                                       ##
// ############################################################################
SparklineWidget::SparklineWidget(const QColor& color, QWidget* parent) : QWidget(parent), m_color(color) { // [Constructor]
    setMinimumHeight(120);                            // أقل ارتفاع
}                                                     // آخر الـ constructor

void SparklineWidget::addValue(double percent) {      // نضيف قراية
    m_values.append(qBound(0.0, percent, 100.0));     // نحصرها بين 0 و 100
    if (m_values.size() > kMaxSamples) m_values.removeFirst(); // نشيل الأقدم لو زادت
    update();                                         // نطلب إعادة رسم
}                                                     // آخر الفانكشن

void SparklineWidget::paintEvent(QPaintEvent*) {      // [Polymorphism] Qt بتناديها للرسم
    QPainter p(this);                                 // رسام على الـ widget نفسه
    p.setRenderHint(QPainter::Antialiasing);          // ناعم
    QRectF area = rect().adjusted(8, 26, -8, -8);     // مكان الرسم (فوق سايبين مكان للعنوان)

    p.setPen(Theme::muted());                         // لون النص
    p.drawText(QRectF(8, 4, width() - 16, 20), Qt::AlignLeft | Qt::AlignVCenter, m_title); // العنوان شمال
    if (!m_values.isEmpty())                          // لو فيه قرايات
        p.drawText(QRectF(8, 4, width() - 16, 20), Qt::AlignRight | Qt::AlignVCenter, // آخر قيمة يمين
                   QString::number(m_values.last(), 'f', 1) + " %");                  // بالنسبة

    p.setPen(QPen(QColor("#E8EDF4"), 1, Qt::DashLine)); // خطوط شبكة فاتحة عند 25/50/75%
    for (int i = 1; i < 4; ++i) {                     // 3 خطوط
        double y = area.top() + area.height() * i / 4.0; // مكان الخط
        p.drawLine(QPointF(area.left(), y), QPointF(area.right(), y)); // نرسمه
    }                                                 // آخر اللوب
    if (m_values.size() < 2) return;                  // محتاجين نقطتين على الأقل

    QPainterPath line;                                // الخط
    double step = area.width() / (kMaxSamples - 1);   // المسافة بين النقط
    double x0 = area.right() - step * (m_values.size() - 1); // الأحدث على اليمين
    for (int i = 0; i < m_values.size(); ++i) {       // نلف على القرايات
        QPointF pt(x0 + step * i, area.bottom() - area.height() * m_values[i] / 100.0); // مكان النقطة
        if (i == 0) line.moveTo(pt); else line.lineTo(pt); // أول نقطة نبدأ منها والباقي نوصله
    }                                                 // آخر اللوب
    QPainterPath fill = line;                         // المساحة تحت الخط
    fill.lineTo(area.right(), area.bottom());         // ننزل لتحت يمين
    fill.lineTo(x0, area.bottom());                   // نروح تحت شمال
    fill.closeSubpath();                              // نقفل
    QLinearGradient gradient(area.topLeft(), area.bottomLeft()); // تدرج من فوق لتحت
    QColor top = m_color; top.setAlpha(70);           // فوق: اللون شفاف شوية
    QColor bottom = m_color; bottom.setAlpha(0);      // تحت: شفاف خالص
    gradient.setColorAt(0, top);                      // نقطة البداية
    gradient.setColorAt(1, bottom);                   // نقطة النهاية
    p.fillPath(fill, gradient);                       // نملا المساحة
    p.setPen(QPen(m_color, 2.2));                     // قلم الخط
    p.drawPath(line);                                 // نرسم الخط
}                                                     // آخر الفانكشن

// ############################################################################
// ##  MemoryMapWidget                                                       ##
// ############################################################################
MemoryMapWidget::MemoryMapWidget(QWidget* parent) : QWidget(parent) { setMinimumHeight(64); } // [Constructor]

void MemoryMapWidget::setBlocks(const vector<os::MemoryBlock>& blocks, uint64_t total) { // بلوكات جديدة
    m_blocks = blocks;                                // ننسخها
    m_total = total ? total : 1;                      // نتجنب القسمة على صفر
    update();                                         // نعيد الرسم
}                                                     // آخر الفانكشن

void MemoryMapWidget::paintEvent(QPaintEvent*) {      // [Polymorphism] الرسم
    QPainter p(this);                                 // الرسام
    p.setRenderHint(QPainter::Antialiasing);          // ناعم
    QRectF bar = rect().adjusted(4, 4, -4, -22);      // الشريط (تحت سايبين مكان للأرقام)
    p.setPen(Qt::NoPen);                              // من غير حدود
    p.setBrush(QColor("#F1F5F9"));                    // خلفية الشريط فاتحة
    p.drawRoundedRect(bar, 8, 8);                     // نرسمها
    for (const auto& b : m_blocks) {                  // لكل بلوك
        double x = bar.left() + bar.width() * double(b.base) / m_total; // بدايته بالبكسل
        double w = bar.width() * double(b.size) / m_total;              // عرضه بالبكسل
        QRectF r(x, bar.top(), qMax(1.0, w), bar.height()); // المستطيل (أقل حاجة بكسل)
        p.setBrush(b.free ? QColor("#E2E8F0") : Theme::seriesColor(b.ownerPid)); // الفاضي رمادي والمحجوز بلون صاحبه
        p.drawRect(r.adjusted(0.5, 0, -0.5, 0));      // فاصل رفيع بين البلوكات
        if (!b.free && w > 40) {                      // لو البلوك عريض كفاية
            p.setPen(Qt::white);                      // نكتب اسمه بالأبيض
            p.drawText(r, Qt::AlignCenter, QString::fromStdString(b.ownerName)); // الاسم
            p.setPen(Qt::NoPen);                      // نرجع من غير قلم
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
    p.setPen(Theme::muted());                         // لون الأرقام
    p.drawText(QRectF(4, height() - 18, width() - 8, 16), Qt::AlignLeft, "0"); // صفر شمال
    p.drawText(QRectF(4, height() - 18, width() - 8, 16), Qt::AlignRight,       // الحجم يمين
               QString::number(double(m_total) / (1024.0 * 1024.0), 'f', 0) + " MB"); // بالميجا
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Common/GanttChartWidget.cpp
// ============================================================================
// ============================================================================
// GanttChartWidget.cpp
// [GUI] + [OS] رسم الـ Gantt chart
// ============================================================================


#include <QPainter>                                   // الرسم

namespace mds::gui {                                  // namespace الـ GUI

// [Constructor]
GanttChartWidget::GanttChartWidget(QWidget* parent) : QWidget(parent) { // بننادي constructor الأب
    setMinimumHeight(110);                            // أقل ارتفاع
}                                                     // آخر الـ constructor

// ============================================================================
// [Functions]
// ============================================================================

void GanttChartWidget::setSchedule(const vector<os::GanttSlice>& slices) { // جدولة جديدة
    m_slices = slices;                                // ننسخ الأعمدة
    m_colors.clear();                                 // نوزع الألوان من الأول بالترتيب
    update();                                         // نعيد الرسم
}                                                     // آخر الفانكشن

void GanttChartWidget::clear() {                      // نفضي
    m_slices.clear();                                 // مفيش أعمدة
    update();                                         // نعيد الرسم
}                                                     // آخر الفانكشن

QColor GanttChartWidget::colorFor(const QString& processId) { // لون الـ process
    if (!m_colors.contains(processId)) m_colors[processId] = Theme::seriesColor(m_colors.size()); // لو جديدة ناخد اللون اللي عليه الدور
    return m_colors[processId];                       // نرجع لونها
}                                                     // آخر الفانكشن

void GanttChartWidget::paintEvent(QPaintEvent*) {     // [Polymorphism] الرسم
    QPainter p(this);                                 // الرسام
    p.setRenderHint(QPainter::Antialiasing);          // ناعم
    if (m_slices.empty()) {                           // لو مفيش جدولة
        p.setPen(Theme::muted());                     // لون باهت
        p.drawText(rect(), Qt::AlignCenter, "Run a simulation to see the Gantt chart"); // رسالة
        return;                                       // خلصنا
    }                                                 // آخر الشرط

    const int total = m_slices.back().end;            // آخر وقت
    const int start = m_slices.front().start;         // أول وقت
    const double span = qMax(1, total - start);       // المدة (أقلها 1)
    QRectF area = rect().adjusted(12, 14, -12, -34);  // مكان الأعمدة (تحت مكان للأرقام)
    auto xOf = [&](int t) { return area.left() + area.width() * (t - start) / span; }; // lambda: وقت -> بكسل

    QFont font = p.font();                            // الخط
    font.setPointSizeF(8.5);                          // صغير
    p.setFont(font);                                  // نستخدمه

    for (const auto& slice : m_slices) {              // لكل عمود
        QRectF bar(xOf(slice.start), area.top(), xOf(slice.end) - xOf(slice.start), area.height()); // المستطيل
        QString id = QString::fromStdString(slice.processId); // اسم الـ process
        if (id == "IDLE") {                           // المعالج فاضي
            p.setPen(QPen(QColor("#CBD5E1"), 1));     // حدود رمادي فاتح
            p.setBrush(QBrush(QColor("#CBD5E1"), Qt::BDiagPattern)); // تخطيط مايل
            p.drawRoundedRect(bar.adjusted(1, 0, -1, 0), 6, 6); // نرسمه
        } else {                                      // process
            QColor c = colorFor(id);                  // لونها
            p.setPen(Qt::NoPen);                      // من غير حدود
            p.setBrush(c);                            // الملا
            p.drawRoundedRect(bar.adjusted(1, 0, -1, 0), 6, 6); // عمود بحواف دايرية
        }                                             // آخر الشرط
        if (bar.width() > 22) {                       // نكتب الاسم لو فيه مكان
            p.setPen(id == "IDLE" ? Theme::muted() : QColor(Qt::white)); // أبيض على الألوان
            QFont bold = font;                        // نسخة من الخط
            bold.setBold(true);                       // تقيل
            p.setFont(bold);                          // نستخدمه
            p.drawText(bar, Qt::AlignCenter, id);     // الاسم في النص
            p.setFont(font);                          // نرجع الخط العادي
        }                                             // آخر الشرط
    }                                                 // آخر اللوب

    p.setPen(Theme::muted());                         // لون أرقام الوقت
    int lastLabelX = -1000;                           // آخر مكان كتبنا فيه رقم
    auto drawTime = [&](int t) {                      // lambda: نكتب رقم وقت
        double x = xOf(t);                            // مكانه
        if (x - lastLabelX < 18) return;              // قريب أوي من اللي قبله = منكتبهوش عشان ميدخلوش في بعض
        p.drawLine(QPointF(x, area.bottom() + 2), QPointF(x, area.bottom() + 6)); // شرطة صغيرة
        p.drawText(QRectF(x - 20, area.bottom() + 8, 40, 16), Qt::AlignCenter, QString::number(t)); // الرقم
        lastLabelX = static_cast<int>(x);             // نفتكر المكان
    };                                                // آخر الـ lambda
    drawTime(m_slices.front().start);                 // أول وقت
    for (const auto& slice : m_slices) drawTime(slice.end); // نهاية كل عمود
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Integration/ScanWorker.cpp
// ============================================================================
// ============================================================================
// ScanWorker.cpp
// [GUI - Integration] التنفيذ
// ============================================================================

namespace mds::gui {                                  // namespace الـ GUI

// [Constructor]
ScanWorker::ScanWorker(core::MalwareScanner& scanner, QObject* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QObject(parent), m_scanner(scanner) {}          // [Inheritance] constructor الأب QObject، وبعدين الـ reference

// ============================================================================
// [Functions]
// ============================================================================

void ScanWorker::runScan(const core::ScanRequest& request) { // تشغيل الفحص
    m_throttle.start();                               // نبدأ التايمر
    m_scanner.scan(request, this);                    // [Polymorphism] بنبعت this كـ IScanObserver*، والنداء blocking عادي لأننا مش في thread الواجهة
}                                                     // آخر الفانكشن

void ScanWorker::onScanStarted(size_t totalFiles) { // البداية
    emit scanStarted(static_cast<int>(totalFiles));   // emit = نبعت الـ signal
}                                                     // آخر الفانكشن

void ScanWorker::onFileScanned(const string& path, size_t index, size_t total) { // التقدم
    // لو بعتنا signal لكل ملف في فولدر كبير هنغرق طابور أحداث الواجهة
    if (index != total && m_throttle.elapsed() < 33) return; // أقل من 33ms عدت = منبعتش (إلا آخر ملف)
    m_throttle.restart();                             // نصفر التايمر
    emit progress(static_cast<int>(index), static_cast<int>(total), QString::fromStdString(path)); // نبعت
}                                                     // آخر الفانكشن

void ScanWorker::onThreatFound(const common::ThreatInfo& threat) { // تهديد
    emit threatFound(threat);                         // التهديدات بتتبعت دايماً من غير تقليل
}                                                     // آخر الفانكشن

void ScanWorker::onScanFinished(const common::ScanResult& result) { // النهاية
    emit finished(result);                            // نبعت النتيجة
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Integration/AppController.cpp
// ============================================================================
// ============================================================================
// AppController.cpp
// [GUI - Integration] تنفيذ طبقة الربط
// ============================================================================


#include <QCoreApplication>                           // مسار البرنامج
#include <QDir>                                       // الفولدرات
#include <QFile>                                      // الملفات
#include <QFileInfo>                                  // معلومات ملف
#include <QSettings>                                  // حفظ الإعدادات
#include <QStandardPaths>                             // فولدر AppData
#include <sstream>                                    // istringstream

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::common;                          // اختصار

namespace {                                           // حاجات داخلية
filesystem::path toPath(const QString& text) {   // [Functions] QString -> مسار
    return fileutil::fromUtf8(text.toStdString());    // عن طريق UTF-8
}                                                     // آخر الفانكشن
QString fromPath(const filesystem::path& p) { return QString::fromStdString(fileutil::toUtf8(p)); } // [Functions] مسار -> QString
} // namespace                                        // آخر الـ namespace الداخلي

// ############################################################################
// ##  [Constructor]                                                         ##
// ############################################################################
AppController::AppController(QObject* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QObject(parent),                                // [Inheritance] constructor الأب
      m_scanner(m_engine),                            // السكانر بيستخدم المحرك
      m_history(toPath(dataDirectory()) / "scan_history.tsv") { // ملف الـ history في AppData
    qRegisterMetaType<mds::common::ThreatInfo>();     // لازم عشان الـ signals بين الـ threads
    qRegisterMetaType<mds::common::ScanResult>();     // نفس الكلام
    qRegisterMetaType<mds::common::ScanType>();       // نفس الكلام
    qRegisterMetaType<mds::gui::ActivityEntry>();     // نفس الكلام

    loadSettings();                                   // نقرا الإعدادات
    reloadDatabase();                                 // نحمل الداتابيز
    m_scanner.applySettings(m_settings);              // نطبق الإعدادات
    m_history.load();                                 // الفحوصات القديمة

    m_worker = new ScanWorker(m_scanner);             // [Pointers] من غير أب لأنه هيتنقل لـ thread تاني
    m_worker->moveToThread(&m_scanThread);            // ننقله للـ thread بتاع الخلفية
    connect(&m_scanThread, &QThread::finished, m_worker, &QObject::deleteLater); // [Memory] لما الـ thread يخلص الـ worker يتمسح
    connect(m_worker, &ScanWorker::scanStarted, this, &AppController::handleWorkerStarted);   // [GUI] signal -> slot
    connect(m_worker, &ScanWorker::progress, this, &AppController::scanProgress);            // signal -> signal (بنعديه زي ما هو)
    connect(m_worker, &ScanWorker::threatFound, this, &AppController::handleWorkerThreat);    // تهديد
    connect(m_worker, &ScanWorker::finished, this, &AppController::handleWorkerFinished);     // نهاية
    m_scanThread.setObjectName("ScanThread");         // اسم للـ debugging
    m_scanThread.start();                             // نشغل الـ thread

    logActivity(QString("Application started - %1 signatures loaded").arg(databaseEntryCount()), "info"); // أول نشاط
    logActivity("OS module: " + QString::fromStdString(m_os.platformName()), "info");                    // النظام
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Destructor]                                                          ##
// ############################################################################
AppController::~AppController() {                     // الـ destructor
    m_scanner.requestStop();                          // نوقف أي فحص شغال
    m_scanThread.quit();                              // نخرج الـ thread من الـ event loop
    m_scanThread.wait();                              // نستناه يخلص قبل ما الأعضاء تتمسح (عشان ميستخدمش حاجة اتمسحت)
}                                                     // آخر الـ destructor (بعدها الأعضاء بتتمسح بالعكس تلقائياً)

QString AppController::dataDirectory() {              // فولدر الداتا
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation); // [OS] مكان AppData
    QDir().mkpath(dir);                               // نعمله أول مرة
    return dir;                                       // نرجعه
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [Functions] الفحص                                                     ##
// ############################################################################
QStringList AppController::targetsFor(ScanType type) const { // الأماكن
    QStringList list;                                 // النتيجة
    core::ScanRequest request{type, {}};              // طلب مؤقت
    for (const auto& p : m_scanner.resolveTargets(request)) list << fromPath(p); // نحول كل مسار
    return list;                                      // نرجع
}                                                     // آخر الفانكشن

bool AppController::startScan(ScanType type, const QStringList& customPaths) { // نبدأ فحص
    if (m_scanning) return false;                     // فحص واحد بس في نفس الوقت
    core::ScanRequest request;                        // الطلب
    request.type = type;                              // النوع
    for (const auto& path : customPaths) request.customTargets.push_back(toPath(path)); // الأماكن المخصصة
    if (type == ScanType::Custom && request.customTargets.empty()) return false; // مخصص من غير أماكن = لأ

    m_scanning = true;                                // بدأنا
    m_currentType = type;                             // النوع
    m_currentThreats.clear();                         // نفضي التهديدات
    m_scanner.applySettings(m_settings);              // آمن: الـ worker فاضي دلوقتي
    logActivity(QString::fromStdString(toString(type)) + " started", "info"); // نشاط
    QMetaObject::invokeMethod(m_worker, [worker = m_worker, request]() { worker->runScan(request); }, // lambda هتشتغل
                              Qt::QueuedConnection);  // جوه الـ worker thread مش هنا
    return true;                                      // بدأ
}                                                     // آخر الفانكشن

void AppController::stopScan() {                     // نوقف
    if (!m_scanning) return;                          // مفيش فحص
    m_scanner.requestStop();                          // atomic flag آمن بين الـ threads
    logActivity("Stop requested by user", "warning"); // نشاط
}                                                     // آخر الفانكشن

void AppController::handleWorkerStarted(int totalFiles) { // [GUI - slot] الـ worker بدأ
    emit scanStarted(m_currentType, totalFiles);      // نبلغ الصفحات
}                                                     // آخر الفانكشن

void AppController::handleWorkerThreat(const ThreatInfo& threat) { // [GUI - slot] تهديد
    m_currentThreats.push_back(threat);               // نحفظه
    emit threatDetected(threat);                      // نبلغ الصفحات
}                                                     // آخر الفانكشن

void AppController::handleWorkerFinished(const ScanResult& result) { // [GUI - slot] خلص
    m_scanning = false;                               // خلاص
    m_history.add(result);                            // نحفظ فوراً
    QString summary = QString("%1 %2: %3 files, %4 threat(s) in %5")               // ملخص
                          .arg(QString::fromStdString(toString(result.type())))    // النوع
                          .arg(QString::fromStdString(result.status()).toLower())  // الحالة
                          .arg(result.filesScanned())                              // الملفات
                          .arg(result.threatCount())                               // التهديدات
                          .arg(QString::fromStdString(str::formatDuration(result.durationSeconds()))); // المدة
    logActivity(summary, result.threatCount() > 0 ? "danger" : "success"); // أحمر لو فيه تهديدات
    emit scanFinished(result);                        // نبلغ
    emit historyChanged();                            // الـ history اتغير
}                                                     // آخر الفانكشن

optional<ScanResult> AppController::lastResult() const { // آخر نتيجة
    auto all = m_history.all();                       // الأحدث الأول
    if (all.empty()) return nullopt;             // مفيش
    return all.front();                               // الأولى
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [Functions] الـ history والتقارير                                     ##
// ############################################################################
bool AppController::exportReport(const QString& scanId, const QString& filePath) { // تصدير
    auto result = m_history.findById(scanId.toStdString()); // ندور على الفحص
    if (!result) return false;                        // مش موجود
    auto path = toPath(filePath);                     // المسار
    bool ok = core::ReportGenerator::exportToFile(*result, path, core::ReportGenerator::formatFromExtension(path)); // نكتب
    if (ok) logActivity("Report exported: " + QFileInfo(filePath).fileName(), "success"); // نشاط
    return ok;                                        // النتيجة
}                                                     // آخر الفانكشن

void AppController::clearHistory() {                  // مسح
    m_history.clear();                                // نمسح
    logActivity("Scan history cleared", "warning");   // نشاط
    emit historyChanged();                            // نبلغ
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [Functions] الإعدادات والداتابيز                                     ##
// ############################################################################
void AppController::updateSettings(const AppSettings& settings) { // تحديث الإعدادات
    m_settings = settings;                            // نحفظ في الذاكرة
    saveSettings();                                   // وعلى الديسك
    if (!m_scanning) m_scanner.applySettings(m_settings); // لو فيه فحص هتتطبق في الفحص الجاي
    logActivity("Settings updated", "info");          // نشاط
    emit settingsChanged();                           // نبلغ
}                                                     // آخر الفانكشن

void AppController::loadSettings() {                  // نقرا الإعدادات
    QSettings s;                                      // بيستخدم اسم الشركة والبرنامج من main()
    AppSettings d;                                    // الافتراضي
    m_settings.scan.recursive = s.value("scan/recursive", d.scan.recursive).toBool(); // فرعي
    m_settings.scan.maxFileSizeBytes = s.value("scan/maxFileSizeMB", qulonglong(d.scan.maxFileSizeBytes / (1024 * 1024))).toULongLong() * 1024 * 1024; // الحد بالميجا
    m_settings.scan.skipLargeFiles = s.value("scan/skipLargeFiles", d.scan.skipLargeFiles).toBool(); // تجاهل الكبير
    QStringList defaultExcluded;                      // الاستثناءات الافتراضية
    for (const auto& e : d.scan.excludedExtensions) defaultExcluded << QString::fromStdString(e); // نحولها
    QStringList excluded = s.value("scan/excluded", defaultExcluded).toStringList(); // نقرا
    m_settings.scan.excludedExtensions.clear();       // نفضي
    for (const auto& e : excluded) m_settings.scan.excludedExtensions.insert(e.trimmed().toLower().toStdString()); // نضيف
    m_settings.detection.enableHash = s.value("detect/hash", d.detection.enableHash).toBool();                // الهاش
    m_settings.detection.enableSignature = s.value("detect/signature", d.detection.enableSignature).toBool(); // السيجنتشر
    m_settings.detection.enableHeuristic = s.value("detect/heuristic", d.detection.enableHeuristic).toBool(); // الهيوريستك
    m_settings.detection.enableFileType = s.value("detect/filetype", d.detection.enableFileType).toBool();    // نوع الملف
    m_settings.detection.enableMetadata = s.value("detect/metadata", d.detection.enableMetadata).toBool();    // الخصائص
    m_settings.detection.heuristicThreshold = s.value("detect/threshold", d.detection.heuristicThreshold).toInt(); // الحد
}                                                     // آخر الفانكشن

void AppController::saveSettings() const {            // نحفظ الإعدادات
    QSettings s;                                      // [OS] في ويندوز بتتحفظ في الـ Registry
    s.setValue("scan/recursive", m_settings.scan.recursive);                                     // فرعي
    s.setValue("scan/maxFileSizeMB", qulonglong(m_settings.scan.maxFileSizeBytes / (1024 * 1024))); // الحد
    s.setValue("scan/skipLargeFiles", m_settings.scan.skipLargeFiles);                           // تجاهل الكبير
    QStringList excluded;                             // الاستثناءات
    for (const auto& e : m_settings.scan.excludedExtensions) excluded << QString::fromStdString(e); // نحولها
    s.setValue("scan/excluded", excluded);            // نحفظها
    s.setValue("detect/hash", m_settings.detection.enableHash);           // الهاش
    s.setValue("detect/signature", m_settings.detection.enableSignature); // السيجنتشر
    s.setValue("detect/heuristic", m_settings.detection.enableHeuristic); // الهيوريستك
    s.setValue("detect/filetype", m_settings.detection.enableFileType);   // نوع الملف
    s.setValue("detect/metadata", m_settings.detection.enableMetadata);   // الخصائص
    s.setValue("detect/threshold", m_settings.detection.heuristicThreshold); // الحد
}                                                     // آخر الفانكشن

void AppController::reloadDatabase() {                // نحمل الداتابيز
    if (m_scanning) return;                           // الـ detectors شغالين = مينفعش
    auto& db = m_engine.database();                   // [References] الداتابيز
    QString external = QCoreApplication::applicationDirPath() + "/signatures.db"; // الملف جنب الـ exe
    if (QFile::exists(external) && db.loadFromFile(toPath(external))) { // 1) لو موجود جنب البرنامج (اليوزر يقدر يعدله)
        db.setSourceDescription("signatures.db (application folder)");   // المصدر
    } else {                                          // غير كده
        QFile embedded(":/signatures/signatures.db"); // 2) النسخة اللي جوه الـ exe
        if (embedded.open(QIODevice::ReadOnly | QIODevice::Text)) { // لو اتفتحت
            db.clear();                               // نفضي
            istringstream input(embedded.readAll().toStdString()); // نحولها stream
            db.loadFromStream(input);                 // نقراها
            db.setSourceDescription("embedded resource"); // المصدر
        } else {                                      // لو فشلت كمان
            db.loadBuiltInDefaults();                 // 3) القيم المكتوبة في الكود
        }                                             // آخر الشرط
    }                                                 // آخر الشرط
    emit databaseChanged();                           // نبلغ
}                                                     // آخر الفانكشن

QString AppController::databaseSummary() const {      // ملخص الداتابيز
    const auto& db = m_engine.database();             // الداتابيز
    return QString("%1 hashes, %2 signatures, %3 heuristic indicators - source: %4") // النص
        .arg(db.hashCount()).arg(db.signatureCount()).arg(db.indicatorCount())       // الأعداد
        .arg(QString::fromStdString(db.sourceDescription()));                        // المصدر
}                                                     // آخر الفانكشن

QStringList AppController::enabledTechniques() const { // التقنيات الشغالة
    QStringList list;                                 // النتيجة
    for (const auto& detector : m_engine.detectors()) // لكل detector
        if (detector->isEnabled()) list << QString::fromStdString(detector->name()); // [Polymorphism] name() بتاعة الابن
    return list;                                      // نرجع
}                                                     // آخر الفانكشن

int AppController::generateSafeSamples(const QString& folder) { // العينات
    auto created = core::SafeSampleGenerator::generate(toPath(folder)); // نعملها
    logActivity(QString("%1 safe test samples created in %2").arg(created.size()).arg(folder), "info"); // نشاط
    return static_cast<int>(created.size());          // العدد
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [Functions] الأنشطة                                                   ##
// ############################################################################
void AppController::logActivity(const QString& text, const QString& level) { // نشاط جديد
    ActivityEntry entry{QDateTime::currentDateTime(), text, level}; // نعمله
    m_activity.prepend(entry);                        // الأحدث في الأول
    if (m_activity.size() > 100) m_activity.removeLast(); // أقصى 100
    emit activityAdded(entry);                        // نبلغ
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Dashboard/DashboardPage.cpp
// ============================================================================
// ============================================================================
// DashboardPage.cpp
// [GUI - Page] تنفيذ الداشبورد
// ============================================================================


#include <QGridLayout>                                // ترتيب شبكة
#include <QHBoxLayout>                                // أفقي
#include <QLabel>                                     // labels
#include <QListWidget>                                // لستة
#include <QPushButton>                                // زراير
#include <QVBoxLayout>                                // رأسي

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::common;                          // اختصار

// ############################################################################
// ##  [Constructor] + [GUI] بناء الصفحة                                     ##
// ############################################################################
DashboardPage::DashboardPage(AppController& controller, QWidget* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QWidget(parent), m_controller(controller) {     // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // اسم الستايل
    auto* root = new QVBoxLayout(this);               // الترتيب الرئيسي رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش الصفحة
    root->setSpacing(18);                             // المسافة بين الأجزاء

    // ---------------- الكارت الكبير: حالة الحماية ----------------
    auto* hero = makeCard(this, "HeroCard");          // كارت بتدرج فاتح
    auto* heroLayout = new QHBoxLayout(hero);         // أفقي
    heroLayout->setContentsMargins(28, 24, 28, 24);   // هوامش
    heroLayout->setSpacing(24);                       // مسافات
    m_heroIcon = new QLabel(hero);                    // الأيقونة
    m_heroIcon->setFixedSize(88, 88);                 // حجمها
    heroLayout->addWidget(m_heroIcon);                // نضيفها
    auto* heroTexts = new QVBoxLayout;                // النصوص رأسي
    m_heroTitle = makeLabel("", "HeroTitle", hero);   // العنوان
    m_heroText = makeLabel("", "HeroText", hero);     // الشرح
    m_heroText->setWordWrap(true);                    // يلف لو طويل
    heroTexts->addStretch();                          // مسافة مرنة فوق
    heroTexts->addWidget(m_heroTitle);                // العنوان
    heroTexts->addWidget(m_heroText);                 // الشرح
    heroTexts->addStretch();                          // مسافة مرنة تحت
    heroLayout->addLayout(heroTexts, 1);              // ياخدوا الباقي
    m_heroButton = new QPushButton("Run Quick Scan", hero); // الزرار
    m_heroButton->setObjectName("PrimaryButton");     // أزرق
    m_heroButton->setMinimumWidth(170);               // عرضه
    m_heroButton->setMinimumHeight(42);               // ارتفاعه
    m_heroButton->setCursor(Qt::PointingHandCursor);  // الماوس إيد
    heroLayout->addWidget(m_heroButton, 0, Qt::AlignVCenter); // في النص رأسياً
    root->addWidget(hero);                            // الكارت في الصفحة
    connect(m_heroButton, &QPushButton::clicked, this, [this]() { // [GUI] لما يتداس
        if (m_heroButton->property("showThreats").toBool()) emit openThreatsRequested(); // لو فيه تهديدات نروح لهم
        else emit quickScanRequested();               // غير كده Quick Scan
    });                                               // آخر الـ lambda

    // ---------------- كروت الأرقام ----------------
    auto* cards = new QGridLayout;                    // شبكة
    cards->setSpacing(18);                            // المسافات
    m_filesCard = new StatCard("Files Scanned", IconType::File, Theme::blue(), this);          // الملفات
    m_threatsCard = new StatCard("Threats Detected", IconType::Threat, Theme::danger(), this); // التهديدات
    m_lastScanCard = new StatCard("Last Scan", IconType::History, Theme::accent(), this);      // آخر فحص
    m_databaseCard = new StatCard("Signature Database", IconType::Shield, Theme::success(), this); // الداتابيز
    cards->addWidget(m_filesCard, 0, 0);              // عمود 0
    cards->addWidget(m_threatsCard, 0, 1);            // عمود 1
    cards->addWidget(m_lastScanCard, 0, 2);           // عمود 2
    cards->addWidget(m_databaseCard, 0, 3);           // عمود 3
    root->addLayout(cards);                           // نضيف الشبكة

    // ---------------- تحت: الأنشطة + الملخص ----------------
    auto* bottom = new QHBoxLayout;                   // أفقي
    bottom->setSpacing(18);                           // المسافة

    auto* activityCard = makeCard(this);              // كارت الأنشطة
    auto* activityLayout = new QVBoxLayout(activityCard); // رأسي
    activityLayout->setContentsMargins(20, 18, 20, 18); // هوامش
    activityLayout->addWidget(makeLabel("Recent Activity", "CardTitle", activityCard)); // العنوان
    m_activityList = new QListWidget(activityCard);   // اللستة
    m_activityList->setFocusPolicy(Qt::NoFocus);      // من غير إطار تركيز
    m_activityList->setSelectionMode(QAbstractItemView::NoSelection); // مش بتتختار
    activityLayout->addWidget(m_activityList, 1);     // تاخد الباقي
    bottom->addWidget(activityCard, 3);               // 3 أجزاء من العرض

    auto* overviewCard = makeCard(this);              // كارت الملخص
    auto* overviewLayout = new QVBoxLayout(overviewCard); // رأسي
    overviewLayout->setContentsMargins(20, 18, 20, 18); // هوامش
    overviewLayout->setSpacing(10);                   // مسافات
    overviewLayout->addWidget(makeLabel("Security Overview", "CardTitle", overviewCard)); // العنوان
    overviewLayout->addWidget(makeLabel("Active detection techniques", "MutedLabel", overviewCard)); // عنوان فرعي
    m_techniquesLabel = new QLabel(overviewCard);     // التقنيات
    m_techniquesLabel->setWordWrap(true);             // يلف
    overviewLayout->addWidget(m_techniquesLabel);     // نضيف
    overviewLayout->addSpacing(8);                    // مسافة
    overviewLayout->addWidget(makeLabel("Operating System module", "MutedLabel", overviewCard)); // عنوان فرعي
    m_osLabel = new QLabel(overviewCard);             // حالة الـ OS
    m_osLabel->setWordWrap(true);                     // يلف
    overviewLayout->addWidget(m_osLabel);             // نضيف
    overviewLayout->addStretch();                     // مسافة مرنة
    overviewLayout->addWidget(makeLabel("Files are only read, never executed. Detection is local and explainable.", // ملحوظة
                                        "HintLabel", overviewCard));                                               // باهتة
    bottom->addWidget(overviewCard, 2);               // جزئين من العرض
    root->addLayout(bottom, 1);                       // ياخد الباقي

    // ---------------- [GUI] التحديث اللايف من الـ controller (signals -> slots) ----------------
    connect(&m_controller, &AppController::historyChanged, this, &DashboardPage::refresh);   // الـ history اتغير
    connect(&m_controller, &AppController::settingsChanged, this, &DashboardPage::refresh);  // الإعدادات
    connect(&m_controller, &AppController::databaseChanged, this, &DashboardPage::refresh);  // الداتابيز
    connect(&m_controller, &AppController::scanStarted, this, &DashboardPage::refresh);      // فحص بدأ
    connect(&m_controller, &AppController::activityAdded, this,                              // نشاط جديد
            [this](const ActivityEntry& entry) { addActivityItem(entry, true); });          // نضيفه فوق

    for (const auto& entry : m_controller.activity()) addActivityItem(entry, false); // الأنشطة اللي حصلت قبل ما الصفحة تتعمل
    refresh();                                        // أول عرض
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions]                                                           ##
// ############################################################################
void DashboardPage::addActivityItem(const ActivityEntry& entry, bool atTop) { // نضيف نشاط
    QColor color = entry.level == "danger" ? Theme::danger()        // أحمر
                 : entry.level == "warning" ? Theme::warning()      // برتقالي
                 : entry.level == "success" ? Theme::success() : Theme::accent(); // أخضر أو أزرق
    auto* item = new QListWidgetItem(entry.time.toString("hh:mm:ss") + "    " + entry.text); // الوقت + النص
    item->setIcon(IconFactory::icon(entry.level == "danger" ? IconType::ShieldAlert : IconType::Shield, color, 32)); // الأيقونة
    if (atTop) m_activityList->insertItem(0, item); else m_activityList->addItem(item); // فوق أو تحت
    while (m_activityList->count() > 100) delete m_activityList->takeItem(m_activityList->count() - 1); // [Memory] نمسح الزيادة بـ delete
}                                                     // آخر الفانكشن

void DashboardPage::refresh() {                       // [GUI - slot] نحدث الصفحة
    auto last = m_controller.lastResult();            // آخر فحص
    bool threatsInLast = last && last->threatCount() > 0; // فيه تهديدات؟

    if (m_controller.isScanning()) {                  // حالة 1: فحص شغال
        m_heroIcon->setPixmap(IconFactory::pixmap(IconType::Scan, Theme::accent(), 88)); // أيقونة البحث
        m_heroTitle->setText("Scan in progress");     // العنوان
        m_heroText->setText("The scanner is analysing files in the background. You can keep using the application."); // الشرح
        m_heroButton->setText("View Scan");           // الزرار
        m_heroButton->setProperty("showThreats", false); // يروح للفحص
    } else if (threatsInLast) {                       // حالة 2: فيه تهديدات
        m_heroIcon->setPixmap(IconFactory::pixmap(IconType::ShieldAlert, Theme::danger(), 88)); // درع أحمر
        m_heroTitle->setText("Threats need your attention"); // العنوان
        m_heroText->setText(QString("The last scan found %1 threat(s) in %2 file(s). Highest severity: %3.") // الشرح
                                .arg(last->threatCount()).arg(last->infectedFileCount())             // الأعداد
                                .arg(toQ(toString(last->highestSeverity()))));                       // الأخطر
        m_heroButton->setText("Review Threats");      // الزرار
        m_heroButton->setProperty("showThreats", true); // يروح للتهديدات
    } else {                                          // حالة 3: آمن
        m_heroIcon->setPixmap(IconFactory::logo(88)); // اللوجو الجديد
        m_heroTitle->setText(last ? "Your device is protected" : "Ready to protect your device"); // العنوان
        m_heroText->setText(last ? "No threats were found in the last scan. Run regular scans to stay safe."           // لو فيه فحص قبل كده
                                 : "No scan has been performed yet. Start with a Quick Scan of your common folders."); // لو أول مرة
        m_heroButton->setText("Run Quick Scan");      // الزرار
        m_heroButton->setProperty("showThreats", false); // Quick Scan
    }                                                 // آخر الشرط

    m_filesCard->setValue(QString::number(m_controller.totalFilesScanned())); // عدد الملفات
    m_filesCard->setSubtitle(QString("across %1 scan(s)").arg(m_controller.history().size())); // في كام فحص
    m_threatsCard->setValue(QString::number(m_controller.totalThreats()));    // عدد التهديدات
    m_threatsCard->setSubtitle("all recorded scans");                         // السطر الصغير
    if (last) {                                       // لو فيه فحص
        m_lastScanCard->setValue(toQ(toString(last->type())).replace(" Scan", "")); // النوع من غير كلمة Scan
        m_lastScanCard->setSubtitle(toQ(str::formatTime(last->startTime())));      // الوقت
    } else {                                          // مفيش
        m_lastScanCard->setValue("Never");            // ولا مرة
        m_lastScanCard->setSubtitle("no scans yet");  // لسه
    }                                                 // آخر الشرط
    m_databaseCard->setValue(QString::number(m_controller.databaseEntryCount())); // عدد الـ entries
    m_databaseCard->setSubtitle("local trusted entries"); // السطر الصغير

    QStringList techniques = m_controller.enabledTechniques(); // التقنيات
    m_techniquesLabel->setText(techniques.isEmpty() ? "None (all techniques are disabled in Settings)" // لو كلها مقفولة
                                                    : "• " + techniques.join("\n• "));       // لستة بنقط
    auto& monitor = m_controller.osManager().systemMonitor(); // [Polymorphism] بنكلم الـ interface
    m_osLabel->setText(QString("• Platform: %1\n• Real monitoring: %2\n• Scheduling & memory: educational simulation") // النص
                           .arg(toQ(monitor.platformName()))                              // النظام
                           .arg(monitor.isSupported() ? "available" : "not supported"));  // مدعوم؟
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/ScanCenter/ScanCenterPage.cpp
// ============================================================================
// ============================================================================
// ScanCenterPage.cpp
// [GUI - Page] تنفيذ مركز الفحص
// ============================================================================


#include <QButtonGroup>                               // جروب زراير
#include <QDateTime>                                  // الوقت
#include <QDir>                                       // الفواصل
#include <QFileDialog>                                // نافذة اختيار ملفات
#include <QFileInfo>                                  // فولدر ولا ملف
#include <QFontMetrics>                               // قياس النص
#include <QHBoxLayout>                                // أفقي
#include <QLabel>                                     // labels
#include <QListWidget>                                // لستة
#include <QMessageBox>                                // رسايل
#include <QPlainTextEdit>                             // السجل
#include <QProgressBar>                               // شريط التقدم
#include <QPushButton>                                // زراير
#include <QTimer>                                     // تايمر
#include <QVBoxLayout>                                // رأسي

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::common;                          // اختصار

namespace {                                           // حاجات داخلية
// [Functions] [GUI] زرار كبير لنوع فحص (سطرين: عنوان + شرح)
QPushButton* makeScanOption(const QString& title, const QString& text, IconType icon, QWidget* parent) { // بيرجع pointer
    auto* button = new QPushButton(title + "\n" + text, parent); // النص سطرين
    button->setObjectName("ScanOption");              // الستايل
    button->setCheckable(true);                       // بيفضل متداس (زي radio)
    button->setIcon(IconFactory::navIcon(icon));      // أيقونة رمادي/أزرق
    button->setIconSize(QSize(30, 30));               // حجمها
    button->setMinimumHeight(80);                     // ارتفاعه
    button->setCursor(Qt::PointingHandCursor);        // الماوس إيد
    return button;                                    // نرجعه
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ############################################################################
// ##  [Constructor] + [GUI] بناء الصفحة                                     ##
// ############################################################################
ScanCenterPage::ScanCenterPage(AppController& controller, QWidget* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QWidget(parent), m_controller(controller) {     // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // الستايل
    auto* root = new QVBoxLayout(this);               // رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش
    root->setSpacing(18);                             // مسافات

    // ---------------- اختيار نوع الفحص ----------------
    auto* options = new QHBoxLayout;                  // أفقي
    options->setSpacing(18);                          // مسافات
    m_typeGroup = new QButtonGroup(this);             // جروب
    m_typeGroup->setExclusive(true);                  // واحد بس متداس (زي radio buttons)
    auto* quick = makeScanOption("Quick Scan", "Downloads, Desktop, Documents, Temp", IconType::Scan, this); // سريع
    auto* full = makeScanOption("Full Scan", "Entire user profile folder", IconType::Shield, this);          // كامل
    auto* custom = makeScanOption("Custom Scan", "Folders or files you choose", IconType::Folder, this);     // مخصص
    m_typeGroup->addButton(quick, static_cast<int>(ScanType::Quick));   // ID = قيمة الـ enum
    m_typeGroup->addButton(full, static_cast<int>(ScanType::Full));     // ID
    m_typeGroup->addButton(custom, static_cast<int>(ScanType::Custom)); // ID
    quick->setChecked(true);                          // السريع مختار في الأول
    options->addWidget(quick);                        // نضيف
    options->addWidget(full);                         // نضيف
    options->addWidget(custom);                       // نضيف
    root->addLayout(options);                         // للصفحة

    // ---------------- النص: الأماكن + التقدم ----------------
    auto* middle = new QHBoxLayout;                   // أفقي
    middle->setSpacing(18);                           // مسافة

    auto* targetsCard = makeCard(this);               // كارت الأماكن
    auto* targetsLayout = new QVBoxLayout(targetsCard); // رأسي
    targetsLayout->setContentsMargins(20, 18, 20, 18); // هوامش
    targetsLayout->addWidget(makeLabel("Scan Targets", "CardTitle", targetsCard)); // العنوان
    m_targetsHint = makeLabel("", "HintLabel", targetsCard); // التلميح
    m_targetsHint->setWordWrap(true);                 // يلف
    targetsLayout->addWidget(m_targetsHint);          // نضيف
    m_targets = new QListWidget(targetsCard);         // اللستة
    targetsLayout->addWidget(m_targets, 1);           // تاخد الباقي
    auto* targetButtons = new QHBoxLayout;            // زراير
    m_addFolder = new QPushButton(IconFactory::icon(IconType::Folder, Theme::text(), 32), "Add Folder", targetsCard); // فولدر
    m_addFile = new QPushButton(IconFactory::icon(IconType::File, Theme::text(), 32), "Add File", targetsCard);       // ملف
    m_removeTarget = new QPushButton("Remove", targetsCard); // حذف
    targetButtons->addWidget(m_addFolder);            // نضيف
    targetButtons->addWidget(m_addFile);              // نضيف
    targetButtons->addWidget(m_removeTarget);         // نضيف
    targetButtons->addStretch();                      // مسافة مرنة
    targetsLayout->addLayout(targetButtons);          // نضيف
    middle->addWidget(targetsCard, 2);                // جزئين

    auto* progressCard = makeCard(this);              // كارت التقدم
    auto* progressLayout = new QVBoxLayout(progressCard); // رأسي
    progressLayout->setContentsMargins(20, 18, 20, 18); // هوامش
    progressLayout->setSpacing(12);                   // مسافات
    progressLayout->addWidget(makeLabel("Scan Progress", "CardTitle", progressCard)); // العنوان
    m_progress = new QProgressBar(progressCard);      // الشريط
    m_progress->setRange(0, 100);                     // من 0 لـ 100
    m_progress->setValue(0);                          // فاضي
    progressLayout->addWidget(m_progress);            // نضيف
    m_currentFile = makeLabel("Idle", "MutedLabel", progressCard); // الملف الحالي
    m_currentFile->setMinimumWidth(100);              // أقل عرض
    progressLayout->addWidget(m_currentFile);         // نضيف
    auto* counters = new QHBoxLayout;                 // العدادات
    m_filesLabel = makeLabel("Files: 0 / 0", "CardTitle", progressCard);   // الملفات
    m_threatsLabel = makeLabel("Threats: 0", "CardTitle", progressCard);   // التهديدات
    m_elapsedLabel = makeLabel("Elapsed: 0s", "CardTitle", progressCard);  // المدة
    counters->addWidget(m_filesLabel);                // نضيف
    counters->addWidget(m_threatsLabel);              // نضيف
    counters->addWidget(m_elapsedLabel);              // نضيف
    progressLayout->addLayout(counters);              // نضيف
    progressLayout->addStretch();                     // مسافة مرنة
    auto* actions = new QHBoxLayout;                  // الزراير
    m_startButton = new QPushButton("Start Scan", progressCard); // Start
    m_startButton->setObjectName("PrimaryButton");    // أزرق
    m_startButton->setMinimumHeight(42);              // ارتفاع
    m_startButton->setCursor(Qt::PointingHandCursor); // إيد
    m_stopButton = new QPushButton("Stop", progressCard); // Stop
    m_stopButton->setObjectName("DangerButton");      // أحمر فاتح
    m_stopButton->setMinimumHeight(42);               // ارتفاع
    m_stopButton->setEnabled(false);                  // مقفول لحد ما الفحص يبدأ
    actions->addWidget(m_startButton, 2);             // جزئين
    actions->addWidget(m_stopButton, 1);              // جزء
    progressLayout->addLayout(actions);               // نضيف
    middle->addWidget(progressCard, 3);               // 3 أجزاء
    root->addLayout(middle, 2);                       // للصفحة

    // ---------------- السجل اللايف ----------------
    auto* logCard = makeCard(this);                   // كارت
    auto* logLayout = new QVBoxLayout(logCard);       // رأسي
    logLayout->setContentsMargins(20, 18, 20, 18);    // هوامش
    logLayout->addWidget(makeLabel("Live Scan Activity", "CardTitle", logCard)); // العنوان
    m_log = new QPlainTextEdit(logCard);              // السجل
    m_log->setReadOnly(true);                         // قراية بس
    m_log->setMaximumBlockCount(2000);                // أقصى 2000 سطر عشان الذاكرة
    logLayout->addWidget(m_log, 1);                   // ياخد الباقي
    root->addWidget(logCard, 2);                      // للصفحة

    m_clock = new QTimer(this);                       // تايمر "المدة" كل ثانية
    m_clock->setInterval(1000);                       // 1000ms
    connect(m_clock, &QTimer::timeout, this, [this]() { // [GUI] كل ثانية
        m_elapsedLabel->setText("Elapsed: " + toQ(str::formatDuration(m_elapsed.elapsed() / 1000.0))); // نحدث
    });                                               // آخر الـ lambda

    // ---------------- [GUI] التوصيلات (signals -> slots) ----------------
    connect(m_typeGroup, &QButtonGroup::idClicked, this, [this](int) { updateTargetsPreview(); }); // تغيير النوع
    connect(m_addFolder, &QPushButton::clicked, this, [this]() {              // إضافة فولدر
        QString dir = QFileDialog::getExistingDirectory(this, "Select a folder to scan"); // نافذة اختيار
        if (!dir.isEmpty() && !m_customTargets.contains(dir)) m_customTargets << dir;   // نضيفه لو جديد
        updateTargetsPreview();                                                         // نحدث
    });                                                                       // آخر الـ lambda
    connect(m_addFile, &QPushButton::clicked, this, [this]() {                // إضافة ملفات
        for (const auto& f : QFileDialog::getOpenFileNames(this, "Select files to scan")) // نافذة اختيار
            if (!m_customTargets.contains(f)) m_customTargets << f;                       // نضيف الجديد
        updateTargetsPreview();                                                           // نحدث
    });                                                                       // آخر الـ lambda
    connect(m_removeTarget, &QPushButton::clicked, this, [this]() {           // حذف
        int row = m_targets->currentRow();                                    // الصف المختار
        if (row >= 0 && row < m_customTargets.size()) m_customTargets.removeAt(row); // نشيله
        updateTargetsPreview();                                               // نحدث
    });                                                                       // آخر الـ lambda
    connect(m_startButton, &QPushButton::clicked, this, &ScanCenterPage::startSelectedScan);  // Start
    connect(m_stopButton, &QPushButton::clicked, &m_controller, &AppController::stopScan);    // Stop

    connect(&m_controller, &AppController::scanStarted, this, [this](ScanType, int total) { onScanStarted(total); }); // بدأ
    connect(&m_controller, &AppController::scanProgress, this, &ScanCenterPage::onProgress);  // تقدم
    connect(&m_controller, &AppController::threatDetected, this, &ScanCenterPage::onThreat);  // تهديد
    connect(&m_controller, &AppController::scanFinished, this, &ScanCenterPage::onFinished);  // خلص

    updateTargetsPreview();                           // أول عرض للأماكن
    appendLog("Ready. Select a scan type and press Start Scan."); // أول سطر
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions]                                                           ##
// ############################################################################
ScanType ScanCenterPage::selectedType() const {       // النوع المختار
    return static_cast<ScanType>(m_typeGroup->checkedId()); // الـ ID هو قيمة الـ enum
}                                                     // آخر الفانكشن

void ScanCenterPage::updateTargetsPreview() {         // [GUI - slot] نحدث لستة الأماكن
    bool custom = selectedType() == ScanType::Custom; // مخصص؟
    m_addFolder->setEnabled(custom && !m_controller.isScanning());    // التعديل للمخصص بس ووقت ما مفيش فحص
    m_addFile->setEnabled(custom && !m_controller.isScanning());      // نفس الكلام
    m_removeTarget->setEnabled(custom && !m_controller.isScanning()); // نفس الكلام
    m_targets->clear();                               // نفضي
    QStringList paths = custom ? m_customTargets : m_controller.targetsFor(selectedType()); // الأماكن
    m_targetsHint->setText(custom ? "Add the folders or files you want to scan."    // تلميح المخصص
                                  : "These locations are selected automatically:"); // تلميح التلقائي
    for (const auto& path : paths) {                  // لكل مكان
        IconType icon = QFileInfo(path).isDir() ? IconType::Folder : IconType::File; // فولدر ولا ملف
        m_targets->addItem(new QListWidgetItem(IconFactory::icon(icon, Theme::muted(), 32), // الأيقونة
                                               QDir::toNativeSeparators(path)));           // المسار بشكل ويندوز
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

void ScanCenterPage::startQuickScan() {               // [GUI - slot] من الداشبورد
    m_typeGroup->button(static_cast<int>(ScanType::Quick))->setChecked(true); // نختار السريع
    updateTargetsPreview();                           // نحدث
    startSelectedScan();                              // نبدأ
}                                                     // آخر الفانكشن

void ScanCenterPage::startSelectedScan() {            // [GUI - slot] Start
    QStringList custom;                               // الأماكن المخصصة
    if (selectedType() == ScanType::Custom) {         // لو مخصص
        custom = m_customTargets;                     // ناخدها
        if (custom.isEmpty()) {                       // فاضية
            QMessageBox::information(this, "Custom Scan", "Please add at least one folder or file to scan."); // رسالة
            return;                                   // منبدأش
        }                                             // آخر الشرط
    }                                                 // آخر الشرط
    if (!m_controller.startScan(selectedType(), custom)) return; // فيه فحص شغال أصلاً
    m_threatCount = 0;                                // نصفر
    m_log->clear();                                   // نفضي السجل
    m_progress->setRange(0, 0);                       // شريط "مشغول" وقت تجميع الملفات
    m_currentFile->setText("Collecting files...");    // الحالة
    m_filesLabel->setText("Files: 0 / 0");            // نصفر
    m_threatsLabel->setText("Threats: 0");            // نصفر
    m_elapsed.start();                                // نبدأ العد
    m_clock->start();                                 // نشغل التايمر
    setScanningUi(true);                              // نقفل الزراير
    appendLog(QString("%1 started").arg(toQ(toString(selectedType()))), Theme::accent().name()); // سطر أزرق
}                                                     // آخر الفانكشن

void ScanCenterPage::onScanStarted(int totalFiles) {  // [GUI - slot] بدأ
    m_progress->setRange(0, qMax(1, totalFiles));     // تقدم حقيقي من دلوقتي
    m_progress->setValue(0);                          // من الصفر
    m_filesLabel->setText(QString("Files: 0 / %1").arg(totalFiles)); // العداد
    appendLog(QString("%1 file(s) queued for analysis").arg(totalFiles)); // سطر
}                                                     // آخر الفانكشن

void ScanCenterPage::onProgress(int index, int total, const QString& file) { // [GUI - slot] تقدم
    m_progress->setValue(index);                      // الشريط
    m_filesLabel->setText(QString("Files: %1 / %2").arg(index).arg(total)); // العداد
    QFontMetrics metrics(m_currentFile->font());      // نقيس النص
    m_currentFile->setText(metrics.elidedText(QDir::toNativeSeparators(file), Qt::ElideMiddle, // نختصر المسار الطويل من النص
                                              qMax(100, m_currentFile->width())));            // على قد العرض
}                                                     // آخر الفانكشن

void ScanCenterPage::onThreat(const ThreatInfo& threat) { // [GUI - slot] تهديد
    ++m_threatCount;                                  // نزود
    m_threatsLabel->setText(QString("Threats: %1").arg(m_threatCount)); // العداد
    appendLog(QString("[%1] %2  ->  %3").arg(toQ(toString(threat.severity))).arg(toQ(threat.threatName)) // السطر
                  .arg(QDir::toNativeSeparators(toQ(threat.filePath))),                                // المسار
              Theme::severityColor(threat.severity).name());                                           // بلون الخطورة
}                                                     // آخر الفانكشن

void ScanCenterPage::onFinished(const ScanResult& result) { // [GUI - slot] خلص
    m_clock->stop();                                  // نوقف التايمر
    m_progress->setRange(0, 1);                       // نرجع الشريط عادي
    m_progress->setValue(1);                          // مليان
    m_currentFile->setText(QString("%1 - %2 files scanned, %3 unreadable") // الملخص
                               .arg(toQ(result.status())).arg(result.filesScanned()).arg(result.errorCount())); // الأرقام
    m_elapsedLabel->setText("Elapsed: " + toQ(str::formatDuration(result.durationSeconds()))); // المدة النهائية
    setScanningUi(false);                             // نفتح الزراير
    appendLog(QString("Scan %1: %2 threat(s) found in %3 file(s).")      // آخر سطر
                  .arg(toQ(result.status()).toLower()).arg(result.threatCount()).arg(result.infectedFileCount()), // الأرقام
              result.threatCount() ? Theme::danger().name() : Theme::success().name()); // أحمر أو أخضر
}                                                     // آخر الفانكشن

void ScanCenterPage::setScanningUi(bool scanning) {   // تفعيل/تعطيل
    m_startButton->setEnabled(!scanning);             // Start
    m_stopButton->setEnabled(scanning);               // Stop
    for (auto* b : m_typeGroup->buttons()) b->setEnabled(!scanning); // أنواع الفحص
    updateTargetsPreview();                           // زراير الأماكن
}                                                     // آخر الفانكشن

void ScanCenterPage::appendLog(const QString& text, const QString& color) { // سطر في السجل
    QString time = QDateTime::currentDateTime().toString("hh:mm:ss"); // الوقت
    QString escaped = text.toHtmlEscaped();           // نأمن النص للـ HTML
    QString line = color.isEmpty() ? QString("<span style='color:#94A3B8'>%1</span>  %2").arg(time, escaped) // من غير لون
                                   : QString("<span style='color:#94A3B8'>%1</span>  <span style='color:%2'>%3</span>") // بلون
                                         .arg(time, color, escaped);  // القيم
    m_log->appendHtml(line);                          // نضيف السطر
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/ThreatCenter/ThreatCenterPage.cpp
// ============================================================================
// ============================================================================
// ThreatCenterPage.cpp
// [GUI - Page] تنفيذ مركز التهديدات
// ============================================================================


#include <QClipboard>                                 // النسخ
#include <QComboBox>                                  // القوايم
#include <QDesktopServices>                           // فتح فولدر في الـ Explorer
#include <QDir>                                       // الفواصل
#include <QFileInfo>                                  // معلومات ملف
#include <QGridLayout>                                // شبكة
#include <QGuiApplication>                            // الـ clipboard
#include <QHBoxLayout>                                // أفقي
#include <QHeaderView>                                // رأس الجدول
#include <QLineEdit>                                  // خانة البحث
#include <QPushButton>                                // زراير
#include <QSplitter>                                  // فاصل قابل للسحب
#include <QTableWidget>                               // الجدول
#include <QTextBrowser>                               // التفاصيل
#include <QUrl>                                       // مسار كـ URL
#include <QVBoxLayout>                                // رأسي

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::common;                          // اختصار

namespace {                                           // حاجات داخلية
enum Column { ColThreat, ColSeverity, ColType, ColFile, ColTime, ColCount }; // [Enums] أرقام الأعمدة بأسماء

// ============================================================================
// [OOP: Inheritance + Polymorphism] خانة جدول بتترتب بالخطورة الرقمية
// (Critical > High > ...) بدل الترتيب الأبجدي. بنعمل override لـ operator<
// ============================================================================
class SeverityItem : public QTableWidgetItem {        // بيورث من QTableWidgetItem
public:                                               // العام
    SeverityItem(const QString& text, int rank) : QTableWidgetItem(text) { // [Constructor] بننادي constructor الأب
        setData(Qt::UserRole, rank);                  // نخزن الرقم المخفي
        setFlags(flags() & ~Qt::ItemIsEditable);      // read-only
    }                                                 // آخر الـ constructor
    bool operator<(const QTableWidgetItem& other) const override { // [Polymorphism] Qt بتناديها وقت الترتيب
        return data(Qt::UserRole).toInt() < other.data(Qt::UserRole).toInt(); // نقارن بالرقم
    }                                                 // آخر الفانكشن
};                                                    // آخر الكلاس
} // namespace                                        // آخر الـ namespace الداخلي

// ############################################################################
// ##  [Constructor] + [GUI] بناء الصفحة                                     ##
// ############################################################################
ThreatCenterPage::ThreatCenterPage(AppController& controller, QWidget* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QWidget(parent), m_controller(controller) {     // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // الستايل
    auto* root = new QVBoxLayout(this);               // رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش
    root->setSpacing(18);                             // مسافات

    // ---------------- كروت عدد كل خطورة ----------------
    auto* cards = new QGridLayout;                    // شبكة
    cards->setSpacing(18);                            // مسافات
    m_criticalCard = new StatCard("Critical", IconType::ShieldAlert, Theme::severityColor(Severity::Critical), this); // Critical
    m_highCard = new StatCard("High", IconType::Threat, Theme::severityColor(Severity::High), this);                 // High
    m_mediumCard = new StatCard("Medium", IconType::Threat, Theme::severityColor(Severity::Medium), this);           // Medium
    m_lowCard = new StatCard("Low", IconType::Shield, Theme::severityColor(Severity::Low), this);                    // Low
    cards->addWidget(m_criticalCard, 0, 0);           // نضيف
    cards->addWidget(m_highCard, 0, 1);               // نضيف
    cards->addWidget(m_mediumCard, 0, 2);             // نضيف
    cards->addWidget(m_lowCard, 0, 3);                // نضيف
    root->addLayout(cards);                           // للصفحة

    // ---------------- شريط الفلاتر ----------------
    auto* filters = new QHBoxLayout;                  // أفقي
    m_source = new QComboBox(this);                   // المصدر
    m_source->addItems({"Latest scan", "All scans in history"}); // الاختيارات
    m_severityFilter = new QComboBox(this);           // الخطورة
    m_severityFilter->addItems({"All severities", "Critical", "High", "Medium", "Low"}); // الاختيارات
    m_search = new QLineEdit(this);                   // البحث
    m_search->setPlaceholderText("Search threat name or file path..."); // نص باهت
    m_search->setClearButtonEnabled(true);            // زرار X للمسح
    filters->addWidget(makeLabel("Source", "MutedLabel", this));   // label
    filters->addWidget(m_source);                     // نضيف
    filters->addSpacing(12);                          // مسافة
    filters->addWidget(makeLabel("Severity", "MutedLabel", this)); // label
    filters->addWidget(m_severityFilter);             // نضيف
    filters->addSpacing(12);                          // مسافة
    filters->addWidget(m_search, 1);                  // ياخد الباقي
    root->addLayout(filters);                         // للصفحة

    // ---------------- الجدول + التفاصيل (بفاصل بيتسحب) ----------------
    auto* splitter = new QSplitter(Qt::Vertical, this); // فوق وتحت
    m_table = new QTableWidget(splitter);             // الجدول
    setupTable(m_table, {"Threat Name", "Severity", "Detection Type", "File Path", "Detected"}); // العناوين
    m_table->setSortingEnabled(true);                 // ترتيب بالضغط على العنوان
    m_table->horizontalHeader()->setSectionResizeMode(ColFile, QHeaderView::Stretch); // عمود الملف يتمط
    m_table->horizontalHeader()->setStretchLastSection(false); // الأخير لأ
    m_table->setColumnWidth(ColThreat, 260);          // عرض الاسم
    m_table->setColumnWidth(ColSeverity, 90);         // عرض الخطورة
    m_table->setColumnWidth(ColType, 120);            // عرض النوع
    m_table->setColumnWidth(ColTime, 150);            // عرض الوقت

    auto* detailsCard = makeCard(splitter);           // كارت التفاصيل
    auto* detailsLayout = new QVBoxLayout(detailsCard); // رأسي
    detailsLayout->setContentsMargins(20, 16, 20, 16); // هوامش
    auto* detailsHeader = new QHBoxLayout;            // العنوان والزراير
    detailsHeader->addWidget(makeLabel("Threat Details", "CardTitle", detailsCard)); // العنوان
    detailsHeader->addStretch();                      // مسافة مرنة
    m_copyPath = new QPushButton("Copy Path", detailsCard); // نسخ
    m_openLocation = new QPushButton(IconFactory::icon(IconType::Folder, Theme::text(), 32), "Open File Location", detailsCard); // فتح المكان
    detailsHeader->addWidget(m_copyPath);             // نضيف
    detailsHeader->addWidget(m_openLocation);         // نضيف
    detailsLayout->addLayout(detailsHeader);          // نضيف
    m_details = new QTextBrowser(detailsCard);        // التفاصيل HTML
    m_details->setOpenLinks(false);                   // مفيش لينكات
    detailsLayout->addWidget(m_details, 1);           // ياخد الباقي
    splitter->addWidget(m_table);                     // فوق
    splitter->addWidget(detailsCard);                 // تحت
    splitter->setStretchFactor(0, 3);                 // الجدول أكبر
    splitter->setStretchFactor(1, 2);                 // التفاصيل أصغر
    root->addWidget(splitter, 1);                     // ياخد الباقي

    // ---------------- [GUI] التوصيلات ----------------
    connect(m_source, &QComboBox::currentIndexChanged, this, &ThreatCenterPage::reload);           // تغيير المصدر
    connect(m_severityFilter, &QComboBox::currentIndexChanged, this, &ThreatCenterPage::applyFilter); // تغيير الفلتر
    connect(m_search, &QLineEdit::textChanged, this, &ThreatCenterPage::applyFilter);              // الكتابة في البحث
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &ThreatCenterPage::showDetails);   // اختيار صف
    connect(m_copyPath, &QPushButton::clicked, this, [this]() {                // نسخ المسار
        int row = m_table->currentRow();                                       // الصف
        if (row < 0) return;                                                   // مفيش
        int index = m_table->item(row, ColThreat)->data(Qt::UserRole).toInt(); // رقمه في m_threats
        QGuiApplication::clipboard()->setText(QDir::toNativeSeparators(toQ(m_threats[index].filePath))); // ننسخ
    });                                                                        // آخر الـ lambda
    connect(m_openLocation, &QPushButton::clicked, this, [this]() {            // فتح المكان
        int row = m_table->currentRow();                                       // الصف
        if (row < 0) return;                                                   // مفيش
        int index = m_table->item(row, ColThreat)->data(Qt::UserRole).toInt(); // الرقم
        QFileInfo info(toQ(m_threats[index].filePath));                        // بنفتح الفولدر بس، عمرنا ما بنشغل الملف
        QDesktopServices::openUrl(QUrl::fromLocalFile(info.absolutePath()));   // [OS] يفتح الـ Explorer
    });                                                                        // آخر الـ lambda

    connect(&m_controller, &AppController::scanStarted, this, [this]() {       // فحص جديد بدأ
        if (m_source->currentIndex() == 0) reload();                           // لو "آخر فحص" نفضي
    });                                                                        // آخر الـ lambda
    connect(&m_controller, &AppController::threatDetected, this, [this](const ThreatInfo& threat) { // تهديد لايف
        if (m_source->currentIndex() != 0) return;                             // لايف في "آخر فحص" بس
        m_threats.push_back(threat);                                           // نضيفه للداتا
        m_table->setSortingEnabled(false);                                     // نوقف الترتيب وقت الإضافة
        appendRow(threat, static_cast<int>(m_threats.size()) - 1);             // صف جديد
        m_table->setSortingEnabled(true);                                      // نرجع الترتيب
        updateCounters();                                                      // الكروت
        applyFilter();                                                         // الفلتر
    });                                                                        // آخر الـ lambda
    connect(&m_controller, &AppController::historyChanged, this, &ThreatCenterPage::reload); // الـ history اتغير
    reload();                                         // أول عرض
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions]                                                           ##
// ############################################################################
void ThreatCenterPage::reload() {                     // [GUI - slot] نبني الجدول من الأول
    m_threats.clear();                                // نفضي
    if (m_controller.isScanning() && m_source->currentIndex() == 0) { // فحص شغال دلوقتي
        m_threats = m_controller.currentThreats();    // تهديداته اللايف
    } else if (m_source->currentIndex() == 0) {       // آخر فحص
        if (auto last = m_controller.lastResult())    // لو موجود
            for (const auto& t : last->threats()) m_threats.push_back(t); // تهديداته
    } else {                                          // كل الـ history
        for (const auto& result : m_controller.history())         // كل فحص
            for (const auto& t : result.threats()) m_threats.push_back(t); // كل تهديد
    }                                                 // آخر الشرط

    m_table->setSortingEnabled(false);                // أسرع في الإضافة الكتير
    m_table->setRowCount(0);                          // نفضي الجدول
    for (int i = 0; i < static_cast<int>(m_threats.size()); ++i) appendRow(m_threats[i], i); // الصفوف
    m_table->setSortingEnabled(true);                 // نرجع الترتيب
    m_table->sortByColumn(ColSeverity, Qt::DescendingOrder); // الأخطر فوق
    updateCounters();                                 // الكروت
    applyFilter();                                    // الفلتر
    m_details->setHtml("<p style='color:#94A3B8'>Select a threat to see why it was detected.</p>"); // رسالة
}                                                     // آخر الفانكشن

void ThreatCenterPage::appendRow(const ThreatInfo& t, int sourceIndex) { // صف جديد
    int row = m_table->rowCount();                    // رقم الصف الجديد
    m_table->insertRow(row);                          // نضيفه
    auto* name = makeItem(toQ(t.threatName));         // خانة الاسم
    name->setData(Qt::UserRole, sourceIndex);         // نربط الصف برقمه في m_threats (عشان الترتيب بيغير الصفوف)
    name->setIcon(IconFactory::icon(t.severity >= Severity::High ? IconType::ShieldAlert : IconType::Threat, // أيقونة حسب الخطورة
                                    Theme::severityColor(t.severity), 32));                                  // بلونها
    m_table->setItem(row, ColThreat, name);           // نحطها

    auto* severity = new SeverityItem(toQ(toString(t.severity)), static_cast<int>(t.severity)); // خانة الخطورة (بترتيب رقمي)
    severity->setForeground(Theme::severityColor(t.severity)); // بلونها
    m_table->setItem(row, ColSeverity, severity);     // نحطها
    m_table->setItem(row, ColType, makeItem(toQ(toString(t.detectionType))));          // التقنية
    m_table->setItem(row, ColFile, makeItem(QDir::toNativeSeparators(toQ(t.filePath)))); // الملف
    m_table->setItem(row, ColTime, makeItem(toQ(str::formatTime(t.detectedAt))));      // الوقت
}                                                     // آخر الفانكشن

void ThreatCenterPage::applyFilter() {                // [GUI - slot] الفلتر
    QString severity = m_severityFilter->currentIndex() == 0 ? QString() : m_severityFilter->currentText(); // الخطورة المختارة
    QString needle = m_search->text().trimmed();      // كلمة البحث
    for (int row = 0; row < m_table->rowCount(); ++row) { // لكل صف
        bool ok = severity.isEmpty() || m_table->item(row, ColSeverity)->text() == severity; // الخطورة مطابقة؟
        if (ok && !needle.isEmpty())                  // لو فيه بحث
            ok = m_table->item(row, ColThreat)->text().contains(needle, Qt::CaseInsensitive) || // في الاسم
                 m_table->item(row, ColFile)->text().contains(needle, Qt::CaseInsensitive);     // أو في المسار
        m_table->setRowHidden(row, !ok);              // نخبي بدل ما نمسح
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

void ThreatCenterPage::updateCounters() {             // الكروت
    int counts[5] = {0, 0, 0, 0, 0};                  // [Arrays] عداد لكل خطورة
    for (const auto& t : m_threats) ++counts[static_cast<int>(t.severity)]; // نعد
    m_criticalCard->setValue(QString::number(counts[4])); // Critical
    m_highCard->setValue(QString::number(counts[3]));     // High
    m_mediumCard->setValue(QString::number(counts[2]));   // Medium
    m_lowCard->setValue(QString::number(counts[1]));      // Low
    QString caption = m_source->currentIndex() == 0 ? "latest scan" : "all history"; // السطر الصغير
    for (auto* card : {m_criticalCard, m_highCard, m_mediumCard, m_lowCard}) card->setSubtitle(caption); // للكل
}                                                     // آخر الفانكشن

void ThreatCenterPage::showDetails() {                // [GUI - slot] التفاصيل
    int row = m_table->currentRow();                  // الصف
    bool valid = row >= 0 && m_table->item(row, ColThreat); // صالح؟
    m_copyPath->setEnabled(valid);                    // الزراير
    m_openLocation->setEnabled(valid);                // الزراير
    if (!valid) return;                               // مفيش
    const ThreatInfo& t = m_threats[m_table->item(row, ColThreat)->data(Qt::UserRole).toInt()]; // [References] التهديد
    QString color = Theme::severityColor(t.severity).name(); // لونه
    m_details->setHtml(QString(                       // HTML التفاصيل
        "<h3 style='color:%1;margin:0'>%2</h3>"       // الاسم
        "<table cellspacing='6' style='margin-top:8px'>" // جدول
        "<tr><td style='color:#64748B'>Severity</td><td style='color:%1'><b>%3</b></td></tr>"   // الخطورة
        "<tr><td style='color:#64748B'>Detection type</td><td>%4</td></tr>"                     // التقنية
        "<tr><td style='color:#64748B'>File</td><td>%5</td></tr>"                               // الملف
        "<tr><td style='color:#64748B'>Detected at</td><td>%6</td></tr>"                        // الوقت
        "<tr><td style='color:#64748B' valign='top'>Why</td><td>%7</td></tr></table>"           // السبب
        "<p style='color:#94A3B8'>The file was only read and analysed &mdash; it was never executed.</p>") // ملحوظة
        .arg(color, toQ(t.threatName).toHtmlEscaped(), toQ(toString(t.severity)),               // القيم 1-3
             toQ(toString(t.detectionType)), QDir::toNativeSeparators(toQ(t.filePath)).toHtmlEscaped(), // 4-5
             toQ(str::formatTime(t.detectedAt)), toQ(t.details).toHtmlEscaped()));             // 6-7
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/SystemMonitor/SystemMonitorPage.cpp
// ============================================================================
// ============================================================================
// SystemMonitorPage.cpp
// [GUI - Page] + [OS] تنفيذ مراقب النظام
// ============================================================================


#include <QCheckBox>                                  // checkbox
#include <QComboBox>                                  // قايمة
#include <QFormLayout>                                // فورم
#include <QGridLayout>                                // شبكة
#include <QHBoxLayout>                                // أفقي
#include <QHeaderView>                                // رأس الجدول
#include <QLabel>                                     // labels
#include <QLineEdit>                                  // خانة نص
#include <QListWidget>                                // لستة
#include <QMessageBox>                                // رسايل
#include <QPushButton>                                // زراير
#include <QSpinBox>                                   // خانة رقم
#include <QTabWidget>                                 // التابات
#include <QTableWidget>                               // جداول
#include <QTimer>                                     // تايمر
#include <QVBoxLayout>                                // رأسي

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::os;                              // اختصار للـ OS
namespace str = mds::common::str;                     // اختصار للنصوص

namespace {                                           // حاجات داخلية
QString bytesText(uint64_t bytes) { return QString::fromStdString(str::formatBytes(bytes)); } // [Functions] بايتس -> نص

QString hexAddress(uint64_t address) {           // [Functions] عنوان بشكل 0x0A000000
    return "0x" + QString::number(static_cast<qulonglong>(address), 16).toUpper().rightJustified(8, '0'); // hex بـ 8 خانات
}                                                     // آخر الفانكشن

QColor stateColor(ProcessState s) {                   // [Functions] [OS] لون كل حالة PCB
    switch (s) {                                      // حسب الحالة
    case ProcessState::New:        return QColor("#64748B"); // رمادي
    case ProcessState::Ready:      return QColor("#2563EB"); // أزرق
    case ProcessState::Running:    return QColor("#059669"); // أخضر
    case ProcessState::Waiting:    return QColor("#D97706"); // برتقالي
    case ProcessState::Terminated: return QColor("#E11D48"); // أحمر
    }                                                 // آخر الـ switch
    return QColor("#64748B");                         // احتياطي
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ############################################################################
// ##  [Constructor] + [GUI]                                                 ##
// ############################################################################
SystemMonitorPage::SystemMonitorPage(AppController& controller, QWidget* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QWidget(parent), m_controller(controller) {     // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // الستايل
    auto* root = new QVBoxLayout(this);               // رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش

    auto* tabs = new QTabWidget(this);                // التابات
    tabs->addTab(buildRealTab(), IconFactory::icon(IconType::Monitor, Theme::success(), 32), "Real System (OS API)");         // تاب 1
    tabs->addTab(buildProcessTab(), IconFactory::icon(IconType::Scheduling, Theme::warning(), 32), "Process Simulation (PCB)"); // تاب 2
    tabs->addTab(buildMemoryTab(), IconFactory::icon(IconType::Dashboard, Theme::warning(), 32), "Memory Simulation");        // تاب 3
    root->addWidget(tabs);                            // للصفحة

    m_realTimer = new QTimer(this);                   // تايمر الحقيقي
    m_realTimer->setInterval(1500);                   // كل 1.5 ثانية
    connect(m_realTimer, &QTimer::timeout, this, &SystemMonitorPage::refreshRealData); // [GUI] كل ما يدق نحدث

    m_simTimer = new QTimer(this);                    // تايمر المحاكاة
    m_simTimer->setInterval(800);                     // سرعة الـ Auto-run
    connect(m_simTimer, &QTimer::timeout, this, [this]() { // كل ما يدق
        m_controller.stepProcessSimulation(m_timeSlice->value()); // [OS] خطوة محاكاة
        refreshSimulation();                          // نحدث الجداول
    });                                               // آخر الـ lambda
    refreshSimulation();                              // أول عرض
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions] + [OS - REAL] تاب الداتا الحقيقية                         ##
// ############################################################################
QWidget* SystemMonitorPage::buildRealTab() {          // نبني التاب
    auto* tab = new QWidget;                          // من غير أب، الـ QTabWidget هياخد ملكيته
    auto* layout = new QVBoxLayout(tab);              // رأسي
    layout->setContentsMargins(18, 18, 18, 18);       // هوامش
    layout->setSpacing(16);                           // مسافات
    auto* banner = makeLabel("REAL DATA - retrieved live from the operating system "           // الشريط الأخضر
                             "(Win32: GetSystemTimes, GlobalMemoryStatusEx, Toolhelp32, GetProcessMemoryInfo).", // الـ APIs
                             "RealDataBanner", tab);  // الستايل
    banner->setWordWrap(true);                        // يلف
    layout->addWidget(banner);                        // نضيف

    auto* cards = new QGridLayout;                    // الكروت
    cards->setSpacing(16);                            // مسافات
    m_cpuCard = new StatCard("CPU Usage", IconType::Monitor, Theme::accent(), tab);             // CPU
    m_memCard = new StatCard("Memory Usage", IconType::Dashboard, QColor("#8B5CF6"), tab);      // رامات
    m_procCard = new StatCard("Running Processes", IconType::Scheduling, Theme::success(), tab); // processes
    m_platformCard = new StatCard("Platform", IconType::Shield, Theme::blue(), tab);            // النظام
    cards->addWidget(m_cpuCard, 0, 0);                // نضيف
    cards->addWidget(m_memCard, 0, 1);                // نضيف
    cards->addWidget(m_procCard, 0, 2);               // نضيف
    cards->addWidget(m_platformCard, 0, 3);           // نضيف
    layout->addLayout(cards);                         // للتاب

    auto* graphs = new QHBoxLayout;                   // الرسومات
    graphs->setSpacing(16);                           // مسافة
    auto* cpuCard = makeCard(tab);                    // كارت الـ CPU
    auto* cpuLayout = new QVBoxLayout(cpuCard);       // رأسي
    m_cpuGraph = new SparklineWidget(Theme::accent(), cpuCard); // الرسم الأزرق
    m_cpuGraph->setTitle("CPU usage (last 90 s)");    // العنوان
    cpuLayout->addWidget(m_cpuGraph);                 // نضيف
    auto* memCard = makeCard(tab);                    // كارت الرامات
    auto* memLayout = new QVBoxLayout(memCard);       // رأسي
    m_memGraph = new SparklineWidget(QColor("#8B5CF6"), memCard); // الرسم البنفسجي
    m_memGraph->setTitle("Memory usage (last 90 s)"); // العنوان
    memLayout->addWidget(m_memGraph);                 // نضيف
    graphs->addWidget(cpuCard);                       // نضيف
    graphs->addWidget(memCard);                       // نضيف
    layout->addLayout(graphs);                        // للتاب

    auto* tableHeader = new QHBoxLayout;              // عنوان الجدول
    tableHeader->addWidget(makeLabel("Processes", "CardTitle", tab)); // العنوان
    tableHeader->addStretch();                        // مسافة مرنة
    m_processFilter = new QLineEdit(tab);             // الفلتر
    m_processFilter->setPlaceholderText("Filter by name or PID..."); // نص باهت
    m_processFilter->setClearButtonEnabled(true);     // زرار X
    m_processFilter->setMaximumWidth(280);            // أقصى عرض
    auto* refresh = new QPushButton("Refresh", tab);  // تحديث
    tableHeader->addWidget(m_processFilter);          // نضيف
    tableHeader->addWidget(refresh);                  // نضيف
    layout->addLayout(tableHeader);                   // للتاب

    m_processTable = new QTableWidget(tab);           // الجدول
    setupTable(m_processTable, {"PID", "Name", "Threads", "Memory (Working Set)", "Parent PID"}); // العناوين
    m_processTable->setSortingEnabled(true);          // الترتيب
    m_processTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch); // عمود الاسم يتمط
    m_processTable->horizontalHeader()->setStretchLastSection(false); // الأخير لأ
    layout->addWidget(m_processTable, 1);             // ياخد الباقي

    connect(refresh, &QPushButton::clicked, this, &SystemMonitorPage::refreshProcessList); // تحديث يدوي
    connect(m_processFilter, &QLineEdit::textChanged, this, [this](const QString& text) {  // الفلتر
        for (int r = 0; r < m_processTable->rowCount(); ++r) {                             // لكل صف
            bool match = text.isEmpty() || m_processTable->item(r, 1)->text().contains(text, Qt::CaseInsensitive) || // الاسم
                         m_processTable->item(r, 0)->text() == text;                                                  // أو الـ PID
            m_processTable->setRowHidden(r, !match);                                       // نخبي اللي مش مطابق
        }                                                                                  // آخر اللوب
    });                                                                                    // آخر الـ lambda
    return tab;                                       // نرجع التاب
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [Functions] + [OS - SIMULATED] تاب محاكاة الـ processes               ##
// ############################################################################
QWidget* SystemMonitorPage::buildProcessTab() {       // نبني التاب
    auto* tab = new QWidget;                          // التاب
    auto* layout = new QVBoxLayout(tab);              // رأسي
    layout->setContentsMargins(18, 18, 18, 18);       // هوامش
    layout->setSpacing(14);                           // مسافات
    auto* banner = makeLabel("EDUCATIONAL SIMULATION - these are simulated processes with a Process Control Block "  // الشريط الأصفر
                             "and the 5-state model (New, Ready, Running, Waiting, Terminated). "                    // الحالات
                             "They are NOT real Windows processes.", "SimulationBanner", tab);                       // مش حقيقية
    banner->setWordWrap(true);                        // يلف
    layout->addWidget(banner);                        // نضيف

    auto* form = new QHBoxLayout;                     // أدوات إنشاء process
    m_procName = new QLineEdit("Process1", tab);      // الاسم
    m_procPriority = new QSpinBox(tab);  m_procPriority->setRange(0, 10);  m_procPriority->setValue(2);   // الأولوية 0..10
    m_procBurst = new QSpinBox(tab);     m_procBurst->setRange(1, 100);    m_procBurst->setValue(6);      // الـ burst 1..100
    m_procMemory = new QSpinBox(tab);    m_procMemory->setRange(1, 1024);  m_procMemory->setValue(128);   // الذاكرة بالميجا
    m_procMemory->setSuffix(" MB");                   // الوحدة
    m_timeSlice = new QSpinBox(tab);     m_timeSlice->setRange(1, 10);     m_timeSlice->setValue(2);      // الـ time slice
    form->addWidget(makeLabel("Name", "MutedLabel", tab));      form->addWidget(m_procName);     // الاسم
    form->addWidget(makeLabel("Priority", "MutedLabel", tab));  form->addWidget(m_procPriority); // الأولوية
    form->addWidget(makeLabel("Burst", "MutedLabel", tab));     form->addWidget(m_procBurst);    // الـ burst
    form->addWidget(makeLabel("Memory", "MutedLabel", tab));    form->addWidget(m_procMemory);   // الذاكرة
    auto* create = new QPushButton("Create Process", tab); // زرار الإنشاء
    create->setObjectName("PrimaryButton");           // أزرق
    form->addWidget(create);                          // نضيف
    form->addStretch();                               // مسافة مرنة
    layout->addLayout(form);                          // للتاب

    auto* controls = new QHBoxLayout;                 // أدوات التحكم
    auto* step = new QPushButton("Step (1 tick)", tab); // خطوة
    m_autoRun = new QCheckBox("Auto-run", tab);       // تلقائي
    auto* kill = new QPushButton("Terminate Selected", tab); // إنهاء
    kill->setObjectName("DangerButton");              // أحمر
    auto* reset = new QPushButton("Reset Simulation", tab); // من الأول
    controls->addWidget(makeLabel("Time slice", "MutedLabel", tab)); // label
    controls->addWidget(m_timeSlice);                 // الـ time slice
    controls->addWidget(step);                        // خطوة
    controls->addWidget(m_autoRun);                   // تلقائي
    controls->addStretch();                           // مسافة
    controls->addWidget(kill);                        // إنهاء
    controls->addWidget(reset);                       // من الأول
    layout->addLayout(controls);                      // للتاب

    auto* body = new QHBoxLayout;                     // الجدول والسجل
    m_pcbTable = new QTableWidget(tab);               // جدول الـ PCB
    setupTable(m_pcbTable, {"PID", "Name", "State", "Priority", "Burst", "Remaining", "PC", "Memory", "Base Address"}); // العناوين
    body->addWidget(m_pcbTable, 3);                   // 3 أجزاء
    auto* logBox = new QVBoxLayout;                   // السجل
    logBox->addWidget(makeLabel("State Transition Log", "CardTitle", tab)); // العنوان
    m_transitionLog = new QListWidget(tab);           // اللستة
    logBox->addWidget(m_transitionLog, 1);            // ياخد الباقي
    body->addLayout(logBox, 2);                       // جزئين
    layout->addLayout(body, 1);                       // للتاب

    connect(create, &QPushButton::clicked, this, [this]() {      // [GUI] إنشاء process
        QString name = m_procName->text().trimmed();             // الاسم
        if (name.isEmpty()) name = QString("Process%1").arg(m_processCounter); // لو فاضي نقترح
        int pid = m_controller.osManager().processManager().createProcess(     // [OS + Polymorphism] عن طريق الـ interface
            name.toStdString(), m_procPriority->value(), m_procBurst->value(), // الاسم والأولوية والـ burst
            static_cast<uint64_t>(m_procMemory->value()) * 1024 * 1024);  // الذاكرة بالبايت
        if (pid < 0) QMessageBox::warning(this, "Process", "Could not create the process."); // فشل
        m_procName->setText(QString("Process%1").arg(++m_processCounter));    // نقترح الاسم الجاي
        refreshSimulation();                                     // نحدث
    });                                                          // آخر الـ lambda
    connect(step, &QPushButton::clicked, this, [this]() {        // خطوة
        m_controller.stepProcessSimulation(m_timeSlice->value()); // [OS] خطوة محاكاة
        refreshSimulation();                                     // نحدث
    });                                                          // آخر الـ lambda
    connect(m_autoRun, &QCheckBox::toggled, this, [this](bool on) { on ? m_simTimer->start() : m_simTimer->stop(); }); // تشغيل/إيقاف التلقائي
    connect(kill, &QPushButton::clicked, this, [this]() {        // إنهاء
        int row = m_pcbTable->currentRow();                      // الصف
        if (row < 0) return;                                     // مفيش
        int pid = m_pcbTable->item(row, 0)->text().toInt();      // الـ pid
        if (!m_controller.osManager().processManager().terminateProcess(pid)) // [OS] ننهيها
            QMessageBox::information(this, "Process", "This process is already terminated."); // خلصانة أصلاً
        refreshSimulation();                                     // نحدث
    });                                                          // آخر الـ lambda
    connect(reset, &QPushButton::clicked, this, [this]() {       // من الأول
        m_controller.osManager().processManager().reset();       // [OS] نمسح
        m_processCounter = 1;                                    // نصفر العداد
        m_procName->setText("Process1");                         // الاسم
        refreshSimulation();                                     // نحدث
    });                                                          // آخر الـ lambda
    return tab;                                       // نرجع
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [Functions] + [OS - SIMULATED] تاب محاكاة الذاكرة                     ##
// ############################################################################
QWidget* SystemMonitorPage::buildMemoryTab() {        // نبني التاب
    auto* tab = new QWidget;                          // التاب
    auto* layout = new QVBoxLayout(tab);              // رأسي
    layout->setContentsMargins(18, 18, 18, 18);       // هوامش
    layout->setSpacing(14);                           // مسافات
    auto* banner = makeLabel("EDUCATIONAL SIMULATION - 1 GB of simulated contiguous memory. Processes created in the " // الشريط الأصفر
                             "Process Simulation tab receive memory when admitted (New -> Ready) and release it when terminated.", // الشرح
                             "SimulationBanner", tab); // الستايل
    banner->setWordWrap(true);                        // يلف
    layout->addWidget(banner);                        // نضيف

    auto* controls = new QHBoxLayout;                 // أدوات
    m_strategy = new QComboBox(tab);                  // الاستراتيجية
    m_strategy->addItem("First Fit", static_cast<int>(AllocationStrategy::FirstFit)); // اختيار 1 (والقيمة مخزنة كـ data)
    m_strategy->addItem("Best Fit", static_cast<int>(AllocationStrategy::BestFit));   // اختيار 2
    m_strategy->addItem("Worst Fit", static_cast<int>(AllocationStrategy::WorstFit)); // اختيار 3
    controls->addWidget(makeLabel("Allocation strategy", "MutedLabel", tab)); // label
    controls->addWidget(m_strategy);                  // نضيف
    controls->addStretch();                           // مسافة
    m_memoryStatus = makeLabel("", "MutedLabel", tab); // الملخص
    controls->addWidget(m_memoryStatus);              // نضيف
    layout->addLayout(controls);                      // للتاب

    auto* mapCard = makeCard(tab);                    // كارت الخريطة
    auto* mapLayout = new QVBoxLayout(mapCard);       // رأسي
    mapLayout->addWidget(makeLabel("Memory Map", "CardTitle", mapCard)); // العنوان
    m_memoryMap = new MemoryMapWidget(mapCard);       // الخريطة
    mapLayout->addWidget(m_memoryMap);                // نضيف
    layout->addWidget(mapCard);                       // للتاب

    m_blockTable = new QTableWidget(tab);             // جدول البلوكات
    setupTable(m_blockTable, {"Base Address", "Size", "Status", "Owner PID", "Owner"}); // العناوين
    layout->addWidget(m_blockTable, 1);               // ياخد الباقي

    connect(m_strategy, &QComboBox::currentIndexChanged, this, [this]() { // تغيير الاستراتيجية
        m_controller.osManager().memoryManager().setStrategy(              // [OS] نغيرها
            static_cast<AllocationStrategy>(m_strategy->currentData().toInt())); // من الـ data
        refreshSimulation();                                               // نحدث
    });                                                                    // آخر الـ lambda
    return tab;                                       // نرجع
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [Functions] التحديث                                                   ##
// ############################################################################
void SystemMonitorPage::showEvent(QShowEvent* event) { // [Polymorphism] الصفحة ظهرت
    QWidget::showEvent(event);                        // [Inheritance] ننادي نسخة الأب الأول
    refreshRealData();                                // تحديث فوري
    refreshProcessList();                             // الجدول
    m_realTimer->start();                             // نشغل التايمر
}                                                     // آخر الفانكشن

void SystemMonitorPage::hideEvent(QHideEvent* event) { // [Polymorphism] الصفحة اختفت
    QWidget::hideEvent(event);                        // نسخة الأب
    m_realTimer->stop();                              // منسألش النظام وإحنا مش ظاهرين
}                                                     // آخر الفانكشن

void SystemMonitorPage::refreshRealData() {           // [GUI - slot] + [OS - REAL]
    auto& monitor = m_controller.osManager().systemMonitor(); // [Polymorphism] الـ interface
    SystemSnapshot s = monitor.snapshot();            // لقطة حقيقية
    m_cpuCard->setValue(QString::number(s.cpuUsagePercent, 'f', 1) + " %"); // CPU
    m_cpuCard->setSubtitle(QString("%1 logical processors").arg(s.logicalCpuCount)); // الأنوية
    m_memCard->setValue(QString::number(s.memoryUsagePercent, 'f', 1) + " %"); // رامات
    m_memCard->setSubtitle(bytesText(s.usedMemoryBytes) + " of " + bytesText(s.totalMemoryBytes)); // المستخدم من الكلي
    m_procCard->setValue(QString::number(s.processCount)); // العدد
    m_procCard->setSubtitle("reported by the OS");    // السطر الصغير
    m_platformCard->setValue(monitor.isSupported() ? "Supported" : "N/A"); // مدعوم؟
    m_platformCard->setSubtitle(QString::fromStdString(s.platformName)); // الاسم
    m_cpuGraph->addValue(s.cpuUsagePercent);          // الرسم
    m_memGraph->addValue(s.memoryUsagePercent);       // الرسم
    if (++m_tick % 4 == 0) refreshProcessList();      // الجدول كل حوالي 6 ثواني
}                                                     // آخر الفانكشن

void SystemMonitorPage::refreshProcessList() {        // [GUI - slot] + [OS - REAL]
    auto list = m_controller.osManager().systemMonitor().processes(); // الـ processes الحقيقية
    m_processTable->setSortingEnabled(false);         // نوقف الترتيب وقت الملا
    m_processTable->setRowCount(static_cast<int>(list.size())); // عدد الصفوف
    for (int r = 0; r < static_cast<int>(list.size()); ++r) { // لكل process
        const auto& p = list[r];                      // [References] من غير نسخ
        m_processTable->setItem(r, 0, makeNumberItem(p.pid));                           // PID
        m_processTable->setItem(r, 1, makeItem(QString::fromStdString(p.name)));        // الاسم
        m_processTable->setItem(r, 2, makeNumberItem(p.threadCount));                   // الـ threads
        auto* mem = makeNumberItem(static_cast<double>(p.workingSetBytes) / (1024.0 * 1024.0), 1); // الذاكرة (رقم للترتيب)
        mem->setText(p.workingSetBytes ? QString::number(p.workingSetBytes / (1024.0 * 1024.0), 'f', 1) + " MB" // بالميجا
                                       : QString("access denied"));                    // أو ممنوع
        m_processTable->setItem(r, 3, mem);                                             // نحطها
        m_processTable->setItem(r, 4, makeNumberItem(p.parentPid));                     // الأب
    }                                                 // آخر اللوب
    m_processTable->setSortingEnabled(true);          // نرجع الترتيب
    emit m_processFilter->textChanged(m_processFilter->text()); // نطبق الفلتر تاني
}                                                     // آخر الفانكشن

void SystemMonitorPage::refreshSimulation() {         // [GUI - slot] + [OS - SIMULATED]
    auto& pm = m_controller.osManager().processManager(); // [Polymorphism] مدير الـ processes
    auto processes = pm.processes();                  // جدول الـ PCB
    m_pcbTable->setRowCount(static_cast<int>(processes.size())); // الصفوف
    for (int r = 0; r < static_cast<int>(processes.size()); ++r) { // لكل PCB
        const auto& p = processes[r];                 // [References]
        m_pcbTable->setItem(r, 0, makeItem(QString::number(p.pid)));                    // PID
        m_pcbTable->setItem(r, 1, makeItem(QString::fromStdString(p.name)));            // الاسم
        auto* state = makeItem(QString::fromStdString(toString(p.state)));              // الحالة
        state->setForeground(stateColor(p.state));                                       // بلونها
        m_pcbTable->setItem(r, 2, state);                                                // نحطها
        m_pcbTable->setItem(r, 3, makeItem(QString::number(p.priority)));               // الأولوية
        m_pcbTable->setItem(r, 4, makeItem(QString::number(p.burstTime)));              // الـ burst
        m_pcbTable->setItem(r, 5, makeItem(QString::number(p.remainingTime)));          // الفاضل
        m_pcbTable->setItem(r, 6, makeItem(QString::number(p.programCounter)));         // الـ PC
        m_pcbTable->setItem(r, 7, makeItem(bytesText(p.memoryRequired)));               // الذاكرة
        m_pcbTable->setItem(r, 8, makeItem(p.memoryAllocated ? hexAddress(p.memoryBase) // العنوان
                                                             : QString("-")));          // أو - لو مفيش
    }                                                 // آخر اللوب

    auto log = pm.transitionLog();                    // السجل
    m_transitionLog->clear();                         // نفضي
    for (auto it = log.rbegin(); it != log.rend() && m_transitionLog->count() < 200; ++it) { // الأحدث الأول، أقصى 200
        QString text = it->from == it->to                                               // لو من حالة لنفسها = اتعملت
            ? QString("PID %1 %2: created (New)").arg(it->pid).arg(QString::fromStdString(it->processName))  // سطر الإنشاء
            : QString("PID %1 %2: %3 -> %4  (%5)").arg(it->pid).arg(QString::fromStdString(it->processName)) // سطر انتقال
                  .arg(QString::fromStdString(toString(it->from))).arg(QString::fromStdString(toString(it->to))) // من -> إلى
                  .arg(QString::fromStdString(it->reason));                                                  // السبب
        auto* item = new QListWidgetItem(text);       // العنصر
        item->setForeground(stateColor(it->to));      // بلون الحالة الجديدة
        m_transitionLog->addItem(item);               // نضيف
    }                                                 // آخر اللوب

    auto& memory = m_controller.osManager().memoryManager(); // [Polymorphism] مدير الذاكرة
    MemoryStatus st = memory.status();                // الملخص
    auto blocks = memory.blocks();                    // البلوكات
    m_memoryMap->setBlocks(blocks, st.totalBytes);    // الخريطة
    m_memoryStatus->setText(QString("Used %1 / %2 (%3%)   |   Holes: %4   |   Largest hole: %5   |   External fragmentation: %6%") // النص
                                .arg(bytesText(st.usedBytes), bytesText(st.totalBytes)) // المستخدم والكلي
                                .arg(st.usagePercent, 0, 'f', 1)                        // النسبة
                                .arg(st.freeBlockCount)                                 // الفراغات
                                .arg(bytesText(st.largestFreeBlock))                    // أكبر فراغ
                                .arg(st.externalFragmentation, 0, 'f', 1));             // التفتت
    m_blockTable->setRowCount(static_cast<int>(blocks.size())); // الصفوف
    for (int r = 0; r < static_cast<int>(blocks.size()); ++r) { // لكل بلوك
        const auto& b = blocks[r];                    // [References]
        m_blockTable->setItem(r, 0, makeItem(hexAddress(b.base)));                      // العنوان
        m_blockTable->setItem(r, 1, makeItem(bytesText(b.size)));                       // الحجم
        auto* status = makeItem(b.free ? "Free" : "Allocated");                         // الحالة
        status->setForeground(b.free ? Theme::muted() : Theme::seriesColor(b.ownerPid)); // اللون
        m_blockTable->setItem(r, 2, status);                                            // نحطها
        m_blockTable->setItem(r, 3, makeItem(b.free ? "-" : QString::number(b.ownerPid))); // الصاحب
        m_blockTable->setItem(r, 4, makeItem(b.free ? "-" : QString::fromStdString(b.ownerName))); // اسمه
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/FileManager/FileManagerPage.cpp
// ============================================================================
// ============================================================================
// FileManagerPage.cpp
// [GUI - Page] + [OS] إدارة ملفات حقيقية من غير محاكاة
// كل البيانات (وجود الملف، الحجم، الصلاحيات، المساحة) بتيجي من الـ OS
// ============================================================================


#include <QApplication>                               // للـ clipboard
#include <QClipboard>                                 // نسخ المسار
#include <QComboBox>                                  // الدريبات
#include <QDateTime>                                  // التاريخ
#include <QDesktopServices>                           // فتح الفولدر في Explorer
#include <QDir>                                       // قراية الفولدرات
#include <QFile>                                      // moveToTrash
#include <QFileDialog>                                // اختيار فولدر
#include <QFileInfo>                                  // بيانات الملف من الـ OS
#include <QGuiApplication>                            // clipboard
#include <QHBoxLayout>                                // ترتيب أفقي
#include <QHeaderView>                                // رأس الجدول
#include <QInputDialog>                               // اسم الفولدر / الجديد
#include <QLabel>                                     // labels
#include <QLineEdit>                                  // خانة المسار
#include <QMessageBox>                                // تأكيد العمليات
#include <QPushButton>                                // زراير
#include <QSignalBlocker>                             // نمنع إعادة التحميل
#include <QSplitter>                                  // جدول | تفاصيل
#include <QStorageInfo>                               // مساحة الدريْف
#include <QTableWidget>                               // جدول الملفات
#include <QUrl>                                       // QUrl
#include <QVBoxLayout>                                // ترتيب رأسي

namespace mds::gui {                                  // namespace الـ GUI

namespace {                                           // حاجات داخلية
QString sizeText(qint64 bytes) {                      // [Functions] حجم مقروء من الـ OS
    if (bytes < 0) return "-";                        // قيمة غير صالحة
    return QString::fromStdString(mds::common::str::formatBytes(static_cast<uint64_t>(bytes))); // نفس فورمات المشروع
}                                                     // آخر الفانكشن

QString osCheckText(const QFileInfo& info) {          // [Functions] [OS] نتيجة الفحص
    if (!info.exists()) return "Missing";             // مش موجود
    if (info.isSymLink()) return info.exists() ? "Link OK" : "Broken link"; // لينك
    if (!info.isReadable()) return "No read access";  // ممنوع القراية
    return "OS OK";                                   // تمام
}                                                     // آخر الفانكشن
} // namespace                                        // آخر الـ namespace الداخلي

// ############################################################################
// ##  [Constructor] + [GUI]                                                 ##
// ############################################################################
FileManagerPage::FileManagerPage(QWidget* parent) : QWidget(parent) { // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // الستايل
    auto* root = new QVBoxLayout(this);               // رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش
    root->setSpacing(14);                             // مسافات

    auto* banner = makeLabel("REAL FILE MANAGEMENT - the list, size, permissions and free space "
                             "are read live from the operating system (QFileInfo / QDir / QStorageInfo). "
                             "This screen never executes files.", "RealDataBanner", this); // شريط أخضر
    banner->setWordWrap(true);                        // يلف
    root->addWidget(banner);                          // نضيف

    // ---------------- شريط الأدوات ----------------
    auto* toolbarCard = makeCard(this);               // كارت
    auto* toolbar = new QVBoxLayout(toolbarCard);     // رأسي
    toolbar->setContentsMargins(18, 14, 18, 14);      // هوامش
    toolbar->setSpacing(10);                          // مسافات

    auto* pathRow = new QHBoxLayout;                  // صف المسار
    pathRow->setSpacing(8);                           // مسافة
    m_driveCombo = new QComboBox(toolbarCard);        // الدريبات
    m_driveCombo->setMinimumWidth(210);               // عرض مناسب
    m_pathEdit = new QLineEdit(toolbarCard);          // المسار
    m_pathEdit->setPlaceholderText("C:\\Users\\..."); // مثال
    m_pathEdit->setClearButtonEnabled(true);          // زر مسح
    auto* goButton = new QPushButton("Go", toolbarCard); // زر الانتقال
    goButton->setObjectName("PrimaryButton");         // أزرق
    goButton->setMinimumWidth(72);                    // عرض
    pathRow->addWidget(makeLabel("Drive", "MutedLabel", toolbarCard)); // label
    pathRow->addWidget(m_driveCombo);                 // نضيف
    pathRow->addWidget(m_pathEdit, 1);                // ياخد الباقي
    pathRow->addWidget(goButton);                     // نضيف
    toolbar->addLayout(pathRow);                      // نضيف

    auto* actions = new QHBoxLayout;                  // صف الأزرار
    actions->setSpacing(8);                           // مسافة
    auto* browseButton = new QPushButton(IconFactory::icon(IconType::Folder, Theme::text(), 28), "Browse...", toolbarCard); // اختيار
    auto* upButton = new QPushButton("Up", toolbarCard);        // لفوق
    auto* homeButton = new QPushButton("Home", toolbarCard);    // فولدر اليوزر
    auto* refreshButton = new QPushButton("Refresh", toolbarCard); // تحديث
    auto* newFolderButton = new QPushButton("New Folder", toolbarCard); // فولدر جديد
    auto* renameButton = new QPushButton("Rename", toolbarCard); // تغيير اسم
    auto* deleteButton = new QPushButton("Move to Recycle Bin", toolbarCard); // حذف آمن
    auto* openButton = new QPushButton(IconFactory::icon(IconType::Folder, Theme::accent(), 28), "Open Folder", toolbarCard); // فتح المكان
    auto* copyButton = new QPushButton("Copy Path", toolbarCard); // نسخ المسار
    deleteButton->setObjectName("DangerButton");      // أحمر
    actions->addWidget(browseButton);                 // نضيف
    actions->addWidget(upButton);                     // نضيف
    actions->addWidget(homeButton);                   // نضيف
    actions->addWidget(refreshButton);                // نضيف
    actions->addStretch();                            // مسافة
    actions->addWidget(newFolderButton);              // نضيف
    actions->addWidget(renameButton);                 // نضيف
    actions->addWidget(deleteButton);                 // نضيف
    actions->addWidget(openButton);                   // نضيف
    actions->addWidget(copyButton);                   // نضيف
    toolbar->addLayout(actions);                      // نضيف
    root->addWidget(toolbarCard);                     // للصفحة

    // ---------------- الجدول + التفاصيل ----------------
    auto* split = new QSplitter(Qt::Horizontal, this); // فاصل
    split->setChildrenCollapsible(false);             // ميتقفلوش

    auto* filesCard = makeCard(split);                // كارت الملفات
    auto* filesLayout = new QVBoxLayout(filesCard);   // رأسي
    filesLayout->setContentsMargins(18, 16, 18, 16);  // هوامش
    filesLayout->setSpacing(8);                       // مسافات
    filesLayout->addWidget(makeLabel("Files and Folders", "CardTitle", filesCard)); // العنوان
    m_table = new QTableWidget(filesCard);            // الجدول
    setupTable(m_table, {"Name", "Type", "Size", "Modified", "OS Check"}); // العناوين
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch); // الاسم يتمط
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents); // النوع
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents); // الحجم
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents); // التاريخ
    m_table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents); // الفحص
    m_table->setSortingEnabled(true);                 // ترتيب من الرأس
    m_table->setMinimumWidth(560);                    // عرض مناسب
    filesLayout->addWidget(m_table, 1);               // ياخد الباقي
    m_summaryLabel = makeLabel("", "MutedLabel", filesCard); // ملخص
    filesLayout->addWidget(m_summaryLabel);           // نضيف
    split->addWidget(filesCard);                      // نضيف للفاصل

    auto* detailsCard = makeCard(split);              // كارت التفاصيل
    auto* detailsLayout = new QVBoxLayout(detailsCard); // رأسي
    detailsLayout->setContentsMargins(18, 16, 18, 16); // هوامش
    detailsLayout->setSpacing(8);                     // مسافات
    detailsLayout->addWidget(makeLabel("Selected Item", "CardTitle", detailsCard)); // العنوان
    m_details = makeLabel("Select a file or folder to inspect it through the OS.", "MutedLabel", detailsCard); // التفاصيل
    m_details->setWordWrap(true);                     // يلف
    m_details->setTextFormat(Qt::RichText);           // HTML بسيط
    m_details->setTextInteractionFlags(Qt::TextSelectableByMouse); // ننسخ منه
    m_details->setAlignment(Qt::AlignTop | Qt::AlignLeft); // من فوق
    m_details->setMinimumWidth(300);                  // عرض
    detailsLayout->addWidget(m_details, 1);           // ياخد الباقي
    detailsLayout->addWidget(makeLabel("Storage (OS)", "CardTitle", detailsCard)); // عنوان
    m_diskLabel = makeLabel("", "MutedLabel", detailsCard); // المساحة
    m_diskLabel->setWordWrap(true);                   // يلف
    detailsLayout->addWidget(m_diskLabel);            // نضيف
    split->addWidget(detailsCard);                    // نضيف للفاصل

    split->setStretchFactor(0, 3);                    // الجدول أكبر
    split->setStretchFactor(1, 2);                    // التفاصيل
    root->addWidget(split, 1);                        // ياخد الباقي

    m_statusLabel = makeLabel("Ready.", "HintLabel", this); // الحالة
    m_statusLabel->setWordWrap(true);                 // يلف
    root->addWidget(m_statusLabel);                   // نضيف

    // ---------------- [GUI] التوصيلات ----------------
    connect(goButton, &QPushButton::clicked, this, &FileManagerPage::navigateToTypedPath); // Go
    connect(m_pathEdit, &QLineEdit::returnPressed, this, &FileManagerPage::navigateToTypedPath); // Enter
    connect(m_driveCombo, &QComboBox::currentIndexChanged, this, &FileManagerPage::driveChanged); // درايف
    connect(browseButton, &QPushButton::clicked, this, &FileManagerPage::chooseDirectory); // Browse
    connect(upButton, &QPushButton::clicked, this, &FileManagerPage::goUp); // Up
    connect(homeButton, &QPushButton::clicked, this, &FileManagerPage::goHome); // Home
    connect(refreshButton, &QPushButton::clicked, this, &FileManagerPage::reload); // Refresh
    connect(newFolderButton, &QPushButton::clicked, this, &FileManagerPage::createFolder); // New folder
    connect(renameButton, &QPushButton::clicked, this, &FileManagerPage::renameSelected); // Rename
    connect(deleteButton, &QPushButton::clicked, this, &FileManagerPage::deleteSelected); // Recycle
    connect(openButton, &QPushButton::clicked, this, &FileManagerPage::openSelectedLocation); // Open
    connect(copyButton, &QPushButton::clicked, this, &FileManagerPage::copySelectedPath); // Copy
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &FileManagerPage::showSelection); // اختيار
    connect(m_table, &QTableWidget::itemDoubleClicked, this, [this](QTableWidgetItem* item) { // دبل كليك
        if (!item) return;                            // مفيش عنصر
        QString path = item->data(Qt::UserRole).toString(); // المسار
        if (QFileInfo(path).isDir()) loadDirectory(path); // فولدر = ندخل
        else updateDetails(path);                     // ملف = نعرض بياناته
    });                                               // آخر الـ lambda

    fillDrives();                                     // نقرا الدريبات
    loadDirectory(QDir::homePath());                  // نبدأ من فولدر اليوزر
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions] + [OS]                                                    ##
// ############################################################################
void FileManagerPage::fillDrives() {                  // [OS] نقرا الدريبات من النظام
    QSignalBlocker blocker(m_driveCombo);             // من غير ما نغير الصفحة
    m_driveCombo->clear();                            // نفضي
    const QFileInfoList drives = QDir::drives();      // [OS] كل الدريبات
    for (const QFileInfo& drive : drives) {           // لكل درايف
        QStorageInfo storage(drive.absoluteFilePath()); // معلومات المساحة
        QString label = QDir::toNativeSeparators(drive.absoluteFilePath()); // مثال: C:/
        if (storage.isValid()) {                      // لو الـ OS رجع بيانات
            label += QString("  (%1, %2 free)").arg(QString::fromLatin1(storage.fileSystemType()),
                                                     sizeText(storage.bytesFree())); // نوع + فاضي
        }                                             // آخر الشرط
        m_driveCombo->addItem(IconFactory::icon(IconType::Folder, Theme::warning(), 28), label,
                              QDir::toNativeSeparators(drive.absoluteFilePath())); // نضيف
    }                                                 // آخر اللوب
    if (m_driveCombo->count() == 0) {                 // احتياطي
        m_driveCombo->addItem(QDir::toNativeSeparators(QDir::homePath()));
    }                                                 // آخر الشرط
}                                                     // آخر الفانكشن

void FileManagerPage::loadDirectory(const QString& path) { // [OS] نقرا فولدر حقيقي
    QString clean = QDir::cleanPath(QDir::fromNativeSeparators(path.trimmed())); // نظبط المسار
    if (clean.isEmpty()) clean = QDir::homePath();    // احتياطي
    QFileInfo info(clean);                            // [OS] بيانات المسار
    if (!info.exists()) {                             // مش موجود
        m_statusLabel->setText("OS check failed: path not found -> " + QDir::toNativeSeparators(clean));
        return;                                       // مانغيرش الصفحة
    }                                                 // آخر الشرط
    if (!info.isDir()) {                              // لو ملف: نعرض الفولدر اللي جواه
        QString parent = info.absolutePath();         // الفولدر الأب
        loadDirectory(parent);                        // نحمله
        selectRowForPath(info.absoluteFilePath());    // ونختار الملف
        return;                                       // خلاص
    }                                                 // آخر الشرط

    m_currentPath = info.absoluteFilePath();          // المسار الحالي
    m_pathEdit->setText(QDir::toNativeSeparators(m_currentPath)); // نعرضه
    m_statusLabel->setText(info.isReadable() ? "OS read access: granted"
                                             : "OS read access: denied by the operating system"); // الحالة

    // نخلي الدريبات على الدرايف الحالي
    for (int i = 0; i < m_driveCombo->count(); ++i) { // لكل درايف
        QString root = m_driveCombo->itemData(i).toString(); // المسار
        if (m_currentPath.startsWith(root, Qt::CaseInsensitive)) { // نفس الدرايف
            QSignalBlocker blocker(m_driveCombo);     // من غير إعادة تحميل
            m_driveCombo->setCurrentIndex(i);         // نختاره
            break;                                    // خلاص
        }                                             // آخر الشرط
    }                                                 // آخر اللوب

    QDir dir(m_currentPath);                          // [OS] الفولدر
    QFileInfoList entries = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System,
                                              QDir::DirsFirst | QDir::Name | QDir::IgnoreCase); // كل العناصر
    bool truncated = false;                           // فيه قص؟
    if (entries.size() > 5000) {                      // لو فولدر ضخم
        entries = entries.mid(0, 5000);               // أول 5000
        truncated = true;                             // نعلم
    }                                                 // آخر الشرط

    m_table->setSortingEnabled(false);                // نوقف الترتيب وقت الملا
    m_table->setRowCount(entries.size());             // عدد الصفوف
    int folders = 0;                                  // عدد الفولدرات
    int files = 0;                                    // عدد الملفات
    qint64 totalBytes = 0;                            // مجموع الحجم
    for (int row = 0; row < entries.size(); ++row) {  // لكل عنصر
        const QFileInfo& entry = entries.at(row);     // [References]
        const bool isDir = entry.isDir();             // فولدر؟
        if (isDir) ++folders; else { ++files; totalBytes += entry.size(); } // نعد

        auto* nameItem = makeItem(entry.fileName());  // الاسم
        nameItem->setIcon(IconFactory::icon(isDir ? IconType::Folder : IconType::File,
                                            isDir ? Theme::warning() : Theme::accent(), 28)); // أيقونة
        nameItem->setData(Qt::UserRole, entry.absoluteFilePath()); // نخزن المسار
        m_table->setItem(row, 0, nameItem);           // نحطه

        QString type = isDir ? "Folder"           // نوع
                             : (entry.suffix().isEmpty() ? "File" : entry.suffix().toUpper() + " file");
        m_table->setItem(row, 1, makeItem(type));     // النوع
        auto* sizeItem = makeItem(isDir ? "-" : sizeText(entry.size()), Qt::AlignRight | Qt::AlignVCenter); // الحجم
        m_table->setItem(row, 2, sizeItem);           // نحطه
        m_table->setItem(row, 3, makeItem(entry.lastModified().toString("yyyy-MM-dd  hh:mm"))); // التاريخ
        QString check = osCheckText(entry);           // [OS] الفحص
        auto* checkItem = makeItem(check);            // خانة
        checkItem->setForeground(check == "OS OK" || check == "Link OK" ? Theme::success() : Theme::danger()); // لون
        m_table->setItem(row, 4, checkItem);          // نحطها
    }                                                 // آخر اللوب
    m_table->setSortingEnabled(true);                 // نرجع الترتيب

    m_summaryLabel->setText(QString("%1 folders  |  %2 files  |  %3 shown  |  %4 file bytes")
                                .arg(folders).arg(files).arg(entries.size()).arg(sizeText(totalBytes))); // الملخص
    if (truncated) m_summaryLabel->setText(m_summaryLabel->text() + "  |  Showing first 5000 entries"); // تنبيه
    updateDiskInfo(m_currentPath);                    // مساحة الدريْف
    if (!entries.isEmpty()) {                         // لو فيه عناصر
        m_table->selectRow(0);                        // نختار أول واحد
        showSelection();                              // نعرض تفاصيله
    } else {                                          // فولدر فاضي
        updateDetails(m_currentPath);                 // نعرض الفولدر نفسه
    }                                                 // آخر الشرط
}                                                     // آخر الفانكشن

void FileManagerPage::updateDiskInfo(const QString& path) { // [OS] مساحة المكان
    QStorageInfo storage(path);                       // [OS] الدريْف
    if (!storage.isValid()) {                         // مش معروف
        m_diskLabel->setText("Storage information is not available for this path."); // رسالة
        return;                                       // خلاص
    }                                                 // آخر الشرط
    m_diskLabel->setText(QString("Volume: %1\nFile system: %2\nFree: %3  |  Total: %4\nMounted at: %5")
        .arg(storage.displayName().isEmpty() ? storage.rootPath() : storage.displayName())
        .arg(QString::fromLatin1(storage.fileSystemType()))
        .arg(sizeText(storage.bytesFree()))
        .arg(sizeText(storage.bytesTotal()))
        .arg(QDir::toNativeSeparators(storage.rootPath()))); // النص
}                                                     // آخر الفانكشن

void FileManagerPage::updateDetails(const QString& path) { // [OS] بيانات العنصر
    if (path.isEmpty()) {                             // مفيش اختيار
        m_details->setText("Select a file or folder to inspect it through the OS."); // رسالة
        return;                                       // خلاص
    }                                                 // آخر الشرط
    QFileInfo info(path);                             // [OS] البيانات
    const bool readable = info.isReadable();          // مقروء؟
    const bool writable = info.isWritable();          // قابل للكتابة؟
    const bool executable = info.isExecutable();      // executable؟
    const bool isDir = info.isDir();                  // فولدر؟
    const QString check = osCheckText(info);          // الفحص
    const bool pass = (check == "OS OK" || check == "Link OK"); // نجح؟

    QString attributes;                               // الخصائص
    if (info.isHidden()) attributes += "Hidden ";     // مخفي
    if (!writable) attributes += "Read-only ";        // قراية بس
    if (executable && !isDir) attributes += "Executable "; // executable
    if (info.isSymLink()) attributes += "Symlink ";   // لينك
    if (attributes.isEmpty()) attributes = "Normal";  // عادي

    QString html;                                     // HTML بسيط
    html += "<div style='font-family:Segoe UI; font-size:9pt; line-height:1.55;'>";
    html += "<div style='font-size:13pt; font-weight:700; color:#0F172A;'>" + info.fileName().toHtmlEscaped() + "</div>";
    html += "<div style='color:#64748B; word-break:break-all;'>" + QDir::toNativeSeparators(info.absoluteFilePath()).toHtmlEscaped() + "</div>";
    html += "<hr>";
    html += "<div><b>Type:</b> " + (isDir ? QString("Folder") : (info.suffix().isEmpty() ? QString("File") : info.suffix().toUpper() + " file")) + "</div>";
    html += "<div><b>Size:</b> " + (isDir ? QString("-") : sizeText(info.size())) + "</div>";
    html += "<div><b>Modified:</b> " + info.lastModified().toString("yyyy-MM-dd  hh:mm") + "</div>";
    if (info.birthTime().isValid()) html += "<div><b>Created:</b> " + info.birthTime().toString("yyyy-MM-dd  hh:mm") + "</div>";
    html += "<div><b>Attributes:</b> " + attributes.toHtmlEscaped() + "</div>";
    html += "<div><b>Readable:</b> " + QString(readable ? "Yes" : "No") + " &nbsp; <b>Writable:</b> " + QString(writable ? "Yes" : "No") + "</div>";
    if (info.isSymLink()) html += "<div><b>Link target:</b> " + QDir::toNativeSeparators(info.symLinkTarget()).toHtmlEscaped() + "</div>";
    html += "<hr>";
    html += "<div style='padding:7px 9px; border-radius:6px; font-weight:700; color:" + QString(pass ? "#059669" : "#E11D48")
          + "; background:" + QString(pass ? "#ECFDF5" : "#FFF1F2") + ";'>OS validation: " + check + "</div>";
    html += "<div style='color:#64748B; margin-top:7px;'>Files are inspected only. Nothing is executed from this screen.</div>";
    html += "</div>";                                 // آخر الـ HTML
    m_details->setText(html);                         // نعرض
    updateDiskInfo(path);                             // مساحة المكان
    m_statusLabel->setText(QString("OS check: %1  |  %2").arg(check,
                                QDir::toNativeSeparators(info.absoluteFilePath()))); // الحالة
}                                                     // آخر الفانكشن

void FileManagerPage::selectRowForPath(const QString& path) { // نختار صف بمساره
    if (path.isEmpty()) return;                       // مفيش مسار
    const QString wanted = QDir::cleanPath(QFileInfo(path).absoluteFilePath()); // نظبط
    for (int row = 0; row < m_table->rowCount(); ++row) { // لكل صف
        if (m_table->item(row, 0) == nullptr) continue; // احتياطي
        QString candidate = QDir::cleanPath(QFileInfo(m_table->item(row, 0)->data(Qt::UserRole).toString()).absoluteFilePath());
        if (candidate.compare(wanted, Qt::CaseInsensitive) == 0) { // نفس المسار
            m_table->selectRow(row);                  // نختار
            m_table->scrollToItem(m_table->item(row, 0)); // نروح له
            break;                                    // خلاص
        }                                             // آخر الشرط
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

QString FileManagerPage::selectedPath() const {       // مسار المختار
    int row = m_table->currentRow();                  // الصف
    if (row < 0 || m_table->item(row, 0) == nullptr) return {}; // مفيش
    return m_table->item(row, 0)->data(Qt::UserRole).toString(); // المسار
}                                                     // آخر الفانكشن

// ############################################################################
// ##  [GUI] Slots                                                           ##
// ############################################################################
void FileManagerPage::chooseDirectory() {             // [OS] اختيار فولدر
    QString dir = QFileDialog::getExistingDirectory(this, "Select a folder", m_currentPath); // نافذة
    if (!dir.isEmpty()) loadDirectory(dir);            // نحمله
}                                                     // آخر الفانكشن

void FileManagerPage::goUp() {                        // نطلع لفوق
    QDir dir(m_currentPath);                          // الفولدر الحالي
    if (dir.cdUp()) loadDirectory(dir.absolutePath()); // طلع
}                                                     // آخر الفانكشن

void FileManagerPage::goHome() {                      // فولدر اليوزر
    loadDirectory(QDir::homePath());                  // [OS]
}                                                     // آخر الفانكشن

void FileManagerPage::reload() {                      // تحديث
    loadDirectory(m_currentPath.isEmpty() ? QDir::homePath() : m_currentPath); // نعيد
}                                                     // آخر الفانكشن

void FileManagerPage::navigateToTypedPath() {         // المسار المكتوب
    QString raw = m_pathEdit->text().trimmed();        // النص
    if (raw.isEmpty()) return;                        // فاضي
    loadDirectory(raw);                               // [OS] نقراه
}                                                     // آخر الفانكشن

void FileManagerPage::driveChanged(int index) {       // تغيير الدرايف
    if (index < 0) return;                            // غلط
    QString path = m_driveCombo->itemData(index).toString(); // المسار
    if (!path.isEmpty()) loadDirectory(path);         // نروح
}                                                     // آخر الفانكشن

void FileManagerPage::showSelection() {               // اختيار صف
    updateDetails(selectedPath());                    // نعرض
}                                                     // آخر الفانكشن

void FileManagerPage::openSelectedLocation() {        // فتح المكان
    QString path = selectedPath();                    // المختار
    if (path.isEmpty()) return;                       // مفيش
    QFileInfo info(path);                             // [OS]
    QString target = info.isDir() ? info.absoluteFilePath() : info.absolutePath(); // فولدر
    if (!QDesktopServices::openUrl(QUrl::fromLocalFile(target))) { // نفتح
        QMessageBox::warning(this, "Open Folder", "The operating system could not open this folder."); // خطأ
    }                                                 // آخر الشرط
}                                                     // آخر الفانكشن

void FileManagerPage::copySelectedPath() {            // نسخ المسار
    QString path = selectedPath();                    // المختار
    if (path.isEmpty()) return;                       // مفيش
    QApplication::clipboard()->setText(QDir::toNativeSeparators(path)); // نسخ
    m_statusLabel->setText("Path copied to clipboard: " + QDir::toNativeSeparators(path)); // حالة
}                                                     // آخر الفانكشن

void FileManagerPage::createFolder() {                // فولدر جديد
    bool ok = false;                                  // موافق؟
    QString name = QInputDialog::getText(this, "New Folder", "Folder name:", QLineEdit::Normal,
                                         "New Folder", &ok); // نطلب الاسم
    name = name.trimmed();                            // نظبط
    if (!ok || name.isEmpty()) return;                // إلغاء
    if (name.contains('/') || name.contains('\\')) {   // ممنوع فاصل مسار
        QMessageBox::warning(this, "New Folder", "The folder name cannot contain / or \\."); // رسالة
        return;                                       // خلاص
    }                                                 // آخر الشرط
    QString newPath = QDir(m_currentPath).filePath(name); // [OS] المسار
    if (!QDir().mkpath(newPath)) {                    // [OS] إنشاء
        QMessageBox::warning(this, "New Folder", "The operating system could not create the folder."); // خطأ
        return;                                       // خلاص
    }                                                 // آخر الشرط
    loadDirectory(m_currentPath);                     // نحدث
    selectRowForPath(newPath);                        // نختار الجديد
    m_statusLabel->setText("Folder created by OS: " + QDir::toNativeSeparators(newPath)); // حالة
}                                                     // آخر الفانكشن

void FileManagerPage::renameSelected() {              // تغيير الاسم
    QString oldPath = selectedPath();                 // المختار
    if (oldPath.isEmpty()) return;                    // مفيش
    QFileInfo info(oldPath);                          // [OS]
    bool ok = false;                                  // موافق؟
    QString newName = QInputDialog::getText(this, "Rename", "New name:", QLineEdit::Normal,
                                            info.fileName(), &ok); // نطلب الاسم
    newName = newName.trimmed();                      // نظبط
    if (!ok || newName.isEmpty() || newName == info.fileName()) return; // مفيش تغيير
    if (newName.contains('/') || newName.contains('\\')) { // ممنوع فاصل
        QMessageBox::warning(this, "Rename", "The name cannot contain / or \\."); // رسالة
        return;                                       // خلاص
    }                                                 // آخر الشرط
    QDir parent(info.absolutePath());                 // [OS] الفولدر
    if (!parent.rename(info.fileName(), newName)) {   // [OS] rename
        QMessageBox::warning(this, "Rename", "The operating system could not rename this item."); // خطأ
        return;                                       // خلاص
    }                                                 // آخر الشرط
    QString newPath = parent.filePath(newName);       // المسار الجديد
    loadDirectory(m_currentPath);                     // نحدث
    selectRowForPath(newPath);                        // نختار
    m_statusLabel->setText("Renamed by OS: " + QDir::toNativeSeparators(newPath)); // حالة
}                                                     // آخر الفانكشن

void FileManagerPage::deleteSelected() {              // نقل للسلة
    QString path = selectedPath();                    // المختار
    if (path.isEmpty()) return;                       // مفيش
    QFileInfo info(path);                             // [OS]
    auto answer = QMessageBox::warning(this, "Move to Recycle Bin",
        "Move this item to the Recycle Bin?\n\n" + QDir::toNativeSeparators(path),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No); // تأكيد
    if (answer != QMessageBox::Yes) return;           // إلغاء
    if (!QFile::moveToTrash(path)) {                  // [OS] للسلة
        QMessageBox::warning(this, "Move to Recycle Bin", "The operating system could not move this item to the Recycle Bin."); // خطأ
        return;                                       // خلاص
    }                                                 // آخر الشرط
    loadDirectory(m_currentPath);                     // نحدث
    m_statusLabel->setText("Moved to Recycle Bin by OS: " + QDir::toNativeSeparators(path)); // حالة
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/SchedulingView/SchedulingPage.cpp
// ============================================================================
// ============================================================================
// SchedulingPage.cpp
// [GUI - Page] + [OS] تنفيذ لوحة الجدولة
// ============================================================================


#include <QComboBox>                                  // قايمة
#include <QGridLayout>                                // شبكة
#include <QHBoxLayout>                                // أفقي
#include <QHeaderView>                                // رأس الجدول
#include <QLabel>                                     // labels
#include <QMessageBox>                                // رسايل
#include <QPushButton>                                // زراير
#include <QRandomGenerator>                           // أرقام عشوائية
#include <QScrollArea>                                // سكرول
#include <QSpinBox>                                   // خانة رقم
#include <QTabWidget>                                 // تابات
#include <QTableWidget>                               // جداول
#include <QVBoxLayout>                                // رأسي

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::os;                              // اختصار

// ############################################################################
// ##  [Constructor] + [GUI]                                                 ##
// ############################################################################
SchedulingPage::SchedulingPage(QWidget* parent) : QWidget(parent) { // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // الستايل
    auto* outer = new QVBoxLayout(this);              // الخارجي
    outer->setContentsMargins(0, 0, 0, 0);            // من غير هوامش
    auto* scroll = new QScrollArea(this);             // الصفحة ممكن تبقى أطول من الشباك
    scroll->setWidgetResizable(true);                 // المحتوى ياخد العرض كله
    auto* content = new QWidget;                      // المحتوى
    content->setObjectName("PageRoot");               // الستايل
    scroll->setWidget(content);                       // جوه السكرول
    outer->addWidget(scroll);                         // نضيف

    auto* root = new QVBoxLayout(content);            // رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش
    root->setSpacing(18);                             // مسافات

    auto* banner = makeLabel("EDUCATIONAL SIMULATION - these algorithms model textbook CPU scheduling. " // الشريط الأصفر
                             "Results are NOT the behaviour of the real Windows scheduler.", "SimulationBanner", content); // مش ويندوز الحقيقي
    banner->setWordWrap(true);                        // يلف
    root->addWidget(banner);                          // نضيف

    // ---------------- الأدوات + جدول الدخل ----------------
    auto* top = new QHBoxLayout;                      // أفقي
    top->setSpacing(18);                              // مسافة
    auto* inputCard = makeCard(content);              // كارت
    auto* inputLayout = new QVBoxLayout(inputCard);   // رأسي
    inputLayout->setContentsMargins(20, 18, 20, 18);  // هوامش

    auto* algoRow = new QHBoxLayout;                  // صف الخوارزمية
    m_algorithm = new QComboBox(inputCard);           // القايمة
    for (const auto& [algo, label] : SchedulerFactory::available())            // [OS] كل الخوارزميات
        m_algorithm->addItem(QString::fromStdString(label), static_cast<int>(algo)); // الاسم + القيمة
    m_quantum = new QSpinBox(inputCard);              // الـ quantum
    m_quantum->setRange(1, 20);                       // 1..20
    m_quantum->setValue(2);                           // افتراضي 2
    m_quantum->setPrefix("q = ");                     // قبل الرقم
    algoRow->addWidget(makeLabel("Algorithm", "MutedLabel", inputCard));    // label
    algoRow->addWidget(m_algorithm, 1);               // ياخد الباقي
    algoRow->addWidget(makeLabel("Time quantum", "MutedLabel", inputCard)); // label
    algoRow->addWidget(m_quantum);                    // نضيف
    inputLayout->addLayout(algoRow);                  // نضيف

    m_inputTable = new QTableWidget(inputCard);       // جدول بيتعدل
    m_inputTable->setColumnCount(4);                  // 4 أعمدة
    m_inputTable->setHorizontalHeaderLabels({"Process ID", "Arrival Time", "Burst Time", "Priority (low = high)"}); // العناوين
    m_inputTable->verticalHeader()->setVisible(false); // من غير أرقام
    m_inputTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // الأعمدة تتوزع
    m_inputTable->setAlternatingRowColors(true);      // ألوان متبادلة
    m_inputTable->setMinimumHeight(200);              // أقل ارتفاع
    inputLayout->addWidget(m_inputTable, 1);          // نضيف

    auto* buttons = new QHBoxLayout;                  // الزراير
    auto* add = new QPushButton("Add Process", inputCard);    // إضافة
    auto* remove = new QPushButton("Remove", inputCard);      // حذف
    auto* example = new QPushButton("Load Example", inputCard); // مثال
    auto* random = new QPushButton("Randomize", inputCard);   // عشوائي
    auto* compare = new QPushButton("Compare All", inputCard); // مقارنة
    auto* run = new QPushButton("Run Simulation", inputCard); // تشغيل
    run->setObjectName("PrimaryButton");              // أزرق
    buttons->addWidget(add);                          // نضيف
    buttons->addWidget(remove);                       // نضيف
    buttons->addWidget(example);                      // نضيف
    buttons->addWidget(random);                       // نضيف
    buttons->addStretch();                            // مسافة
    buttons->addWidget(compare);                      // نضيف
    buttons->addWidget(run);                          // نضيف
    inputLayout->addLayout(buttons);                  // نضيف
    top->addWidget(inputCard, 3);                     // 3 أجزاء

    auto* cards = new QGridLayout;                    // كروت المتوسطات
    cards->setSpacing(14);                            // مسافة
    m_avgWaiting = new StatCard("Avg Waiting Time", IconType::History, Theme::accent(), content);          // WT
    m_avgTurnaround = new StatCard("Avg Turnaround Time", IconType::Scheduling, QColor("#8B5CF6"), content); // TAT
    m_avgResponse = new StatCard("Avg Response Time", IconType::Monitor, Theme::success(), content);       // RT
    m_utilization = new StatCard("CPU Utilization", IconType::Dashboard, Theme::warning(), content);       // Utilization
    cards->addWidget(m_avgWaiting, 0, 0);             // نضيف
    cards->addWidget(m_avgTurnaround, 0, 1);          // نضيف
    cards->addWidget(m_avgResponse, 1, 0);            // نضيف
    cards->addWidget(m_utilization, 1, 1);            // نضيف
    top->addLayout(cards, 2);                         // جزئين
    root->addLayout(top);                             // للصفحة

    // ---------------- الـ Gantt chart ----------------
    auto* ganttCard = makeCard(content);              // كارت
    auto* ganttLayout = new QVBoxLayout(ganttCard);   // رأسي
    ganttLayout->setContentsMargins(20, 18, 20, 18);  // هوامش
    m_algorithmLabel = makeLabel("Gantt Chart", "CardTitle", ganttCard); // العنوان
    ganttLayout->addWidget(m_algorithmLabel);         // نضيف
    m_gantt = new GanttChartWidget(ganttCard);        // الرسم
    ganttLayout->addWidget(m_gantt);                  // نضيف
    root->addWidget(ganttCard);                       // للصفحة

    // ---------------- النتايج: أرقام كل process + المقارنة ----------------
    auto* results = new QTabWidget(content);          // تابات
    m_metricsTable = new QTableWidget;                // جدول الأرقام
    setupTable(m_metricsTable, {"Process", "Arrival", "Burst", "Priority", "Completion", "Turnaround", "Waiting", "Response"}); // العناوين
    m_metricsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // توزيع
    m_metricsTable->setMinimumHeight(220);            // ارتفاع
    m_compareTable = new QTableWidget;                // جدول المقارنة
    setupTable(m_compareTable, {"Algorithm", "Avg Waiting", "Avg Turnaround", "Avg Response", "Context Switches", "CPU Util. %"}); // العناوين
    m_compareTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // توزيع
    m_compareTable->setMinimumHeight(220);            // ارتفاع
    results->addTab(m_metricsTable, "Process Metrics");      // تاب 1
    results->addTab(m_compareTable, "Algorithm Comparison"); // تاب 2
    root->addWidget(results);                         // للصفحة

    // ---------------- [GUI] التوصيلات ----------------
    connect(m_algorithm, &QComboBox::currentIndexChanged, this, &SchedulingPage::updateQuantumState); // تغيير الخوارزمية
    connect(add, &QPushButton::clicked, this, [this]() { addProcessRow(); });             // إضافة
    connect(remove, &QPushButton::clicked, this, &SchedulingPage::removeSelectedRow);     // حذف
    connect(example, &QPushButton::clicked, this, &SchedulingPage::loadExample);          // مثال
    connect(random, &QPushButton::clicked, this, &SchedulingPage::randomize);             // عشوائي
    connect(run, &QPushButton::clicked, this, &SchedulingPage::runSimulation);            // تشغيل
    connect(compare, &QPushButton::clicked, this, [this, results]() { compareAll(); results->setCurrentIndex(1); }); // مقارنة ونفتح تابها

    for (auto* card : {m_avgWaiting, m_avgTurnaround, m_avgResponse, m_utilization}) card->setValue("-"); // لسه مفيش أرقام
    loadExample();                                    // المثال في الأول
    updateQuantumState();                             // حالة الـ quantum
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions]                                                           ##
// ############################################################################
void SchedulingPage::updateQuantumState() {           // [GUI - slot]
    auto algo = static_cast<SchedulingAlgorithm>(m_algorithm->currentData().toInt()); // الخوارزمية
    m_quantum->setEnabled(algo == SchedulingAlgorithm::RoundRobin); // الـ quantum مهم للـ RR بس
}                                                     // آخر الفانكشن

void SchedulingPage::addProcessRow(int arrival, int burst, int priority) { // [GUI - slot] صف جديد
    int row = m_inputTable->rowCount();               // رقمه
    m_inputTable->insertRow(row);                     // نضيفه
    m_inputTable->setItem(row, 0, new QTableWidgetItem(QString("P%1").arg(row + 1))); // P1, P2...
    m_inputTable->setItem(row, 1, new QTableWidgetItem(QString::number(arrival)));    // الوصول
    m_inputTable->setItem(row, 2, new QTableWidgetItem(QString::number(burst)));      // الـ burst
    m_inputTable->setItem(row, 3, new QTableWidgetItem(QString::number(priority)));   // الأولوية
}                                                     // آخر الفانكشن

void SchedulingPage::removeSelectedRow() {            // [GUI - slot] حذف
    int row = m_inputTable->currentRow();             // الصف
    if (row >= 0) m_inputTable->removeRow(row);       // نحذفه
}                                                     // آخر الفانكشن

void SchedulingPage::loadExample() {                  // [GUI - slot] مثال الكتاب (نفس اللي في التيستات)
    m_inputTable->setRowCount(0);                     // نفضي
    addProcessRow(0, 5, 3);                           // P1
    addProcessRow(1, 3, 1);                           // P2
    addProcessRow(2, 8, 4);                           // P3
    addProcessRow(3, 6, 2);                           // P4
}                                                     // آخر الفانكشن

void SchedulingPage::randomize() {                    // [GUI - slot] عشوائي
    m_inputTable->setRowCount(0);                     // نفضي
    auto* rng = QRandomGenerator::global();           // [Pointers] المولد العام
    int count = rng->bounded(4, 8);                   // من 4 لـ 7 processes
    for (int i = 0; i < count; ++i)                   // لكل واحدة
        addProcessRow(rng->bounded(0, 10), rng->bounded(1, 10), rng->bounded(1, 6)); // قيم عشوائية
}                                                     // آخر الفانكشن

bool SchedulingPage::readProcesses(vector<SchedulingProcess>& out) { // نقرا الجدول
    out.clear();                                      // نفضي
    for (int r = 0; r < m_inputTable->rowCount(); ++r) { // لكل صف
        auto text = [&](int c) { auto* it = m_inputTable->item(r, c); return it ? it->text().trimmed() : QString(); }; // lambda: نص الخانة
        bool okA = false, okB = false, okP = false;   // نجح التحويل؟
        SchedulingProcess p;                          // process
        p.id = text(0).toStdString();                 // الاسم
        p.arrivalTime = text(1).toInt(&okA);          // الوصول
        p.burstTime = text(2).toInt(&okB);            // الـ burst
        p.priority = text(3).toInt(&okP);             // الأولوية
        if (!okA || !okB || !okP) {                   // لو حاجة مش رقم
            QMessageBox::warning(this, "Invalid input", QString("Row %1 contains a value that is not a whole number.").arg(r + 1)); // رسالة
            return false;                             // فشل
        }                                             // آخر الشرط
        out.push_back(p);                             // نضيفها
    }                                                 // آخر اللوب
    try {                                             // نجرب
        CPUScheduler::validate(out);                  // [OS] نفس قواعد موديول الـ OS
    } catch (const exception& e) {               // لو رمى error
        QMessageBox::warning(this, "Invalid input", QString::fromStdString(e.what())); // نعرضه
        return false;                                 // فشل
    }                                                 // آخر الـ try
    return true;                                      // تمام
}                                                     // آخر الفانكشن

void SchedulingPage::runSimulation() {                // [GUI - slot] تشغيل
    vector<SchedulingProcess> processes;         // الدخل
    if (!readProcesses(processes)) return;            // غلط = نوقف
    auto algo = static_cast<SchedulingAlgorithm>(m_algorithm->currentData().toInt()); // الخوارزمية
    auto scheduler = SchedulerFactory::create(algo, m_quantum->value()); // [OS + Polymorphism] object من الكلاس المناسب
    showResult(scheduler->schedule(processes));       // [Polymorphism] schedule() بتنادي buildTimeline() بتاعة الابن
}                                                     // آخر الفانكشن (الـ unique_ptr بيمسح الـ scheduler هنا)

void SchedulingPage::showResult(const ScheduleResult& r) { // نعرض
    m_algorithmLabel->setText("Gantt Chart - " + QString::fromStdString(r.algorithm)); // العنوان
    m_gantt->setSchedule(r.gantt);                    // الرسم
    m_avgWaiting->setValue(QString::number(r.averageWaitingTime, 'f', 2));      // WT
    m_avgTurnaround->setValue(QString::number(r.averageTurnaroundTime, 'f', 2)); // TAT
    m_avgResponse->setValue(QString::number(r.averageResponseTime, 'f', 2));    // RT
    m_utilization->setValue(QString::number(r.cpuUtilization, 'f', 1) + " %");  // النسبة
    m_avgWaiting->setSubtitle("time units");          // الوحدة
    m_avgTurnaround->setSubtitle("time units");       // الوحدة
    m_avgResponse->setSubtitle("time units");         // الوحدة
    m_utilization->setSubtitle(QString("%1 context switches, makespan %2").arg(r.contextSwitches).arg(r.totalTime)); // تفاصيل

    m_metricsTable->setRowCount(static_cast<int>(r.metrics.size())); // الصفوف
    for (int i = 0; i < static_cast<int>(r.metrics.size()); ++i) { // لكل process
        const auto& m = r.metrics[i];                 // [References]
        m_metricsTable->setItem(i, 0, makeItem(QString::fromStdString(m.id))); // الاسم
        m_metricsTable->setItem(i, 1, makeNumberItem(m.arrivalTime));    // AT
        m_metricsTable->setItem(i, 2, makeNumberItem(m.burstTime));      // BT
        m_metricsTable->setItem(i, 3, makeNumberItem(m.priority));       // الأولوية
        m_metricsTable->setItem(i, 4, makeNumberItem(m.completionTime)); // CT
        m_metricsTable->setItem(i, 5, makeNumberItem(m.turnaroundTime)); // TAT
        m_metricsTable->setItem(i, 6, makeNumberItem(m.waitingTime));    // WT
        m_metricsTable->setItem(i, 7, makeNumberItem(m.responseTime));   // RT
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

void SchedulingPage::compareAll() {                   // [GUI - slot] مقارنة
    vector<SchedulingProcess> processes;         // الدخل
    if (!readProcesses(processes)) return;            // غلط = نوقف
    auto algorithms = SchedulerFactory::available();  // كل الخوارزميات
    m_compareTable->setRowCount(static_cast<int>(algorithms.size())); // الصفوف
    double bestWaiting = 1e18;                        // أحسن متوسط انتظار (رقم كبير في الأول)
    int bestRow = -1;                                 // صفه
    for (int i = 0; i < static_cast<int>(algorithms.size()); ++i) { // لكل خوارزمية
        auto r = SchedulerFactory::create(algorithms[i].first, m_quantum->value())->schedule(processes); // [Polymorphism] نشغلها
        m_compareTable->setItem(i, 0, makeItem(QString::fromStdString(r.algorithm)));  // الاسم
        m_compareTable->setItem(i, 1, makeNumberItem(r.averageWaitingTime, 2));        // WT
        m_compareTable->setItem(i, 2, makeNumberItem(r.averageTurnaroundTime, 2));     // TAT
        m_compareTable->setItem(i, 3, makeNumberItem(r.averageResponseTime, 2));       // RT
        m_compareTable->setItem(i, 4, makeNumberItem(r.contextSwitches));              // التبديلات
        m_compareTable->setItem(i, 5, makeNumberItem(r.cpuUtilization, 1));            // النسبة
        if (r.averageWaitingTime < bestWaiting) { bestWaiting = r.averageWaitingTime; bestRow = i; } // الأحسن
    }                                                 // آخر اللوب
    if (bestRow >= 0)                                 // نلون الكسبان بالأخضر
        for (int c = 0; c < m_compareTable->columnCount(); ++c) // كل الخانات
            m_compareTable->item(bestRow, c)->setForeground(Theme::success()); // أخضر
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/History/ScanHistoryPage.cpp
// ============================================================================
// ============================================================================
// ScanHistoryPage.cpp
// [GUI - Page] تنفيذ سجل الفحوصات
// ============================================================================


#include <QDir>                                       // الفواصل
#include <QFileDialog>                                // نافذة الحفظ
#include <QHBoxLayout>                                // أفقي
#include <QHeaderView>                                // رأس الجدول
#include <QMessageBox>                                // رسايل
#include <QPushButton>                                // زراير
#include <QSplitter>                                  // فاصل
#include <QStandardPaths>                             // فولدر المستندات
#include <QTableWidget>                               // الجدول
#include <QTextBrowser>                               // الملخص
#include <QVBoxLayout>                                // رأسي

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::common;                          // اختصار

// ############################################################################
// ##  [Constructor] + [GUI]                                                 ##
// ############################################################################
ScanHistoryPage::ScanHistoryPage(AppController& controller, QWidget* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QWidget(parent), m_controller(controller) {     // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // الستايل
    auto* root = new QVBoxLayout(this);               // رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش
    root->setSpacing(16);                             // مسافات

    auto* header = new QHBoxLayout;                   // الشريط اللي فوق
    header->addWidget(makeLabel("Previous scans are stored locally and can be exported as HTML, CSV or text reports.", // شرح
                                "MutedLabel", this)); // باهت
    header->addStretch();                             // مسافة
    m_export = new QPushButton("Export Report...", this); // تصدير
    m_export->setObjectName("PrimaryButton");         // أزرق
    m_clear = new QPushButton("Clear History", this); // مسح
    m_clear->setObjectName("DangerButton");           // أحمر
    header->addWidget(m_export);                      // نضيف
    header->addWidget(m_clear);                       // نضيف
    root->addLayout(header);                          // للصفحة

    auto* splitter = new QSplitter(Qt::Vertical, this); // فوق وتحت
    m_table = new QTableWidget(splitter);             // الجدول
    setupTable(m_table, {"Date", "Scan Type", "Files Scanned", "Threats", "Infected Files", "Duration", "Status", "Scan ID"}); // العناوين
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // توزيع
    auto* summaryCard = makeCard(splitter);           // كارت الملخص
    auto* summaryLayout = new QVBoxLayout(summaryCard); // رأسي
    summaryLayout->setContentsMargins(20, 16, 20, 16); // هوامش
    summaryLayout->addWidget(makeLabel("Scan Summary", "CardTitle", summaryCard)); // العنوان
    m_summary = new QTextBrowser(summaryCard);        // الملخص HTML
    summaryLayout->addWidget(m_summary, 1);           // ياخد الباقي
    splitter->addWidget(m_table);                     // فوق
    splitter->addWidget(summaryCard);                 // تحت
    splitter->setStretchFactor(0, 3);                 // الجدول أكبر
    splitter->setStretchFactor(1, 2);                 // الملخص أصغر
    root->addWidget(splitter, 1);                     // ياخد الباقي

    // ---------------- [GUI] التوصيلات ----------------
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &ScanHistoryPage::showSelected); // اختيار صف
    connect(m_export, &QPushButton::clicked, this, &ScanHistoryPage::exportSelected);           // تصدير
    connect(m_clear, &QPushButton::clicked, this, &ScanHistoryPage::clearAll);                  // مسح
    connect(&m_controller, &AppController::historyChanged, this, &ScanHistoryPage::reload);     // الـ history اتغير
    reload();                                         // أول عرض
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions]                                                           ##
// ############################################################################
void ScanHistoryPage::reload() {                      // [GUI - slot] نملا الجدول
    auto history = m_controller.history();            // الأحدث الأول
    m_table->setRowCount(static_cast<int>(history.size())); // الصفوف
    for (int r = 0; r < static_cast<int>(history.size()); ++r) { // لكل فحص
        const auto& s = history[r];                   // [References]
        m_table->setItem(r, 0, makeItem(toQ(str::formatTime(s.startTime()))));          // التاريخ
        m_table->setItem(r, 1, makeItem(toQ(toString(s.type()))));                      // النوع
        m_table->setItem(r, 2, makeNumberItem(static_cast<double>(s.filesScanned())));  // الملفات
        auto* threats = makeNumberItem(static_cast<double>(s.threatCount()));          // التهديدات
        threats->setForeground(s.threatCount() ? Theme::severityColor(s.highestSeverity()) : Theme::success()); // بلون الأخطر أو أخضر
        m_table->setItem(r, 3, threats);                                                // نحطها
        m_table->setItem(r, 4, makeNumberItem(static_cast<double>(s.infectedFileCount()))); // المصابة
        m_table->setItem(r, 5, makeItem(toQ(str::formatDuration(s.durationSeconds()))));    // المدة
        auto* status = makeItem(toQ(s.status()));                                       // الحالة
        status->setForeground(s.status() == "Completed" ? Theme::success() : Theme::warning()); // أخضر أو برتقالي
        m_table->setItem(r, 6, status);                                                 // نحطها
        m_table->setItem(r, 7, makeItem(toQ(s.id())));                                  // الـ ID
    }                                                 // آخر اللوب
    m_export->setEnabled(false);                      // لحد ما يختار صف
    m_summary->setHtml(history.empty() ? "<p style='color:#94A3B8'>No scans recorded yet.</p>"              // مفيش
                                       : "<p style='color:#94A3B8'>Select a scan to see its summary.</p>"); // اختار
}                                                     // آخر الفانكشن

QString ScanHistoryPage::selectedId() const {         // الـ ID المختار
    int row = m_table->currentRow();                  // الصف
    if (row < 0 || !m_table->item(row, 7)) return {}; // مفيش
    return m_table->item(row, 7)->text();             // عمود الـ ID
}                                                     // آخر الفانكشن

void ScanHistoryPage::showSelected() {                // [GUI - slot] الملخص
    QString id = selectedId();                        // الـ ID
    m_export->setEnabled(!id.isEmpty());              // التصدير
    if (id.isEmpty()) return;                         // مفيش
    for (const auto& s : m_controller.history()) {    // ندور عليه
        if (toQ(s.id()) != id) continue;              // مش هو
        QString html = QString("<p><b>%1</b> &middot; %2 &middot; %3</p>"                                   // سطر 1
                               "<p>Files scanned: <b>%4</b> &nbsp; Unreadable: <b>%5</b> &nbsp; Threats: <b>%6</b> " // سطر 2
                               "&nbsp; Highest severity: <b style='color:%7'>%8</b></p>")                      // الأخطر
                           .arg(toQ(toString(s.type())), toQ(str::formatTime(s.startTime())), toQ(s.status())) // 1-3
                           .arg(s.filesScanned()).arg(s.errorCount()).arg(s.threatCount())                     // 4-6
                           .arg(Theme::severityColor(s.highestSeverity()).name(), toQ(toString(s.highestSeverity()))); // 7-8
        if (!s.threats().empty()) {                   // لو فيه تهديدات
            html += "<ul>";                           // لستة
            for (const auto& t : s.threats())         // كل تهديد
                html += QString("<li><span style='color:%1'>[%2]</span> %3 &mdash; %4</li>")      // سطر
                            .arg(Theme::severityColor(t.severity).name(), toQ(toString(t.severity)), // اللون والخطورة
                                 toQ(t.threatName).toHtmlEscaped(),                                  // الاسم
                                 QDir::toNativeSeparators(toQ(t.filePath)).toHtmlEscaped());         // المسار
            html += "</ul>";                          // آخر اللستة
        }                                             // آخر الشرط
        m_summary->setHtml(html);                     // نعرض
        return;                                       // خلصنا
    }                                                 // آخر اللوب
}                                                     // آخر الفانكشن

void ScanHistoryPage::exportSelected() {              // [GUI - slot] تصدير
    QString id = selectedId();                        // الـ ID
    if (id.isEmpty()) return;                         // مفيش
    QString suggested = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/" + id + ".html"; // اسم مقترح في المستندات
    QString path = QFileDialog::getSaveFileName(this, "Export scan report", suggested,                    // نافذة الحفظ
                                                "HTML report (*.html);;CSV spreadsheet (*.csv);;Text report (*.txt)"); // الأنواع
    if (path.isEmpty()) return;                       // اليوزر لغى
    if (m_controller.exportReport(id, path))          // نصدر
        QMessageBox::information(this, "Export", "Report saved to:\n" + QDir::toNativeSeparators(path)); // نجح
    else                                              // فشل
        QMessageBox::warning(this, "Export", "The report could not be written."); // رسالة
}                                                     // آخر الفانكشن

void ScanHistoryPage::clearAll() {                    // [GUI - slot] مسح
    if (QMessageBox::question(this, "Clear history", "Delete all stored scan history?") != QMessageBox::Yes) return; // تأكيد
    m_controller.clearHistory();                      // نمسح
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/Settings/SettingsPage.cpp
// ============================================================================
// ============================================================================
// SettingsPage.cpp
// [GUI - Page] تنفيذ الإعدادات
// ============================================================================


#include <QCheckBox>                                  // checkbox
#include <QDir>                                       // الفواصل
#include <QFileDialog>                                // اختيار فولدر
#include <QFormLayout>                                // فورم
#include <QGridLayout>                                // شبكة
#include <QGroupBox>                                  // جروب
#include <QHBoxLayout>                                // أفقي
#include <QLabel>                                     // labels
#include <QLineEdit>                                  // خانة نص
#include <QMessageBox>                                // رسايل
#include <QPushButton>                                // زراير
#include <QScrollArea>                                // سكرول
#include <QSlider>                                    // slider
#include <QSpinBox>                                   // خانة رقم
#include <QVBoxLayout>                                // رأسي

namespace mds::gui {                                  // namespace الـ GUI

using namespace mds::common;                          // اختصار

// ############################################################################
// ##  [Constructor] + [GUI]                                                 ##
// ############################################################################
SettingsPage::SettingsPage(AppController& controller, QWidget* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QWidget(parent), m_controller(controller) {     // [Inheritance] constructor الأب
    setObjectName("PageRoot");                        // الستايل
    auto* outer = new QVBoxLayout(this);              // الخارجي
    outer->setContentsMargins(0, 0, 0, 0);            // من غير هوامش
    auto* scroll = new QScrollArea(this);             // سكرول
    scroll->setWidgetResizable(true);                 // ياخد العرض
    auto* content = new QWidget;                      // المحتوى
    content->setObjectName("PageRoot");               // الستايل
    scroll->setWidget(content);                       // جوه السكرول
    outer->addWidget(scroll);                         // نضيف

    auto* root = new QVBoxLayout(content);            // رأسي
    root->setContentsMargins(28, 24, 28, 28);         // هوامش
    root->setSpacing(18);                             // مسافات
    auto* grid = new QGridLayout;                     // شبكة 2x2
    grid->setSpacing(18);                             // مسافات

    // ---------------- تفضيلات الفحص ----------------
    auto* scanBox = new QGroupBox("Scan Preferences", content); // جروب
    auto* scanForm = new QFormLayout(scanBox);        // فورم
    scanForm->setVerticalSpacing(12);                 // مسافات
    m_recursive = new QCheckBox("Scan sub-folders (recursive)", scanBox); // فرعي
    m_maxSize = new QSpinBox(scanBox);                // الحد
    m_maxSize->setRange(1, 4096);                     // 1 ميجا لـ 4 جيجا
    m_maxSize->setSuffix(" MB");                      // الوحدة
    m_skipLarge = new QCheckBox("Skip files larger than the limit (otherwise only the first part is analysed)", scanBox); // تجاهل الكبير
    m_excluded = new QLineEdit(scanBox);              // الاستثناءات
    m_excluded->setPlaceholderText(".iso, .vhd, .vmdk"); // مثال
    scanForm->addRow(m_recursive);                    // صف
    scanForm->addRow("Maximum bytes read per file", m_maxSize); // صف بعنوان
    scanForm->addRow(m_skipLarge);                    // صف
    scanForm->addRow("Excluded extensions", m_excluded); // صف بعنوان
    grid->addWidget(scanBox, 0, 0);                   // فوق شمال

    // ---------------- خيارات الكشف ----------------
    auto* detectBox = new QGroupBox("Detection Options", content); // جروب
    auto* detectLayout = new QVBoxLayout(detectBox);  // رأسي
    detectLayout->setSpacing(10);                     // مسافات
    m_hash = new QCheckBox("Hash-based detection (SHA-256 database)", detectBox);          // الهاش
    m_signature = new QCheckBox("Signature detection (byte patterns)", detectBox);         // السيجنتشر
    m_heuristic = new QCheckBox("Heuristic detection (suspicious indicators score)", detectBox); // الهيوريستك
    m_fileType = new QCheckBox("File type validation (extension vs. content)", detectBox); // نوع الملف
    m_metadata = new QCheckBox("Metadata analysis (hidden / risky executables)", detectBox); // الخصائص
    for (auto* box : {m_hash, m_signature, m_heuristic, m_fileType, m_metadata}) detectLayout->addWidget(box); // نضيفهم
    auto* thresholdRow = new QHBoxLayout;             // صف الحد
    m_threshold = new QSlider(Qt::Horizontal, detectBox); // slider
    m_threshold->setRange(10, 100);                   // 10..100
    m_thresholdLabel = makeLabel("", "MutedLabel", detectBox); // القيمة
    m_thresholdLabel->setMinimumWidth(170);           // عرض
    thresholdRow->addWidget(m_threshold, 1);          // ياخد الباقي
    thresholdRow->addWidget(m_thresholdLabel);        // القيمة
    detectLayout->addLayout(thresholdRow);            // نضيف
    detectLayout->addWidget(makeLabel("Lower threshold = more sensitive (more possible false positives).", "HintLabel", detectBox)); // تلميح
    grid->addWidget(detectBox, 0, 1);                 // فوق يمين

    // ---------------- الداتابيز ----------------
    auto* dbBox = new QGroupBox("Signature Database", content); // جروب
    auto* dbLayout = new QVBoxLayout(dbBox);          // رأسي
    m_databaseLabel = new QLabel(dbBox);              // الملخص
    m_databaseLabel->setWordWrap(true);               // يلف
    dbLayout->addWidget(m_databaseLabel);             // نضيف
    dbLayout->addWidget(makeLabel("Edit 'signatures.db' next to the executable to add your own hashes, " // تلميح
                                  "signatures and heuristic indicators, then press Reload.", "HintLabel", dbBox)); // باهت
    auto* reload = new QPushButton("Reload Database", dbBox); // زرار
    dbLayout->addWidget(reload, 0, Qt::AlignLeft);    // شمال
    grid->addWidget(dbBox, 1, 0);                     // تحت شمال

    // ---------------- أدوات الديمو ----------------
    auto* toolsBox = new QGroupBox("Demo Tools", content); // جروب
    auto* toolsLayout = new QVBoxLayout(toolsBox);    // رأسي
    auto* toolsText = makeLabel("Create harmless files that trigger every detection technique (hash, signature, heuristic, " // الشرح
                                "file type, metadata). They contain no malicious code and cannot run.", "MutedLabel", toolsBox); // آمنة
    toolsText->setWordWrap(true);                     // يلف
    toolsLayout->addWidget(toolsText);                // نضيف
    auto* samples = new QPushButton("Generate Safe Test Samples...", toolsBox); // زرار
    toolsLayout->addWidget(samples, 0, Qt::AlignLeft); // شمال
    grid->addWidget(toolsBox, 1, 1);                  // تحت يمين
    root->addLayout(grid);                            // للصفحة

    // ---------------- عن البرنامج (مع اللوجو الجديد) ----------------
    auto* about = new QGroupBox("About", content);    // جروب
    auto* aboutLayout = new QHBoxLayout(about);       // أفقي: لوجو | نص
    auto* aboutLogo = new QLabel(about);              // اللوجو
    aboutLogo->setPixmap(IconFactory::logo(64));      // 64 بكسل
    aboutLayout->addWidget(aboutLogo, 0, Qt::AlignTop); // فوق
    auto* aboutText = new QLabel(                     // النص
        "<b>Malware Detection System 1.0</b><br>"                                              // الاسم
        "C++17 &middot; Qt 6 Widgets &middot; CMake<br>"                                       // التقنيات
        "Modules: Malware Detection Core &middot; Operating System Module &middot; GUI Module<br>" // الموديولز
        "<span style='color:#64748B'>Real OS data: system monitor &amp; file metadata. "       // الحقيقي
        "Simulated (educational): CPU scheduling, process states, memory allocation.</span>", about); // المحاكاة
    aboutText->setWordWrap(true);                     // يلف
    aboutLayout->addWidget(aboutText, 1);             // ياخد الباقي
    root->addWidget(about);                           // للصفحة

    // ---------------- حفظ / افتراضي ----------------
    auto* actions = new QHBoxLayout;                  // أفقي
    actions->addStretch();                            // الزراير يمين
    auto* defaults = new QPushButton("Restore Defaults", content); // افتراضي
    auto* saveButton = new QPushButton("Save Settings", content);  // حفظ
    saveButton->setObjectName("PrimaryButton");       // أزرق
    actions->addWidget(defaults);                     // نضيف
    actions->addWidget(saveButton);                   // نضيف
    root->addLayout(actions);                         // للصفحة
    root->addStretch();                               // مسافة مرنة

    // ---------------- [GUI] التوصيلات ----------------
    connect(m_threshold, &QSlider::valueChanged, this, [this](int v) {                // تحريك الـ slider
        m_thresholdLabel->setText(QString("Heuristic threshold: %1 / 100").arg(v));  // نحدث القيمة
    });                                                                               // آخر الـ lambda
    connect(m_heuristic, &QCheckBox::toggled, m_threshold, &QSlider::setEnabled);     // الـ slider شغال مع الهيوريستك بس
    connect(saveButton, &QPushButton::clicked, this, &SettingsPage::save);            // حفظ
    connect(defaults, &QPushButton::clicked, this, &SettingsPage::restoreDefaults);   // افتراضي
    connect(reload, &QPushButton::clicked, this, [this]() {                           // إعادة تحميل
        if (m_controller.isScanning()) {                                              // لو فحص شغال
            QMessageBox::information(this, "Database", "Please wait until the current scan finishes."); // استنى
            return;                                                                   // منعملش حاجة
        }                                                                             // آخر الشرط
        m_controller.reloadDatabase();                                                // نحمل
    });                                                                               // آخر الـ lambda
    connect(samples, &QPushButton::clicked, this, &SettingsPage::generateSamples);    // العينات
    connect(&m_controller, &AppController::databaseChanged, this, [this]() {          // الداتابيز اتغيرت
        m_databaseLabel->setText(m_controller.databaseSummary());                     // نحدث الملخص
    });                                                                               // آخر الـ lambda
    loadFromController();                             // أول عرض
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions]                                                           ##
// ############################################################################
void SettingsPage::showSettings(const AppSettings& s) { // نعرض الإعدادات
    m_recursive->setChecked(s.scan.recursive);        // فرعي
    m_maxSize->setValue(static_cast<int>(s.scan.maxFileSizeBytes / (1024 * 1024))); // الحد بالميجا
    m_skipLarge->setChecked(s.scan.skipLargeFiles);   // تجاهل الكبير
    QStringList excluded;                             // الاستثناءات
    for (const auto& e : s.scan.excludedExtensions) excluded << QString::fromStdString(e); // نحولها
    m_excluded->setText(excluded.join(", "));         // بينهم فاصلة
    m_hash->setChecked(s.detection.enableHash);       // الهاش
    m_signature->setChecked(s.detection.enableSignature); // السيجنتشر
    m_heuristic->setChecked(s.detection.enableHeuristic); // الهيوريستك
    m_fileType->setChecked(s.detection.enableFileType);   // نوع الملف
    m_metadata->setChecked(s.detection.enableMetadata);   // الخصائص
    m_threshold->setValue(s.detection.heuristicThreshold); // الحد
    m_thresholdLabel->setText(QString("Heuristic threshold: %1 / 100").arg(s.detection.heuristicThreshold)); // القيمة
    m_threshold->setEnabled(s.detection.enableHeuristic); // الـ slider
}                                                     // آخر الفانكشن

void SettingsPage::loadFromController() {             // [GUI - slot] من الـ controller
    showSettings(m_controller.settings());            // الإعدادات الحالية
    m_databaseLabel->setText(m_controller.databaseSummary()); // الداتابيز
}                                                     // آخر الفانكشن

void SettingsPage::save() {                           // [GUI - slot] حفظ
    AppSettings s = m_controller.settings();          // نسخة من الحالي
    s.scan.recursive = m_recursive->isChecked();      // فرعي
    s.scan.maxFileSizeBytes = static_cast<uintmax_t>(m_maxSize->value()) * 1024 * 1024; // الحد بالبايت
    s.scan.skipLargeFiles = m_skipLarge->isChecked(); // تجاهل الكبير
    s.scan.excludedExtensions.clear();                // نفضي
    for (QString ext : m_excluded->text().split(',', Qt::SkipEmptyParts)) { // كل امتداد بين الفواصل
        ext = ext.trimmed().toLower();                // من غير مسافات وصغير
        if (ext.isEmpty()) continue;                  // فاضي = نعدي
        if (!ext.startsWith('.')) ext.prepend('.');   // نقبل "iso" و ".iso"
        s.scan.excludedExtensions.insert(ext.toStdString()); // نضيفه
    }                                                 // آخر اللوب
    s.detection.enableHash = m_hash->isChecked();     // الهاش
    s.detection.enableSignature = m_signature->isChecked(); // السيجنتشر
    s.detection.enableHeuristic = m_heuristic->isChecked(); // الهيوريستك
    s.detection.enableFileType = m_fileType->isChecked();   // نوع الملف
    s.detection.enableMetadata = m_metadata->isChecked();   // الخصائص
    s.detection.heuristicThreshold = m_threshold->value();  // الحد
    m_controller.updateSettings(s);                   // نديها للـ controller
    showSettings(s);                                  // نعرض القيم بعد التنضيف
    QMessageBox::information(this, "Settings", m_controller.isScanning()      // رسالة
                                 ? "Settings saved. They will be applied to the next scan." // هتتطبق الجاي
                                 : "Settings saved and applied.");            // اتطبقت
}                                                     // آخر الفانكشن

void SettingsPage::restoreDefaults() {                // [GUI - slot] الافتراضي
    showSettings(AppController::defaultSettings());   // نعرضه، واليوزر لازم يدوس Save
}                                                     // آخر الفانكشن

void SettingsPage::generateSamples() {                // [GUI - slot] العينات
    QString dir = QFileDialog::getExistingDirectory(this, "Choose an EMPTY folder for the safe test samples"); // نختار فولدر
    if (dir.isEmpty()) return;                        // لغى
    int count = m_controller.generateSafeSamples(dir); // نعملها
    QMessageBox::information(this, "Safe test samples",                                          // رسالة
                             QString("%1 harmless sample files were created in:\n%2\n\n"         // العدد والمكان
                                     "Use Scan Center -> Custom Scan on this folder to see every detection technique.") // الخطوة الجاية
                                 .arg(count).arg(QDir::toNativeSeparators(dir)));                 // القيم
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace
// ============================================================================
// [FUNCTIONS / IMPLEMENTATION] GUI/MainWindow.cpp
// ============================================================================
// ============================================================================
// MainWindow.cpp
// [GUI] تنفيذ الشباك الرئيسي
// ============================================================================


#include <QButtonGroup>                               // جروب زراير
#include <QCloseEvent>                                // حدث القفل
#include <QHBoxLayout>                                // أفقي
#include <QLabel>                                     // labels
#include <QMessageBox>                                // رسايل
#include <QPushButton>                                // زراير
#include <QStackedWidget>                             // الصفحات فوق بعض
#include <QStyle>                                     // إعادة تطبيق الستايل
#include <QVBoxLayout>                                // رأسي
#include <iterator>                                   // size

namespace mds::gui {                                  // namespace الـ GUI

namespace {                                           // حاجات داخلية
struct NavEntry { const char* text; const char* subtitle; IconType icon; }; // [OOP: Struct] بيانات زرار في السايد بار
const NavEntry kPages[] = {                           // [Arrays] نفس ترتيب الـ enum Page
    {"Dashboard", "Security overview and recent activity", IconType::Dashboard},          // 0
    {"Scan Center", "Quick, full and custom scans", IconType::Scan},                      // 1
    {"Threat Center", "Detected threats and explanations", IconType::Threat},             // 2
    {"System Monitor", "Real OS data and OS simulations", IconType::Monitor},             // 3
    {"File Manager", "Browse and manage files verified by the OS", IconType::Folder},     // 4
    {"CPU Scheduling", "Scheduling algorithms simulator", IconType::Scheduling},          // 5
    {"Scan History", "Previous scans and report export", IconType::History},              // 6
    {"Settings", "Scan, detection and application preferences", IconType::Settings},      // 7
};                                                    // آخر المصفوفة
} // namespace                                        // آخر الـ namespace الداخلي

// ############################################################################
// ##  [Constructor] + [GUI]                                                 ##
// ############################################################################
MainWindow::MainWindow(AppController& controller, QWidget* parent)  // [Constructor] تعريف الـ constructor (الـ initializer list في السطور اللي تحت)
    : QMainWindow(parent), m_controller(controller) { // [Inheritance] constructor الأب
    setWindowTitle("Malware Detection System");       // عنوان الشباك
    setWindowIcon(QIcon(IconFactory::logo(256)));     // اللوجو الجديد في شريط المهام
    resize(1360, 860);                                // الحجم الأولي
    setMinimumSize(1100, 700);                        // أقل حجم

    auto* central = new QWidget(this);                // الويدجت الأساسي
    central->setObjectName("CentralArea");            // الستايل
    auto* layout = new QHBoxLayout(central);          // أفقي: سايد بار | الباقي
    layout->setContentsMargins(0, 0, 0, 0);           // من غير هوامش
    layout->setSpacing(0);                            // من غير مسافة
    layout->addWidget(buildSidebar());                // السايد بار

    auto* right = new QVBoxLayout;                    // الجزء اليمين رأسي
    right->setSpacing(0);                             // من غير مسافة
    right->addWidget(buildTopBar());                  // الشريط اللي فوق
    m_stack = new QStackedWidget(central);            // الصفحات

    // ---------------- الصفحات (الترتيب لازم زي الـ enum) ----------------
    auto* dashboard = new DashboardPage(m_controller, m_stack);   // الداشبورد
    m_scanPage = new ScanCenterPage(m_controller, m_stack);       // الفحص
    m_stack->addWidget(dashboard);                                // 0
    m_stack->addWidget(m_scanPage);                               // 1
    m_stack->addWidget(new ThreatCenterPage(m_controller, m_stack));  // 2
    m_stack->addWidget(new SystemMonitorPage(m_controller, m_stack)); // 3
    m_stack->addWidget(new FileManagerPage(m_stack));                 // 4
    m_stack->addWidget(new SchedulingPage(m_stack));                  // 5
    m_stack->addWidget(new ScanHistoryPage(m_controller, m_stack));   // 6
    m_stack->addWidget(new SettingsPage(m_controller, m_stack));      // 7
    right->addWidget(m_stack, 1);                     // ياخد الباقي
    layout->addLayout(right, 1);                      // ياخد الباقي
    setCentralWidget(central);                        // نحطه في الشباك

    // ---------------- [GUI] التنقل بين الصفحات ----------------
    connect(dashboard, &DashboardPage::quickScanRequested, this, [this]() { // Quick Scan من الداشبورد
        switchTo(ScanIdx);                                                  // نروح لصفحة الفحص
        if (!m_controller.isScanning()) m_scanPage->startQuickScan();       // ونبدأ لو مفيش فحص
    });                                                                     // آخر الـ lambda
    connect(dashboard, &DashboardPage::openThreatsRequested, this, [this]() { switchTo(ThreatsIdx); }); // للتهديدات

    // ---------------- [GUI] حالة الفحص في الشريط اللي فوق ----------------
    connect(&m_controller, &AppController::scanStarted, this, [this](common::ScanType type, int total) {     // بدأ
        setScanStatus(QString("%1 running - %2 files").arg(toQ(common::toString(type))).arg(total), true);  // النص
    });                                                                                                      // آخر الـ lambda
    connect(&m_controller, &AppController::scanProgress, this, [this](int index, int total, const QString&) { // تقدم
        int percent = total > 0 ? index * 100 / total : 0;                                                   // النسبة
        setScanStatus(QString("Scanning... %1%").arg(percent), true);                                        // النص
    });                                                                                                      // آخر الـ lambda
    connect(&m_controller, &AppController::scanFinished, this, [this](const common::ScanResult& result) {    // خلص
        setScanStatus(result.threatCount() ? QString("Last scan: %1 threat(s)").arg(result.threatCount())    // فيه تهديدات
                                           : QString("Last scan: clean"), false);                            // نضيف
    });                                                                                                      // آخر الـ lambda

    switchTo(DashboardIdx);                           // نبدأ بالداشبورد
}                                                     // آخر الـ constructor

// ############################################################################
// ##  [Functions] + [GUI]                                                   ##
// ############################################################################
QWidget* MainWindow::buildSidebar() {                 // السايد بار
    auto* sidebar = new QFrame(this);                 // الإطار
    sidebar->setObjectName("Sidebar");                // الستايل (أبيض بحد يمين)
    sidebar->setFixedWidth(248);                      // العرض
    auto* layout = new QVBoxLayout(sidebar);          // رأسي
    layout->setContentsMargins(16, 22, 16, 18);       // هوامش
    layout->setSpacing(4);                            // مسافات

    auto* brand = new QHBoxLayout;                    // اللوجو + الاسم
    brand->setSpacing(12);                            // مسافة
    auto* logo = new QLabel(sidebar);                 // اللوجو
    logo->setPixmap(IconFactory::logo(44));           // اللوجو الجديد الملون
    brand->addWidget(logo);                           // نضيف
    auto* names = new QVBoxLayout;                    // الاسم رأسي
    names->setSpacing(0);                             // لازقين
    names->addWidget(makeLabel("MDS Guard", "BrandTitle", sidebar));               // الاسم
    names->addWidget(makeLabel("MALWARE DETECTION SYSTEM", "BrandSubtitle", sidebar)); // الوصف
    brand->addLayout(names, 1);                       // ياخد الباقي
    layout->addLayout(brand);                         // نضيف
    layout->addSpacing(26);                           // مسافة

    m_nav = new QButtonGroup(this);                   // جروب الزراير
    m_nav->setExclusive(true);                        // واحد بس مختار
    for (int i = 0; i < static_cast<int>(sizeof(kPages) / sizeof(kPages[0])); ++i) {   // لكل صفحة
        auto* button = new QPushButton(IconFactory::navIcon(kPages[i].icon), QString("   ") + kPages[i].text, sidebar); // الزرار
        button->setObjectName("NavButton");           // الستايل
        button->setCheckable(true);                   // بيفضل مختار
        button->setIconSize(QSize(20, 20));           // الأيقونة
        button->setCursor(Qt::PointingHandCursor);    // إيد
        button->setMinimumHeight(44);                 // الارتفاع
        m_nav->addButton(button, i);                  // الـ ID = رقم الصفحة
        layout->addWidget(button);                    // نضيف
    }                                                 // آخر اللوب
    connect(m_nav, &QButtonGroup::idClicked, this, &MainWindow::switchTo); // [GUI] الضغط = ننقل

    layout->addStretch();                             // مسافة مرنة
    layout->addWidget(makeLabel("●  Protection active", "ProtectionPill", sidebar), 0, Qt::AlignLeft); // الحماية شغالة
    layout->addSpacing(8);                            // مسافة
    layout->addWidget(makeLabel("Real-time file reading only.\nFiles are never executed.", "SidebarFooter", sidebar)); // ملحوظة
    return sidebar;                                   // نرجعه
}                                                     // آخر الفانكشن

QWidget* MainWindow::buildTopBar() {                  // الشريط اللي فوق
    auto* bar = new QFrame(this);                     // الإطار
    bar->setObjectName("TopBar");                     // الستايل
    bar->setFixedHeight(74);                          // الارتفاع
    auto* layout = new QHBoxLayout(bar);              // أفقي
    layout->setContentsMargins(28, 10, 28, 10);       // هوامش
    auto* titles = new QVBoxLayout;                   // العنوان والشرح
    titles->setSpacing(0);                            // لازقين
    m_title = makeLabel("", "TopTitle", bar);         // العنوان
    m_subtitle = makeLabel("", "TopSubtitle", bar);   // الشرح
    titles->addWidget(m_title);                       // نضيف
    titles->addWidget(m_subtitle);                    // نضيف
    layout->addLayout(titles, 1);                     // ياخد الباقي
    m_statusPill = makeLabel("Idle", "StatusPill", bar); // حالة الفحص
    layout->addWidget(m_statusPill);                  // يمين
    return bar;                                       // نرجعه
}                                                     // آخر الفانكشن

void MainWindow::switchTo(int index) {                // ننقل لصفحة
    if (index < 0 || index >= m_stack->count()) return; // رقم غلط
    m_stack->setCurrentIndex(index);                  // نعرضها
    m_nav->button(index)->setChecked(true);           // السايد بار يتظبط
    m_title->setText(kPages[index].text);             // العنوان
    m_subtitle->setText(kPages[index].subtitle);      // الشرح
}                                                     // آخر الفانكشن

void MainWindow::setScanStatus(const QString& text, bool scanning) { // حالة الفحص
    m_statusPill->setText(text);                      // النص
    m_statusPill->setProperty("scanning", scanning);  // الـ QSS بيلون بـ #StatusPill[scanning="true"]
    m_statusPill->style()->unpolish(m_statusPill);    // نشيل الستايل القديم
    m_statusPill->style()->polish(m_statusPill);      // ونطبقه تاني بالقيمة الجديدة
}                                                     // آخر الفانكشن

void MainWindow::closeEvent(QCloseEvent* event) {     // [Polymorphism] قفل الشباك
    if (m_controller.isScanning()) {                  // لو فحص شغال
        auto answer = QMessageBox::question(this, "Scan in progress",      // نسأل
                                            "A scan is still running. Stop it and exit?"); // السؤال
        if (answer != QMessageBox::Yes) { event->ignore(); return; }       // لأ = منقفلش
        m_controller.stopScan();                      // نوقف، والـ destructor بتاع الـ controller بيستنى الـ thread
    }                                                 // آخر الشرط
    event->accept();                                  // نقفل
}                                                     // آخر الفانكشن

} // namespace mds::gui                               // آخر الـ namespace

// ############################################################################
// ##  القسم الخامس: الـ main - أول فانكشن بتشتغل                          ##
// ############################################################################
// ============================================================================
// [MAIN] main.cpp
// ============================================================================
// ============================================================================
// main.cpp
// [GUI] نقطة البداية للبرنامج
//   1) نعمل QApplication ونحدد اسم البرنامج (QSettings و AppData بيستخدموه)
//   2) نطبق الثيم الأبيض
//   3) نعمل الـ AppController (ربط الـ Core والـ OS)
//   4) نعرض الـ MainWindow ونشغل الـ event loop
// ============================================================================

#include <QApplication>                               // QApplication

int main(int argc, char* argv[]) {                    // [Functions] أول فانكشن بتشتغل
    QApplication app(argc, argv);                     // [Constructor] تطبيق Qt (لازم قبل أي widget)
    QApplication::setOrganizationName("ECU");         // اسم الجهة (لفولدر AppData والإعدادات)
    QApplication::setApplicationName("MalwareDetectionSystem"); // اسم البرنامج
    QApplication::setApplicationVersion("1.0.0");     // النسخة

    mds::gui::Theme::apply(app);                      // الثيم الأبيض

    mds::gui::AppController controller;               // [Constructor] بيعمل الـ Core والـ OS
    mds::gui::MainWindow window(controller);          // [Constructor] الشباك بيكلم الـ controller بس
    window.show();                                    // نعرضه

    return app.exec();                                // الـ event loop: البرنامج بيستنى أحداث اليوزر
}                                                     // [Destructor] هنا: الشباك يتمسح الأول وبعدين الـ controller (عكس الترتيب)

// ============================================================================
// [moc] ملف الـ moc اللي Qt بتولده أوتوماتيك
// ============================================================================
#include "main.moc"                                   // لازم في آخر الملف عشان كل كلاسات Q_OBJECT تتعرف (CMake AUTOMOC بيعمله)
