#include "DarkStyle.h"
#include <QMenuBar>
#include <QPainter>
#include <QPixmapCache>
#include <QProgressBar>
#include <QPushButton>
#include <QScopeGuard>
#include <QSlider>
#include <QTableView>
#include <QtTest>
#include <climits>

class DarkStyleTest : public QObject {
	Q_OBJECT

	DarkStyleImpl dark{DarkStyleImpl::Theme::Dark};
	DarkStyleImpl light{DarkStyleImpl::Theme::Light};
	const QStyle &style = dark;

	template<class Draw>
	static QImage render(QSize size, Draw draw)
	{
		QImage image(size, QImage::Format_ARGB32);
		image.fill(Qt::transparent);
		QPainter painter(&image);
		draw(&painter);
		painter.end();
		return image;
	}

private slots:
	void initTestCase()
	{
		QPalette palette;
		dark.polish(palette);
		light.polish(palette);
	}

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

	void itemText_data()
	{
		QTest::addColumn<QString>("text");
		QTest::addColumn<int>("width");
		QTest::addColumn<Qt::TextElideMode>("mode");

		const QString text = QStringLiteral("先頭🙂日本語の長い項目名と絵文字🌸末尾").repeated(3);
		QTest::newRow("left") << text << 100 << Qt::ElideLeft;
		QTest::newRow("middle") << text << 100 << Qt::ElideMiddle;
		QTest::newRow("right") << text << 100 << Qt::ElideRight;
		QTest::newRow("none") << text << 100 << Qt::ElideNone;
		QTest::newRow("narrow") << text << 5 << Qt::ElideRight;
		QTest::newRow("short") << QStringLiteral("短い") << 200 << Qt::ElideRight;
		QTest::newRow("long") << QString(8000, 'A') << 200 << Qt::ElideRight;
	}

	void itemText()
	{
		QFETCH(QString, text);
		QFETCH(int, width);
		QFETCH(Qt::TextElideMode, mode);

		QImage actual(width, 32, QImage::Format_ARGB32);
		actual.fill(Qt::transparent);
		QImage expected = actual;
		QStyleOptionViewItem option;
		option.rect = actual.rect();
		option.features = QStyleOptionViewItem::HasDisplay;
		option.state = QStyle::State_Enabled;
		option.font = QApplication::font();
		option.text = text;
		option.textElideMode = mode;

		QPainter painter(&actual);
		style.drawControl(QStyle::CE_ItemViewItem, &option, &painter);
		painter.end();

		const QRect rect = style.subElementRect(QStyle::SE_ItemViewItemText, &option).adjusted(2, 0, 0, 0);
		QPainter reference(&expected);
		reference.setFont(option.font);
		const QString elided = reference.fontMetrics().elidedText(text, mode, rect.width());
		style.drawItemText(&reference, rect, option.displayAlignment, option.palette, true, elided, QPalette::Text);
		reference.end();
		QCOMPARE(actual, expected);
	}

	void progressRange()
	{
		QStyleOptionProgressBar bar;
		for (bool horizontal : {true, false}) {
			bar.state.setFlag(QStyle::State_Horizontal, horizontal);
			bar.rect = horizontal ? QRect(0, 0, 200, 24) : QRect(0, 0, 24, 200);
			for (bool inverted : {true, false}) {
				bar.invertedAppearance = inverted;
				auto contents = [&](int minimum, int maximum, int value) {
					bar.minimum = minimum;
					bar.maximum = maximum;
					bar.progress = value;
					return render(bar.rect.size(), [&](QPainter *p) {
						style.drawControl(QStyle::CE_ProgressBarContents, &bar, p);
					});
				};
				const QImage half = contents(0, 100000000, 50000000);
				for (int i = 0; i < 200; ++i) {
					const QPoint point = horizontal ? QPoint(i, 12) : QPoint(12, i);
					QCOMPARE(half.pixelColor(point).alpha() > 0, (i < 100) == (horizontal != inverted));
				}
				QCOMPARE(contents(INT_MIN, INT_MAX, 0), half);
				QCOMPARE(contents(0, 100, 101), contents(0, 100, 100));
				QCOMPARE(contents(0, 100, -1), contents(0, 100, 0));
				QCOMPARE(contents(0, 0, 0), contents(0, 100, 0));
			}
		}
	}

