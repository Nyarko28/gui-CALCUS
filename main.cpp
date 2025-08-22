#include <QApplication>
#include "calculator.h"

int main(int argc, char *argv[])
{
	QApplication app(argc, argv);
	Calculator w;
	w.setWindowTitle("Graphic Calculator");
	w.resize(420, 600);
	w.show();
	return app.exec();
} 