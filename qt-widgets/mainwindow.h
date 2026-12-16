#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE
struct AxisStatus
{
    int id;
    int position;
    bool busy;
    bool Enable;
    bool Alarm;
    bool homed;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:


void on_btnEnable_clicked();


void on_btnDisable_clicked();

void on_btnTriggerAlarm_clicked();

void on_btnResetAlarm_clicked();

void on_btnHome_clicked();

void on_btnMove_clicked();

void on_comboAxis_currentIndexChanged(int index);

private:
    Ui::MainWindow *ui;
    std::vector<AxisStatus> axes;
    int currentAxis = 1;
    AxisStatus* FindAxisById(int id);
    void UpdateUI();
};
#endif // MAINWINDOW_H