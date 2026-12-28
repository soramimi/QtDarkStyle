#include "../DarkStyleInterface.h"
#include "MainWindow.h"
#include <QApplication>
#include <QPluginLoader>
#include <QProgressBar>
#include <QProxyStyle>

int main(int argc, char *argv[])
{
	if (0) {
		QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
	}
	QApplication a(argc, argv);

	bool darkstyle = true;

#if 1
	QPluginLoader loader("darkstyleplugin");
	
	std::shared_ptr<DarkStyle> darkstyleimpl;
	{
		DarkStyleInterface *plugin = dynamic_cast<DarkStyleInterface *>(loader.instance());
		if (plugin) {
			darkstyleimpl = std::shared_ptr<DarkStyle>(plugin->create());
			if (darkstyle) {
				darkstyleimpl->applyDarkStyle(&a);
			} else {
				darkstyleimpl->applyLightStyle(&a);
			}
		}
	}
#endif

	MainWindow w;
	w.setStyle(a.style());
	w.show();

	return a.exec();
}
