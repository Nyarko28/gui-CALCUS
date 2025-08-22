#include "calculator.h"
#include "unitconverter.h"

#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTabWidget>
#include <QComboBox>
#include <QLabel>
#include <QMessageBox>
#include <QDoubleValidator>
#include <QtMath>

Calculator::Calculator(QWidget *parent)
	: QMainWindow(parent), pendingValue(0.0), waitingForOperand(true)
{
	createCalculatorUI();
	createUnitConverterUI();

	tabWidget = new QTabWidget(this);
	tabWidget->addTab(calculatorTab, "Calculator");
	tabWidget->addTab(converterTab, "Converter");
	setCentralWidget(tabWidget);

	setupConnections();
}

Calculator::~Calculator() = default;

void Calculator::createCalculatorUI()
{
	calculatorTab = new QWidget(this);

	QVBoxLayout *mainLayout = new QVBoxLayout();

	expressionDisplay = new QLineEdit();
	expressionDisplay->setReadOnly(true);
	expressionDisplay->setAlignment(Qt::AlignRight);
	expressionDisplay->setStyleSheet("font-size: 14px; color: #666;");

	display = new QLineEdit("0");
	display->setReadOnly(true);
	display->setAlignment(Qt::AlignRight);
	display->setStyleSheet("font-size: 28px; padding: 8px;");

	mainLayout->addWidget(expressionDisplay);
	mainLayout->addWidget(display);

	QGridLayout *grid = new QGridLayout();

	QStringList buttonTexts = {
		"CE", "C", "⌫", "%",
		"7", "8", "9", "÷",
		"4", "5", "6", "×",
		"1", "2", "3", "-",
		"±", "0", ".", "+"
	};

	int row = 0, col = 0;
	QList<QPushButton*> buttons;
	for (const QString &text : buttonTexts) {
		QPushButton *btn = new QPushButton(text);
		btn->setMinimumHeight(44);
		buttons << btn;
		grid->addWidget(btn, row, col);
		col++;
		if (col == 4) { col = 0; row++; }
	}

	QPushButton *sqrtBtn = new QPushButton("√");
	QPushButton *powBtn = new QPushButton("x^y");
	QPushButton *modBtn = new QPushButton("mod");
	QPushButton *eqBtn = new QPushButton("=");
	sqrtBtn->setMinimumHeight(44);
	powBtn->setMinimumHeight(44);
	modBtn->setMinimumHeight(44);
	eqBtn->setMinimumHeight(44);

	grid->addWidget(sqrtBtn, row, 0);
	grid->addWidget(powBtn, row, 1);
	grid->addWidget(modBtn, row, 2);
	grid->addWidget(eqBtn, row, 3);

	mainLayout->addLayout(grid);
	calculatorTab->setLayout(mainLayout);

	// Store object names for retrieval in connections
	sqrtBtn->setObjectName("btn_sqrt");
	powBtn->setObjectName("btn_pow");
	modBtn->setObjectName("btn_mod");
	eqBtn->setObjectName("btn_eq");
}

void Calculator::createUnitConverterUI()
{
	converterTab = new QWidget(this);
	QVBoxLayout *v = new QVBoxLayout();

	QHBoxLayout *typeRow = new QHBoxLayout();
	typeRow->addWidget(new QLabel("Type:"));
	conversionType = new QComboBox();
	conversionType->addItems({"Length", "Volume", "Weight", "Temperature", "Currency"});
	typeRow->addWidget(conversionType, 1);
	v->addLayout(typeRow);

	QHBoxLayout *unitsRow = new QHBoxLayout();
	fromUnit = new QComboBox();
	toUnit = new QComboBox();
	unitsRow->addWidget(new QLabel("From:"));
	unitsRow->addWidget(fromUnit);
	unitsRow->addSpacing(8);
	unitsRow->addWidget(new QLabel("To:"));
	unitsRow->addWidget(toUnit);
	v->addLayout(unitsRow);

	QHBoxLayout *inputRow = new QHBoxLayout();
	inputRow->addWidget(new QLabel("Value:"));
	inputValue = new QLineEdit();
	inputValue->setValidator(new QDoubleValidator(inputValue));
	inputRow->addWidget(inputValue, 1);
	v->addLayout(inputRow);

	QHBoxLayout *outputRow = new QHBoxLayout();
	outputRow->addWidget(new QLabel("Result:"));
	outputValue = new QLineEdit();
	outputValue->setReadOnly(true);
	outputRow->addWidget(outputValue, 1);
	v->addLayout(outputRow);

	convertButton = new QPushButton("Convert");
	v->addWidget(convertButton);

	converterTab->setLayout(v);

	switchMode();
}