	void sliderTickLimits()
	{
		QStyleOptionSlider slider;
		slider.rect = QRect(0, 0, 200, 24);
		slider.orientation = Qt::Horizontal;
		slider.tickPosition = QSlider::TicksAbove;
		slider.tickInterval = 1;
		slider.subControls = QStyle::SC_SliderTickmarks;
		auto ticks = [&](int min, int max) {
			slider.minimum = min;
			slider.maximum = max;
			slider.sliderPosition = min;
			return render(slider.rect.size(), [&](QPainter *p) {
				style.drawComplexControl(QStyle::CC_Slider, &slider, p);
			});
		};
		const QImage reference = ticks(0, 10);
		QVERIFY(reference.pixelColor(12, 2).alpha() > 0);
		QCOMPARE(ticks(INT_MAX - 10, INT_MAX), reference);
		QCOMPARE(ticks(INT_MIN, INT_MIN + 10), reference);
		QVERIFY(ticks(INT_MIN, INT_MAX).pixelColor(188, 2).alpha() > 0);
	}

	void themeCache()
	{
		auto controls = [](const QStyle &s) {
			return render(QSize(200, 90), [&](QPainter *p) {
				QStyleOptionButton button;
				button.rect = QRect(0, 0, 200, 30);
				button.palette = s.standardPalette();
				s.drawControl(QStyle::CE_PushButtonBevel, &button, p);

				QStyleOptionSlider slider;
				slider.palette = button.palette;
				slider.state = QStyle::State_Enabled | QStyle::State_Horizontal;
				slider.orientation = Qt::Horizontal;
				slider.minimum = 0;
				slider.maximum = 100;
				slider.sliderPosition = 50;
				slider.pageStep = 10;
				slider.rect = QRect(0, 30, 200, 24);
				slider.subControls = QStyle::SC_SliderHandle | QStyle::SC_SliderGroove;
				s.drawComplexControl(QStyle::CC_Slider, &slider, p);
				p->translate(0, 60);
				slider.rect = QRect(0, 0, 200, 16);
				slider.subControls = QStyle::SC_All;
				s.drawComplexControl(QStyle::CC_ScrollBar, &slider, p);
			});
		};
		QPixmapCache::clear();
		const QImage expectedLight = controls(light);
		QPixmapCache::clear();
		const QImage expectedDark = controls(dark);
		QVERIFY(expectedDark != expectedLight);
		QCOMPARE(controls(light), expectedLight);
		QCOMPARE(controls(dark), expectedDark);
	}

	void itemBackground()
	{
		QTableView table;
		table.resize(320, 160);
		QStyleOptionViewItem option;
		option.rect = QRect(12, 0, 80, 24);
		auto panel = [&]() {
			return render(table.size(), [&](QPainter *p) {
				style.drawPrimitive(QStyle::PE_PanelItemViewItem, &option, p, &table);
			});
		};
		option.state = QStyle::State_Selected;
		table.setSelectionBehavior(QAbstractItemView::SelectColumns);
		for (const QRect &cell : {QRect(12, 0, 80, 24), QRect(12, 50, 80, 24), QRect(-10, 85, 52, 24)}) {
			option.rect = cell;
			const QImage image = panel();
			const int y = cell.center().y();
			QVERIFY(image.pixelColor(cell.right() - 3, y).alpha() > 0);
			QCOMPARE(image.pixelColor(cell.right() + 1, y).alpha(), 0);
		}

		table.setSelectionBehavior(QAbstractItemView::SelectRows);
		option.rect = QRect(40, 30, 80, 24);
		QVERIFY(panel().pixelColor(option.rect.center()).alpha() > 0);
		option.backgroundBrush = Qt::red;
		QCOMPARE(panel().pixelColor(option.rect.center()).alpha(), 255);
		option.state = QStyle::State_Enabled;
		QCOMPARE(panel().pixelColor(option.rect.center()), QColor(Qt::red));
	}

	void checkBoxStates()
	{
		for (const QStyle *s : {&dark, &light}) {
			for (auto element : {QStyle::PE_IndicatorCheckBox, QStyle::PE_IndicatorItemViewItemCheck}) {
				for (QStyle::State state : {QStyle::State(QStyle::State_Enabled), QStyle::State(),
											QStyle::State_Enabled | QStyle::State_Sunken}) {
					auto indicator = [&](QStyle::StateFlag flag) {
						QStyleOptionButton box;
						box.rect = QRect(0, 0, 16, 16);
						box.palette = s->standardPalette();
						box.state = state | flag;
						return render(box.rect.size(), [&](QPainter *p) {
							s->drawPrimitive(element, &box, p);
						});
					};
					const QImage off = indicator(QStyle::State_Off);
					const QImage partial = indicator(QStyle::State_NoChange);
					const QImage on = indicator(QStyle::State_On);
					QVERIFY(off != partial);
					QVERIFY(partial != on);
					QVERIFY(on != off);
				}
			}
		}
	}

