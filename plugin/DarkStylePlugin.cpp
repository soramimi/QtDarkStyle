#include "DarkStyle.h"
#include "DarkStylePlugin.h"
#include "TraditionalWindowsStyleTreeControl.h"

#include <QApplication>

bool DarkStyle::open()
{
	return true;
}

DarkStyle *DarkStylePlugin::create()
{
	return new DarkStyle();
}

void DarkStyle::applyDarkStyle(QApplication *app)
{
	QStyle *style = new DarkStyleImpl(DarkStyleImpl::Theme::Dark);
	app->setStyle(style);
	app->setPalette(style->standardPalette());
}

void DarkStyle::applyLightStyle(QApplication *app)
{
	QStyle *style = new DarkStyleImpl(DarkStyleImpl::Theme::Light);
	app->setStyle(style);
#ifndef Q_OS_WIN
	app->setPalette(style->standardPalette());
#endif
}

void DarkStyle::drawFrame(QPainter *pr, int x, int y, int w, int h, QColor color_topleft, QColor color_bottomright)
{
	MyCommonStyleBase::drawFrame(pr, x, y, w, h, color_topleft, color_bottomright);
}

void DarkStyle::drawShadedFrame(QPainter *p, const QRect &rect, const QPalette &palette, QStyle::State state)
{
	MyCommonStyleBase::drawShadedFrame(p, rect, palette, state);
}

void DarkStyle::drawFrame(QPainter *pr, const QRect &r, const QColor &color_topleft, const QColor &color_bottomright)
{
	MyCommonStyleBase::drawFrame(pr, r, color_topleft, color_bottomright);
}

