QT += widgets svg testlib
CONFIG += testcase c++17
TARGET = DarkStyleTest

INCLUDEPATH += ../plugin
SOURCES += DarkStyleTest.cpp \
           ../plugin/DarkStyle.cpp \
           ../plugin/MyCommonStyle.cpp \
           ../plugin/NinePatch.cpp \
           ../plugin/TraditionalWindowsStyleTreeControl.cpp
RESOURCES += ../resources.qrc