	void menuArrows()
	{
		const QSize size(120, 32);
		for (auto direction : {Qt::LeftToRight, Qt::RightToLeft}) {
			QStyleOptionButton button;
			button.rect = QRect(QPoint(), size);
			button.state = QStyle::State_Enabled;
			button.direction = direction;
			button.palette = style.standardPalette();
			auto drawButton = [&]() {
				return render(size, [&](QPainter *p) {
					style.drawControl(QStyle::CE_PushButton, &button, p);
				});
			};
			const QImage plain = drawButton();
			button.features = QStyleOptionButton::HasMenu;
			const QImage menu = drawButton();
			const QRect contents = style.subElementRect(QStyle::SE_PushButtonContents, &button);
			const int width = style.pixelMetric(QStyle::PM_MenuButtonIndicator, &button);
			const QRect arrow = QStyle::visualRect(direction, contents, contents.adjusted(contents.width() - width, 0, 0, 0));
			QVERIFY(menu.copy(arrow) != plain.copy(arrow));
			button.text = QString(40, 'M');
			QVERIFY(drawButton() != menu);
			QCOMPARE(drawButton().copy(arrow), menu.copy(arrow));

			QStyleOptionComboBox combo;
			combo.rect = button.rect;
			combo.state = button.state;
			combo.palette = button.palette;
			combo.direction = direction;
			combo.editable = false;
			combo.subControls = QStyle::SC_ComboBoxFrame;
			auto drawCombo = [&]() {
				return render(size, [&](QPainter *p) {
					style.drawComplexControl(QStyle::CC_ComboBox, &combo, p);
					style.drawControl(QStyle::CE_ComboBoxLabel, &combo, p);
				});
			};
			const QImage frame = drawCombo();
			combo.subControls |= QStyle::SC_ComboBoxArrow;
			const QImage dropdown = drawCombo();
			const QRect comboArrow = style.subControlRect(QStyle::CC_ComboBox, &combo, QStyle::SC_ComboBoxArrow);
			QVERIFY(dropdown.copy(comboArrow) != frame.copy(comboArrow));
			combo.currentText = button.text;
			QVERIFY(drawCombo() != dropdown);
			QCOMPARE(drawCombo().copy(comboArrow), dropdown.copy(comboArrow));
		}
	}

	void headerSortIndicator()
	{
		for (auto direction : {Qt::LeftToRight, Qt::RightToLeft}) {
			QStyleOptionHeader header;
			header.direction = direction;
			header.orientation = Qt::Horizontal;
			header.state = QStyle::State_Enabled | QStyle::State_Horizontal;
			header.palette = style.standardPalette();
			header.rect = QRect(0, 0, 60, 28);
			header.textAlignment = Qt::AlignCenter;
			auto draw = [&](QStyleOptionHeader::SortIndicator indicator) {
				header.sortIndicator = indicator;
				return render(header.rect.size(), [&](QPainter *p) {
					style.drawControl(QStyle::CE_Header, &header, p);
				});
			};
			const QImage none = draw(QStyleOptionHeader::None);
			const QImage up = draw(QStyleOptionHeader::SortUp);
			const QImage down = draw(QStyleOptionHeader::SortDown);
			const QRect arrow = style.subElementRect(QStyle::SE_HeaderArrow, &header);
			QVERIFY(header.rect.contains(arrow));
			QVERIFY(!style.subElementRect(QStyle::SE_HeaderLabel, &header).intersects(arrow));
			QVERIFY(up.copy(arrow) != down.copy(arrow));
			QVERIFY(up.copy(arrow) != none.copy(arrow));
			QVERIFY(down.copy(arrow) != none.copy(arrow));
			header.text = QString(30, 'W');
			const QImage labeled = draw(QStyleOptionHeader::SortUp);
			QVERIFY(labeled != up);
			QCOMPARE(labeled.copy(arrow), up.copy(arrow));
		}
	}

	void progressText()
	{
		for (QStyle *s : {&dark, &light}) {
			for (auto orientation : {Qt::Horizontal, Qt::Vertical}) {
				QProgressBar bar;
				bar.setStyle(s);
				bar.setPalette(s->standardPalette());
				bar.setOrientation(orientation);
				bar.resize(orientation == Qt::Horizontal ? QSize(200, 28) : QSize(28, 200));
				bar.setValue(50);
				bar.setAlignment(Qt::AlignCenter);
				auto image = [&]() {
					return render(bar.size(), [&](QPainter *p) { bar.render(p); });
				};
				bar.setTextVisible(false);
				const QImage hidden = image();
				bar.setTextVisible(true);
				const QImage percent = image();
				QVERIFY(percent != hidden);
				bar.setFormat(QStringLiteral("%v / %m"));
				const QImage custom = image();
				QVERIFY(custom != percent);
				const QRect first = orientation == Qt::Horizontal ? QRect(0, 0, 100, 28) : QRect(0, 0, 28, 100);
				const QRect second = orientation == Qt::Horizontal ? first.translated(100, 0) : first.translated(0, 100);
				QVERIFY(custom.copy(first) != hidden.copy(first));
				QVERIFY(custom.copy(second) != hidden.copy(second));
				if (orientation == Qt::Vertical) {
					bar.setTextDirection(QProgressBar::BottomToTop);
					QVERIFY(image() != custom);
				}
				bar.setTextVisible(false);
				QCOMPARE(image(), hidden);
			}
		}
	}