void Calculator::setupConnections()
{
	// Calculator buttons
	auto findButton = [this](const QString &text) -> QPushButton* {
		QList<QPushButton*> btns = calculatorTab->findChildren<QPushButton*>();
		for (QPushButton *b : btns) {
			if (b->text() == text) return b;
		}
		return nullptr;
	};

	// Digits and decimal
	for (const QString &t : {"0","1","2","3","4","5","6","7","8","9"})
		connect(findButton(t), &QPushButton::clicked, this, &Calculator::digitClicked);
	connect(findButton("."), &QPushButton::clicked, this, &Calculator::decimalClicked);

	// Editing
	connect(findButton("C"), &QPushButton::clicked, this, &Calculator::clearAll);
	connect(findButton("CE"), &QPushButton::clicked, this, &Calculator::clearEntry);
	connect(findButton("⌫"), &QPushButton::clicked, this, &Calculator::backspace);
	connect(findButton("±"), &QPushButton::clicked, this, &Calculator::plusMinusClicked);
	connect(findButton("%"), &QPushButton::clicked, this, &Calculator::percentClicked);

	// Operators
	connect(findButton("+"), &QPushButton::clicked, this, &Calculator::operatorClicked);
	connect(findButton("-"), &QPushButton::clicked, this, &Calculator::operatorClicked);
	connect(findButton("×"), &QPushButton::clicked, this, &Calculator::operatorClicked);
	connect(findButton("÷"), &QPushButton::clicked, this, &Calculator::operatorClicked);

	QPushButton *eq = calculatorTab->findChild<QPushButton*>("btn_eq");
	QPushButton *sq = calculatorTab->findChild<QPushButton*>("btn_sqrt");
	QPushButton *pw = calculatorTab->findChild<QPushButton*>("btn_pow");
	QPushButton *md = calculatorTab->findChild<QPushButton*>("btn_mod");
	connect(eq, &QPushButton::clicked, this, &Calculator::equalClicked);
	connect(sq, &QPushButton::clicked, this, &Calculator::sqrtClicked);
	connect(pw, &QPushButton::clicked, this, &Calculator::powerClicked);
	connect(md, &QPushButton::clicked, this, &Calculator::moduloClicked);

	// Converter
	connect(conversionType, &QComboBox::currentTextChanged, this, &Calculator::switchMode);
	connect(convertButton, &QPushButton::clicked, this, &Calculator::unitConversion);
}

void Calculator::digitClicked()
{
	QPushButton *clickedButton = qobject_cast<QPushButton*>(sender());
	if (!clickedButton) return;
	QString digit = clickedButton->text();

	if (display->text() == "0" && digit == "0") return;
	if (waitingForOperand) {
		display->setText(digit);
		waitingForOperand = false;
	} else {
		display->setText(display->text() + digit);
	}
}

void Calculator::decimalClicked()
{
	if (waitingForOperand) {
		display->setText("0.");
		waitingForOperand = false;
		return;
	}
	if (!display->text().contains('.'))
		display->setText(display->text() + '.');
}

void Calculator::operatorClicked()
{
	QPushButton *clickedButton = qobject_cast<QPushButton*>(sender());
	if (!clickedButton) return;
	QString op = clickedButton->text();
	if (op == "×") op = "*";
	if (op == "÷") op = "/";

	double operand = display->text().toDouble();
	if (!pendingOperator.isEmpty()) {
		// Chain operations
		if (op != "%" && op != "^") {
			// compute pending first for left-associative ops
			equalClicked();
		}
	}
	pendingValue = display->text().toDouble();
	pendingOperator = op;
	currentExpression = QString::number(pendingValue) + " " + clickedButton->text();
	expressionDisplay->setText(currentExpression);
	waitingForOperand = true;
}

void Calculator::equalClicked()
{
	double result = calculateResult();
	display->setText(QString::number(result, 'g', 16));
	expressionDisplay->clear();
	pendingOperator.clear();
	waitingForOperand = true;
}

