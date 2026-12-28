QMAKE_PROJECT_DEPTH = 0

QT       += core gui widgets svg

CONFIG(release,debug|release):TARGET = darkstyleplugin
CONFIG(debug,debug|release):TARGET = darkstyleplugind

TEMPLATE = lib
CONFIG += plugin
CONFIG += c++17

DESTDIR = $$PWD/_bin
macx:DESTDIR = $$PWD/_out/DarkStyleExampleApp.app/Contents/MacOS

unix:QMAKE_CXXFLAGS += -Wall -Wextra -Werror=return-type -Werror=trigraphs -Wno-switch -Wno-reorder

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
	plugin/MyCommonStyle.cpp \
    plugin/NinePatch.cpp \
    plugin/DarkStyle.cpp \
    plugin/DarkStylePlugin.cpp \
	plugin/TraditionalWindowsStyleTreeControl.cpp

HEADERS += \
    DarkStyleInterface.h \
	plugin/MyCommonStyle.h \
    plugin/NinePatch.h \
    plugin/DarkStyle.h \
    plugin/DarkStylePlugin.h \
	plugin/TraditionalWindowsStyleTreeControl.h \
	plugin/darkstylehelper.i

FORMS +=

RESOURCES += \
    resources.qrc

DISTFILES += \
    darkstyleplugin.json


