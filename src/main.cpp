#include <QApplication>
#include <QFile>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("数据结构可视化");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("DataVisualizer");

    // 加载 QSS 样式表
    QFile styleFile(":/styles/main.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(styleFile.readAll());
        styleFile.close();
    }

    MainWindow window;
    window.show();

    return app.exec();
}