double Calculator::calculateResult()
{
	double rhs = display->text().toDouble();
	double lhs = pendingValue;
	double result = rhs;

	if (pendingOperator == "+") result = lhs + rhs;
	else if (pendingOperator == "-") result = lhs - rhs;
	else if (pendingOperator == "*") result = lhs * rhs;
	else if (pendingOperator == "/") {
		if (qFuzzyCompare(rhs + 1.0, 1.0)) {
			QMessageBox::warning(this, "Error", "Division by zero");
			return lhs;
		}
		result = lhs / rhs;
	}
	else if (pendingOperator == "%") {
		if (qFuzzyCompare(rhs + 1.0, 1.0)) {
			QMessageBox::warning(this, "Error", "Modulo by zero");
			return lhs;
		}
		result = std::fmod(lhs, rhs);
	}
	else if (pendingOperator == "^") {
		result = std::pow(lhs, rhs);
	}

	currentExpression.clear();
	return result;
}

void Calculator::clearAll()
{
	display->setText("0");
	expressionDisplay->clear();
	pendingOperator.clear();
	pendingValue = 0.0;
	waitingForOperand = true;
}

void Calculator::clearEntry()
{
	display->setText("0");
	waitingForOperand = true;
}

void Calculator::backspace()
{
	if (waitingForOperand) return;
	QString t = display->text();
	if (t.size() <= 1) {
		display->setText("0");
		waitingForOperand = true;
		return;
	}
	t.chop(1);
	display->setText(t);
}

void Calculator::plusMinusClicked()
{
	double v = display->text().toDouble();
	v = -v;
	display->setText(QString::number(v, 'g', 16));
}

void Calculator::percentClicked()
{
	double v = display->text().toDouble();
	v = v / 100.0;
	display->setText(QString::number(v, 'g', 16));
}

void Calculator::sqrtClicked()
{
	double v = display->text().toDouble();
	if (v < 0) {
		QMessageBox::warning(this, "Error", "Square root of negative number");
		return;
	}
	double r = std::sqrt(v);
	display->setText(QString::number(r, 'g', 16));
	waitingForOperand = true;
}

void Calculator::powerClicked()
{
	pendingValue = display->text().toDouble();
	pendingOperator = "^";
	currentExpression = QString::number(pendingValue, 'g', 16) + " ^";
	expressionDisplay->setText(currentExpression);
	waitingForOperand = true;
}

void Calculator::moduloClicked()
{
	pendingValue = display->text().toDouble();
	pendingOperator = "%";
	currentExpression = QString::number(pendingValue, 'g', 16) + " mod";
	expressionDisplay->setText(currentExpression);
	waitingForOperand = true;
}

void Calculator::factorialClicked()
{
	double v = display->text().toDouble();
	if (v < 0 || std::floor(v) != v || v > 20) { // limit to avoid overflow
		QMessageBox::warning(this, "Error", "Factorial is defined for 0..20 integers");
		return;
	}
	unsigned long long n = static_cast<unsigned long long>(v);
	unsigned long long f = 1ULL;
	for (unsigned long long i = 2; i <= n; ++i) f *= i;
	display->setText(QString::number(static_cast<double>(f), 'g', 16));
	waitingForOperand = true;
}

void Calculator::updateDisplay()
{
	// Reserved for future: keep consistent formatting
}

void Calculator::clearMemory()
{
	pendingOperator.clear();
	pendingValue = 0.0;
	waitingForOperand = true;
}

void Calculator::switchMode()
{
	QString t = conversionType->currentText();
	fromUnit->clear();
	toUnit->clear();
	if (t == "Length") {
		fromUnit->addItems({"m","km","cm","mm","in","ft","yd","mi"});
		toUnit->addItems({"m","km","cm","mm","in","ft","yd","mi"});
	} else if (t == "Volume") {
		fromUnit->addItems({"L","mL","gal","qt","pt","cup"});
		toUnit->addItems({"L","mL","gal","qt","pt","cup"});
	} else if (t == "Weight") {
		fromUnit->addItems({"kg","g","lb","oz","ton"});
		toUnit->addItems({"kg","g","lb","oz","ton"});
	} else if (t == "Temperature") {
		fromUnit->addItems({"C","F","K"});
		toUnit->addItems({"C","F","K"});
	} else if (t == "Currency") {
		fromUnit->addItems({"USD","EUR","GBP","JPY","INR","NGN","CNY","CAD","AUD"});
		toUnit->addItems({"USD","EUR","GBP","JPY","INR","NGN","CNY","CAD","AUD"});
	}
}

void Calculator::unitConversion()
{
	double v = inputValue->text().toDouble();
	QString type = conversionType->currentText();
	QString from = fromUnit->currentText();
	QString to = toUnit->currentText();
	double r = UnitConverter::convert(type, v, from, to);
	outputValue->setText(QString::number(r, 'g', 16));
} 