#include "unitconverter.h"
#include <stdexcept>

static QHash<QString, double> makeLength()
{
	QHash<QString, double> m;
	m["m"] = 1.0;
	m["km"] = 1000.0;
	m["cm"] = 0.01;
	m["mm"] = 0.001;
	m["in"] = 0.0254;
	m["ft"] = 0.3048;
	m["yd"] = 0.9144;
	m["mi"] = 1609.344;
	return m;
}

static QHash<QString, double> makeVolume()
{
	QHash<QString, double> m;
	m["L"] = 1.0;
	m["mL"] = 0.001;
	m["gal"] = 3.78541;
	m["qt"] = 0.946353;
	m["pt"] = 0.473176;
	m["cup"] = 0.24;
	return m;
}

static QHash<QString, double> makeWeight()
{
	QHash<QString, double> m;
	m["kg"] = 1.0;
	m["g"] = 0.001;
	m["lb"] = 0.45359237;
	m["oz"] = 0.0283495;
	m["ton"] = 1000.0;
	return m;
}

static QHash<QString, double> makeCurrency()
{
	QHash<QString, double> m; // relative to USD (static snapshot)
	m["USD"] = 1.0;
	m["EUR"] = 1.08;
	m["GBP"] = 1.30;
	m["JPY"] = 0.0065;
	m["INR"] = 0.012;
	m["NGN"] = 0.00065;
	m["CNY"] = 0.14;
	m["CAD"] = 0.74;
	m["AUD"] = 0.67;
	return m;
}

const QHash<QString, double> &UnitConverter::lengthToMeter() { static QHash<QString, double> m = makeLength(); return m; }
const QHash<QString, double> &UnitConverter::volumeToLiter() { static QHash<QString, double> m = makeVolume(); return m; }
const QHash<QString, double> &UnitConverter::weightToKg() { static QHash<QString, double> m = makeWeight(); return m; }
const QHash<QString, double> &UnitConverter::currencyToUSD() { static QHash<QString, double> m = makeCurrency(); return m; }

double UnitConverter::convertLength(double value, const QString &from, const QString &to)
{
	const auto &m = lengthToMeter();
	return value * m.value(from) / m.value(to);
}

double UnitConverter::convertVolume(double value, const QString &from, const QString &to)
{
	const auto &m = volumeToLiter();
	return value * m.value(from) / m.value(to);
}

double UnitConverter::convertWeight(double value, const QString &from, const QString &to)
{
	const auto &m = weightToKg();
	return value * m.value(from) / m.value(to);
}

double UnitConverter::convertTemperature(double value, const QString &from, const QString &to)
{
	if (from == to) return value;
	// Convert to Celsius first
	double c;
	if (from == "C") c = value;
	else if (from == "F") c = (value - 32.0) * 5.0 / 9.0;
	else if (from == "K") c = value - 273.15;
	else return value;
	// From Celsius to target
	if (to == "C") return c;
	if (to == "F") return c * 9.0 / 5.0 + 32.0;
	if (to == "K") return c + 273.15;
	return value;
}

double UnitConverter::convertCurrency(double value, const QString &from, const QString &to)
{
	const auto &m = currencyToUSD();
	double inUsd = value * m.value(from);
	return inUsd / m.value(to);
}

double UnitConverter::convert(const QString &type, double value, const QString &from, const QString &to)
{
	if (type == "Length") return convertLength(value, from, to);
	if (type == "Volume") return convertVolume(value, from, to);
	if (type == "Weight") return convertWeight(value, from, to);
	if (type == "Temperature") return convertTemperature(value, from, to);
	if (type == "Currency") return convertCurrency(value, from, to);
	return value;
} 