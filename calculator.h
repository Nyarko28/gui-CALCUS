#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QTabWidget>
#include <QLabel>
#include <QComboBox>
#include <QGroupBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QMessageBox>
#include <cmath>

class Calculator : public QMainWindow
{
    Q_OBJECT

public:
    Calculator(QWidget *parent = nullptr);
    ~Calculator();

private slots:
    void digitClicked();
    void operatorClicked();
    void equalClicked();
    void clearAll();
    void clearEntry();
    void backspace();
    void decimalClicked();
    void plusMinusClicked();
    void percentClicked();
    void sqrtClicked();
    void powerClicked();
    void moduloClicked();
    void factorialClicked();
    void unitConversion();
    void switchMode();

private:
    void createCalculatorUI();
    void createUnitConverterUI();
    void setupConnections();
    double calculateResult();
    void updateDisplay();
    void clearMemory();
    
    // Calculator variables
    QLineEdit *display;
    QLineEdit *expressionDisplay;
    QString pendingOperator;
    double pendingValue;
    bool waitingForOperand;
    QString currentExpression;
    
    // UI elements
    QTabWidget *tabWidget;
    QWidget *calculatorTab;
    QWidget *converterTab;
    
    // Unit converter variables
    QComboBox *conversionType;
    QComboBox *fromUnit;
    QComboBox *toUnit;
    QLineEdit *inputValue;
    QLineEdit *outputValue;
    QPushButton *convertButton;
};

#endif // CALCULATOR_H 