#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QKeyEvent>
#include <QDebug>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("计算器");
    oprand.clear();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 数字按键处理
void MainWindow::btnNumClicked(const QString &num)
{
    // 避免多个小数点
    if (num == "." && oprand.contains("."))
        return;

    // 避免以多个0开头
    if (oprand == "0" && num != ".")
        oprand.clear();

    oprand += num;
    ui->display->setText(oprand);
}

// 二元运算符处理 (+, -, ×, ÷)
void MainWindow::btnBinaryOperatorClicked(const QString &op)
{
    if (oprand.isEmpty()) return;

    // 如果已有操作符，先计算再压入新操作符
    if (!opcodes.isEmpty()) {
        bool ok;
        QString temp = calculation(&ok);
        if (!ok) return;
    }

    oprands.push(oprand);
    oprand.clear();
    opcodes.push(op);
    ui->display->setText(op);
}

// 一元运算符处理 (±)
void MainWindow::btnUnaryOperatorClicked()
{
    if (oprand.isEmpty()) return;

    if (oprand.startsWith('-')) {
        oprand.remove(0, 1);
    } else {
        oprand.prepend('-');
    }
    ui->display->setText(oprand);
}

// 计算核心逻辑
QString MainWindow::calculation(bool *ok)
{
    double result = 0;
    if (oprands.size() >= 1 && !opcodes.isEmpty()) {
        double oprand2 = oprand.toDouble();
        double oprand1 = oprands.top().toDouble();
        oprands.pop();

        QString op = opcodes.top();
        opcodes.pop();

        if (op == "+") {
            result = oprand1 + oprand2;
        } else if (op == "-") {
            result = oprand1 - oprand2;
        } else if (op == "×") {
            result = oprand1 * oprand2;
        } else if (op == "÷") {
            if (qFuzzyCompare(oprand2, 0.0)) {
                if (ok) *ok = false;
                return "错误";
            }
            result = oprand1 / oprand2;
        }

        // 处理整数显示（去掉多余的.0）
        QString resultStr;
        if (result == (int)result) {
            resultStr = QString::number((int)result);
        } else {
            resultStr = QString::number(result, 'g', 10);
        }

        oprand = resultStr;
        if (ok) *ok = true;
        return resultStr;
    } else {
        if (ok) *ok = false;
        return "";
    }
}

// 键盘事件处理
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_0:
        on_btnNum0_clicked();
        break;
    case Qt::Key_1:
        on_btnNum1_clicked();
        break;
    case Qt::Key_2:
        on_btnNum2_clicked();
        break;
    case Qt::Key_3:
        on_btnNum3_clicked();
        break;
    case Qt::Key_4:
        on_btnNum4_clicked();
        break;
    case Qt::Key_5:
        on_btnNum5_clicked();
        break;
    case Qt::Key_6:
        on_btnNum6_clicked();
        break;
    case Qt::Key_7:
        on_btnNum7_clicked();
        break;
    case Qt::Key_8:
        on_btnNum8_clicked();
        break;
    case Qt::Key_9:
        on_btnNum9_clicked();
        break;
    case Qt::Key_Plus:
        on_btnNumplus_clicked();
        break;
    case Qt::Key_Minus:
        on_btnNumsubtract_clicked();
        break;
    case Qt::Key_Asterisk:
        on_btnNummultiply_clicked();
        break;
    case Qt::Key_Slash:
        on_btnNumdivide_clicked();
        break;
    case Qt::Key_Enter:
    case Qt::Key_Return:
        on_btnNumequal_clicked();
        break;
    case Qt::Key_Backspace:
        on_btnNumdelete_clicked();
        break;
    case Qt::Key_Delete:
        on_btnNumC_clicked();
        break;
    case Qt::Key_Period:
        on_btnNumpoint_clicked();
        break;
    default:
        QMainWindow::keyPressEvent(event);
    }
}

// 数字按钮点击事件
void MainWindow::on_btnNum0_clicked()
{
    btnNumClicked("0");
}
void MainWindow::on_btnNum1_clicked()
{
    btnNumClicked("1");
}
void MainWindow::on_btnNum2_clicked()
{
    btnNumClicked("2");
}
void MainWindow::on_btnNum3_clicked()
{
    btnNumClicked("3");
}
void MainWindow::on_btnNum4_clicked()
{
    btnNumClicked("4");
}
void MainWindow::on_btnNum5_clicked()
{
    btnNumClicked("5");
}
void MainWindow::on_btnNum6_clicked()
{
    btnNumClicked("6");
}
void MainWindow::on_btnNum7_clicked()
{
    btnNumClicked("7");
}
void MainWindow::on_btnNum8_clicked()
{
    btnNumClicked("8");
}
void MainWindow::on_btnNum9_clicked()
{
    btnNumClicked("9");
}
void MainWindow::on_btnNumpoint_clicked()
{
    btnNumClicked(".");
}

// 运算符按钮点击事件
void MainWindow::on_btnNumplus_clicked()
{
    btnBinaryOperatorClicked("+");
}
void MainWindow::on_btnNumsubtract_clicked()
{
    btnBinaryOperatorClicked("-");
}
void MainWindow::on_btnNummultiply_clicked()
{
    btnBinaryOperatorClicked("×");
}
void MainWindow::on_btnNumdivide_clicked()
{
    btnBinaryOperatorClicked("÷");
}

// 等号按钮
void MainWindow::on_btnNumequal_clicked()
{
    if (oprand.isEmpty() || opcodes.isEmpty()) return;

    bool ok;
    QString result = calculation(&ok);
    if (ok) {
        ui->display->setText(result);
    } else {
        ui->display->setText("错误");
        oprand.clear();
    }
}

// 清除按钮
void MainWindow::on_btnNumC_clicked()
{
    oprand.clear();
    while (!oprands.isEmpty()) oprands.pop();
    while (!opcodes.isEmpty()) opcodes.pop();
    ui->display->clear();
}

// 退格按钮
void MainWindow::on_btnNumdelete_clicked()
{
    if (!oprand.isEmpty()) {
        oprand.chop(1);
        ui->display->setText(oprand);
    }
}

// 正负号按钮
void MainWindow::on_btnNumplusminus_clicked()
{
    btnUnaryOperatorClicked();
}



void MainWindow::on_btnNumpercentage_clicked()
{
    if (oprand.isEmpty()) return;
    double num = oprand.toDouble();
    num *= 0.01;
    oprand = QString::number(num);
    ui->display->setText(oprand);
}


void MainWindow::on_btnNumCE_clicked()
{
    oprand.clear();
    ui->display->clear();
}


void MainWindow::on_btnNumreciprocal_clicked()
{
    if (oprand.isEmpty() || oprand == "0") {
        ui->display->setText("错误");
        oprand.clear();
        return;
    }
    double num = 1.0 / oprand.toDouble();
    oprand = QString::number(num);
    ui->display->setText(oprand);
}


void MainWindow::on_btnNumsquare_clicked()
{
    if (oprand.isEmpty()) return;
    double num = oprand.toDouble();
    num *= num;
    oprand = QString::number(num);
    ui->display->setText(oprand);
}


void MainWindow::on_btnNumsquareroot_clicked()
{
    if (oprand.isEmpty() || oprand.toDouble() < 0) {
        ui->display->setText("错误");
        oprand.clear();
        return;
    }
    double num = sqrt(oprand.toDouble());
    oprand = QString::number(num);
    ui->display->setText(oprand);
}

