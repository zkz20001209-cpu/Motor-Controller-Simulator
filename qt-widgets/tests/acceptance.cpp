#include "mainwindow.h"

#include <QComboBox>
#include <QLabel>
#include <QPixmap>
#include <QProcess>
#include <QPushButton>
#include <QSpinBox>
#include <QTemporaryFile>
#include <QTest>

namespace {

class Panel : public MainWindow
{
public:
    Panel() { show(); }

    QComboBox *axis() { return findChild<QComboBox *>("comboAxis"); }

    void select(int id)
    {
        axis()->setCurrentIndex(axis()->findText(QString::number(id)));
    }

    void click(const char *name)
    {
        auto *button = findChild<QPushButton *>(name);
        Q_ASSERT(button);
        QTest::mouseClick(button, Qt::LeftButton);
    }

    void enableAndHome()
    {
        click("btnEnable");
        click("btnHome");
    }

    void moveAxis(int steps, int direction = 0, int speed = 100)
    {
        findChild<QComboBox *>("comboDirection")->setCurrentIndex(direction);
        findChild<QSpinBox *>("spinSpeed")->setValue(speed);
        findChild<QSpinBox *>("spinSteps")->setValue(steps);
        click("btnMove");
    }

    void expectState(int position, bool enabled, bool alarm, bool homed)
    {
        QCOMPARE(findChild<QLabel *>("labelPosition")->text(), QString("Position: %1").arg(position));
        QCOMPARE(findChild<QLabel *>("labelStatus")->text(), enabled ? "Status : Enabled" : "Status : Disabled");
        QCOMPARE(findChild<QLabel *>("labelAlarm")->text(), alarm ? "Alarm: Active" : "Alarm: Normal");
        QCOMPARE(findChild<QLabel *>("labelHome")->text(), homed ? "Home:homed" : "Home:Not homed");
    }

    void saveScreenshot(const QString &fileName)
    {
        const QString directory = qEnvironmentVariable("MOTOR_SIMULATOR_SCREENSHOTS");
        if (!directory.isEmpty()) {
            QVERIFY2(grab().save(directory + '/' + fileName), "Failed to save widget screenshot");
        }
    }
};

}

class Acceptance : public QObject
{
    Q_OBJECT

private slots:
    void t01Initialization()
    {
        Panel panel;
        QCOMPARE(panel.axis()->count(), 8);
        QCOMPARE(panel.axis()->currentText(), "1");
        for (int id = 1; id <= 8; ++id) {
            QCOMPARE(panel.axis()->itemText(id - 1), QString::number(id));
            panel.select(id);
            panel.expectState(0, false, false, false);
        }
    }

    void t02DisabledMove()
    {
        Panel panel;
        panel.enableAndHome();
        panel.click("btnDisable");
        panel.moveAxis(100);
        panel.expectState(0, false, false, true);
    }

    void t03NotHomedMove()
    {
        Panel panel;
        panel.click("btnEnable");
        panel.moveAxis(100);
        panel.expectState(0, true, false, false);
    }

    void t04ForwardAndReverse()
    {
        Panel panel;
        auto *direction = panel.findChild<QComboBox *>("comboDirection");
        QVERIFY(direction);
        QCOMPARE(direction->count(), 2);
        QCOMPARE(direction->itemText(0), "forward");
        QCOMPARE(direction->itemText(1), "reverse");
        panel.enableAndHome();
        panel.moveAxis(500);
        panel.expectState(500, true, false, true);
        panel.saveScreenshot("motion.png");
        panel.moveAxis(200, 1);
        panel.expectState(300, true, false, true);
    }

    void t05SoftwareLimits()
    {
        Panel panel;
        panel.enableAndHome();
        panel.moveAxis(1000);
        panel.expectState(1000, true, false, true);
        panel.moveAxis(1);
        panel.expectState(1000, true, false, true);
        panel.moveAxis(2000, 1);
        panel.expectState(-1000, true, false, true);
        panel.moveAxis(1, 1);
        panel.expectState(-1000, true, false, true);
        panel.moveAxis(10000);
        panel.expectState(-1000, true, false, true);
    }

    void t06TriggerAlarm()
    {
        Panel panel;
        panel.enableAndHome();
        panel.moveAxis(250);
        panel.click("btnTriggerAlarm");
        panel.expectState(250, false, true, false);
        panel.saveScreenshot("alarm.png");
    }

    void t07EnableWhileAlarmed()
    {
        Panel panel;
        panel.click("btnTriggerAlarm");
        panel.click("btnEnable");
        panel.expectState(0, false, true, false);
    }

    void t08AlarmReset()
    {
        Panel panel;
        panel.enableAndHome();
        panel.moveAxis(250);
        panel.click("btnTriggerAlarm");
        panel.click("btnResetAlarm");
        panel.expectState(250, false, false, false);
        panel.click("btnHome");
        panel.expectState(250, false, false, false);
        panel.click("btnEnable");
        panel.moveAxis(100);
        panel.expectState(250, true, false, false);
        panel.click("btnHome");
        panel.moveAxis(100);
        panel.expectState(100, true, false, true);
    }

    void t09PositionIsolation()
    {
        Panel panel;
        panel.enableAndHome();
        panel.moveAxis(100);
        panel.select(8);
        panel.enableAndHome();
        panel.moveAxis(200, 1);
        panel.expectState(-200, true, false, true);
        panel.select(1);
        panel.expectState(100, true, false, true);
        panel.select(2);
        panel.expectState(0, false, false, false);
    }

    void t10StateIsolation()
    {
        Panel panel;
        panel.enableAndHome();
        panel.click("btnTriggerAlarm");
        panel.select(2);
        panel.enableAndHome();
        panel.click("btnDisable");
        panel.select(3);
        panel.enableAndHome();
        panel.select(1);
        panel.expectState(0, false, true, false);
        panel.select(2);
        panel.expectState(0, false, false, true);
        panel.select(3);
        panel.expectState(0, true, false, true);
    }

    void t11ZeroInputs()
    {
        Panel panel;
        panel.enableAndHome();
        panel.moveAxis(100, 0, 0);
        panel.expectState(0, true, false, true);
        panel.moveAxis(100);
        panel.moveAxis(0, 1);
        panel.expectState(100, true, false, true);
    }

    void t12Restart()
    {
        {
            Panel panel;
            panel.select(8);
            panel.enableAndHome();
            panel.moveAxis(250);
            panel.click("btnTriggerAlarm");
            panel.expectState(250, false, true, false);
            QVERIFY(panel.close());
        }
        QTemporaryFile report;
        QVERIFY(report.open());
        const QString reportPath = report.fileName();
        report.close();
        QProcess nextLaunch;
        nextLaunch.start(QCoreApplication::applicationFilePath(), {"t01Initialization", "-o", reportPath + ",txt"});
        QVERIFY2(nextLaunch.waitForFinished(10000), qPrintable(nextLaunch.errorString()));
        QCOMPARE(nextLaunch.exitStatus(), QProcess::NormalExit);
        QVERIFY(report.open());
        const QByteArray output = report.readAll();
        QVERIFY2(nextLaunch.exitCode() == 0, output.constData());
        QVERIFY2(output.contains("Acceptance::t01Initialization()"), output.constData());
    }
};

QTEST_MAIN(Acceptance)
#include "acceptance.moc"
