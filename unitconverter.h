#ifndef UNITCONVERTER_H
#define UNITCONVERTER_H

#include <QString>
#include <QHash>

class UnitConverter {
public:
	static double convertLength(double value, const QString &from, const QString &to);
	static double convertVolume(double value, const QString &from, const QString &to);
	static double convertWeight(double value, const QString &from, const QString &to);
	static double convertTemperature(double value, const QString &from, const QString &to);
	static double convertCurrency(double value, const QString &from, const QString &to);
	static double convert(const QString &type, double value, const QString &from, const QString &to);

private:
	static const QHash<QString, double> &lengthToMeter();
	static const QHash<QString, double> &volumeToLiter();
	static const QHash<QString, double> &weightToKg();
	static const QHash<QString, double> &currencyToUSD();
};

#endif // UNITCONVERTER_H 