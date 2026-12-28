#ifndef DARKSTYLEINTERFACE_H
#define DARKSTYLEINTERFACE_H

#include <QtPlugin>
#include <QStyle>

class QApplication;
class QPainter;

class DarkStyle {
public:
	virtual bool open();
	virtual void applyDarkStyle(QApplication *app);
	virtual void applyLightStyle(QApplication *app);
	
	virtual void drawFrame(QPainter *pr, int x, int y, int w, int h, QColor color_topleft, QColor color_bottomright);
	virtual void drawShadedFrame(QPainter *p, QRect const &rect, QPalette const &palette, QStyle::State state);
	virtual void drawFrame(QPainter *pr, const QRect &r, const QColor &color_topleft, const QColor &color_bottomright);
};

class DarkStyleInterface {
public:
	virtual ~DarkStyleInterface() = default;
	virtual DarkStyle *create() = 0;
};

Q_DECLARE_INTERFACE(DarkStyleInterface, "jp.soramimi.DarkStylePlugin/1.0")

#endif // DARKSTYLEINTERFACE_H
