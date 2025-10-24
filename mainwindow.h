#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStack>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void on_btnNum0_clicked();
    void on_btnNum1_clicked();
    void on_btnNum2_clicked();
    void on_btnNum3_clicked();
    void on_btnNum4_clicked();
    void on_btnNum5_clicked();
    void on_btnNum6_clicked();
    void on_btnNum7_clicked();
    void on_btnNum8_clicked();
    void on_btnNum9_clicked();
    void on_btnNumpoint_clicked();

    void on_btnNumplus_clicked();
    void on_btnNumsubtract_clicked();
    void on_btnNummultiply_clicked();
    void on_btnNumdivide_clicked();

    void on_btnNumequal_clicked();
    void on_btnNumC_clicked();
    void on_btnNumdelete_clicked();
    void on_btnNumplusminus_clicked();


    void on_btnNumpercentage_clicked();

    void on_btnNumCE_clicked();

    void on_btnNumreciprocal_clicked();

    void on_btnNumsquare_clicked();

    void on_btnNumsquareroot_clicked();

private:
    Ui::MainWindow *ui;
    QString oprand;          // 当前输入的操作数
    QStack<QString> oprands; // 操作数栈
    QStack<QString> opcodes; // 操作符栈

    void btnNumClicked(const QString &num);
    void btnBinaryOperatorClicked(const QString &op);
    void btnUnaryOperatorClicked();
    QString calculation(bool *ok);
};
#endif // MAINWINDOW_H