	void themeColorChange()
	{
		const QString previousStyle = QApplication::style()->objectName();
		const QPalette previousPalette = QApplication::palette();
		const auto restore = qScopeGuard([&] {
			QApplication::setStyle(previousStyle);
			QApplication::setPalette(previousPalette);
		});

		class Button : public QPushButton {
		public:
			int paints = 0;
			void paintEvent(QPaintEvent *event) override
			{
				++paints;
				QPushButton::paintEvent(event);
			}
		};

		auto bevel = [](const QStyle &s) {
			QStyleOptionButton option;
			option.rect = QRect(0, 0, 120, 32);
			option.state = QStyle::State_Enabled;
			option.palette = s.standardPalette();
			QPixmapCache::clear();
			return render(option.rect.size(), [&](QPainter *p) {
				s.drawControl(QStyle::CE_PushButtonBevel, &option, p);
			});
		};

		const QColor white(Qt::white);
		const QColor blue(180, 205, 255);
		for (auto theme : {DarkStyleImpl::Theme::Dark, DarkStyleImpl::Theme::Light}) {
			auto *active = new DarkStyleImpl(theme, white);
			QApplication::setStyle(active);
			QApplication::setPalette(active->standardPalette());
			Button button;
			button.show();
			QTRY_VERIFY(button.paints > 0);
			const QPalette initial = QApplication::palette();
			const QImage initialImage = bevel(*active);

			DarkStyleImpl other(theme, blue);
			other.setThemeColor(Qt::green);
			QCOMPARE(QApplication::palette(), initial);
			for (const QColor &color : {blue, white}) {
				const int paints = button.paints;
				active->setThemeColor(color);
				DarkStyleImpl fresh(theme, color);
				QPalette expected;
				fresh.polish(expected);
				QCOMPARE(active->standardPalette(), expected);
				QCOMPARE(QApplication::palette(), expected);
				QTRY_VERIFY(button.paints > paints);
				QCOMPARE(button.palette().color(QPalette::Button), expected.color(QPalette::Button));
				const QImage current = bevel(*active);
				QCOMPARE(current, bevel(fresh));
				QCOMPARE(current == initialImage, color == white);
			}
			active->setThemeColor(QColor());
			QCOMPARE(active->themeColor(), white);
			QCOMPARE(QApplication::palette(), initial);
		}
	}

	void ninePatchCache()
	{
		auto button = [&](QSize size, bool pressed) {
			QStyleOptionButton option;
			option.rect = QRect(QPoint(), size);
			option.state = QStyle::State_Enabled;
			option.state.setFlag(QStyle::State_Sunken, pressed);
			option.palette = style.standardPalette();
			return render(size, [&](QPainter *p) {
				style.drawControl(QStyle::CE_PushButtonBevel, &option, p);
			});
		};

		const QSize small(90, 24);
		const QSize large(180, 36);
		QPixmapCache::clear();
		const QImage normal = button(small, false);
		QCOMPARE(button(small, false), normal);
		const QImage pressed = button(small, true);
		QVERIFY(pressed != normal);
		const QImage resized = button(large, false);
		QCOMPARE(button(small, false), normal);
		QPixmapCache::clear();
		QCOMPARE(button(small, true), pressed);
		QCOMPARE(button(large, false), resized);

		QStyleOptionSlider scroll;
		scroll.state = QStyle::State_Enabled | QStyle::State_Horizontal;
		scroll.orientation = Qt::Horizontal;
		scroll.palette = style.standardPalette();
		scroll.minimum = 0;
		scroll.maximum = 100;
		scroll.sliderPosition = 40;
		scroll.pageStep = 25;
		scroll.subControls = QStyle::SC_All;
		auto scrollBar = [&](int height) {
			scroll.rect = QRect(0, 0, 240, height);
			return render(scroll.rect.size(), [&](QPainter *p) {
				style.drawComplexControl(QStyle::CC_ScrollBar, &scroll, p);
			});
		};
		const QImage thin = scrollBar(16);
		const QImage thick = scrollBar(24);
		QCOMPARE(scrollBar(16), thin);
		QCOMPARE(scrollBar(24), thick);
		scroll.activeSubControls = QStyle::SC_ScrollBarSlider;
		const QImage hover = scrollBar(24);
		QVERIFY(hover != thick);
		QPixmapCache::clear();
		QCOMPARE(scrollBar(24), hover);
	}
};

QTEST_MAIN(DarkStyleTest)
#include "DarkStyleTest.moc"
