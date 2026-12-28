#include "DarkStyle.h"
#include <QMenuBar>
#include <QPainter>
#include <QSlider>
#include <QtTest>

class DarkStyleTest : public QObject {
	Q_OBJECT

	DarkStyle dark{DarkStyle::Theme::Dark};
	const QStyle &style = dark;

private slots:
	void sliderLength()
	{
		QCOMPARE(style.pixelMetric(QStyle::PM_SliderLength), QCommonStyle().pixelMetric(QStyle::PM_SliderLength));
		QSlider slider;
		slider.resize(200, 24);
		QCOMPARE(style.pixelMetric(QStyle::PM_SliderLength, nullptr, &slider), 24);
	}

	void sliderGeometry()
	{
		QStyleOptionSlider option;
		option.minimum = 0;
		option.maximum = 100;
		option.sliderPosition = 50;
		option.upsideDown = false;
		for (auto orientation : {Qt::Horizontal, Qt::Vertical}) {
			QSlider slider(orientation);
			slider.resize(orientation == Qt::Horizontal ? QSize(200, 24) : QSize(24, 200));
			option.orientation = orientation;
			const QWidget *widgets[] = {&slider, nullptr};
			for (const QWidget *widget : widgets) {
				option.rect = widget ? widget->rect() : slider.rect().translated(7, 9);
				QCOMPARE(style.pixelMetric(QStyle::PM_SliderLength, &option, widget), 24);
				QCOMPARE(style.subControlRect(QStyle::CC_Slider, &option, QStyle::SC_SliderGroove, widget), option.rect);
				QRect handle(0, 0, 24, 24);
				handle.moveCenter(option.rect.center());
				QCOMPARE(style.subControlRect(QStyle::CC_Slider, &option, QStyle::SC_SliderHandle, widget), handle);
			}
		}
	}

	void menuBarBackground()
	{
		QImage image(120, 40, QImage::Format_ARGB32);
		QStyleOptionMenuItem option;
		option.rect = QRect(8, 6, 80, 24);
		for (auto element : {QStyle::CE_MenuBarItem, QStyle::CE_MenuBarEmptyArea}) {
			image.fill(Qt::transparent);
			QPainter painter(&image);
			style.drawControl(element, &option, &painter);
			painter.end();
			QCOMPARE(image.pixel(option.rect.bottomLeft()), option.palette.color(QPalette::Dark).rgba());
			QCOMPARE(image.pixelColor(option.rect.center()).alpha(), 255);
			QCOMPARE(image.pixelColor(8, 5).alpha(), 0);
			QCOMPARE(image.pixelColor(8, 30).alpha(), 0);
		}

		QMenuBar bar;
		bar.setGeometry(10, 12, image.width(), image.height());
		image.fill(Qt::transparent);
		QPainter painter(&image);
		style.drawControl(QStyle::CE_MenuBarItem, &option, &painter, &bar);
		painter.end();
		QCOMPARE(image.pixelColor(8, 0).alpha(), 255);
		QCOMPARE(image.pixel(8, bar.height() - 1), option.palette.color(QPalette::Dark).rgba());
	}

	void windowFrameMask()
	{
		QStyleHintReturnMask mask;
		QCOMPARE(style.styleHint(QStyle::SH_WindowFrame_Mask, nullptr, nullptr, &mask), 0);
		QStyleOption option;
		option.rect = QRect(0, 0, 100, 80);
		QCOMPARE(style.styleHint(QStyle::SH_WindowFrame_Mask, &option, nullptr, &mask), 1);
		QVERIFY(mask.region.contains(option.rect.center()));
		QVERIFY(!mask.region.contains(option.rect.topLeft()));
	}
};

QTEST_MAIN(DarkStyleTest)
#include "DarkStyleTest.moc"
