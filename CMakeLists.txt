# =============================================================================
# CMakeLists.txt - نسخة "ملف واحد" من مشروع MalwareDetectionSystem
# كل الكود في main.cpp بس (الـ Core + الـ OS + الـ GUI + الـ main)
# =============================================================================
cmake_minimum_required(VERSION 3.21)                         # أقل نسخة CMake مطلوبة
project(MalwareDetectionSystemSingle VERSION 1.0.0 LANGUAGES CXX) # اسم المشروع والنسخة واللغة

set(CMAKE_CXX_STANDARD 17)                                   # بنستخدم C++17 (نفس المشروع الأصلي)
set(CMAKE_CXX_STANDARD_REQUIRED ON)                          # لازم C++17 بالظبط
set(CMAKE_CXX_EXTENSIONS OFF)                                # من غير إضافات الكومبايلر الخاصة
set(CMAKE_AUTOMOC ON)                                        # مهم جداً: Qt تولد main.moc أوتوماتيك

if(MSVC)                                                     # لو الكومبايلر Visual Studio
    add_compile_options(/W4 /utf-8 /permissive- /bigobj)     # تحذيرات + دعم العربي UTF-8 + ملف كبير
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS UNICODE _UNICODE) # Unicode وإسكات تحذيرات CRT
else()                                                       # MinGW أو GCC
    add_compile_options(-Wall -Wextra)                       # تحذيرات كتير
endif()                                                      # آخر الشرط

find_package(Threads REQUIRED)                               # الـ threads (mutex/atomic)
find_package(Qt6 6.4 COMPONENTS Widgets REQUIRED)            # Qt 6.4 أو أحدث - الواجهة

qt_add_executable(MalwareDetectionSystem WIN32 main.cpp)     # البرنامج: ملف واحد + WIN32 = من غير كونسول

target_link_libraries(MalwareDetectionSystem PRIVATE        # نربط المكتبات
    Qt6::Widgets                                             # Qt Widgets
    Threads::Threads                                         # الـ threads
)

if(WIN32)                                                    # على ويندوز
    target_link_libraries(MalwareDetectionSystem PRIVATE psapi) # مكتبة GetProcessMemoryInfo
endif()                                                      # آخر الشرط

if(WIN32)                                                    # على ويندوز: ننسخ DLLs بتاعة Qt جنب الـ exe
    find_program(WINDEPLOYQT windeployqt HINTS ${Qt6_DIR}/../../../bin) # ندور على windeployqt
    if(WINDEPLOYQT)                                          # لو لقيناه
        add_custom_command(TARGET MalwareDetectionSystem POST_BUILD # بعد البناء
            COMMAND ${WINDEPLOYQT} --no-translations $<TARGET_FILE:MalwareDetectionSystem>) # ننسخ الـ DLLs
    endif()                                                  # آخر الشرط
endif()                                                      # آخر الشرط
