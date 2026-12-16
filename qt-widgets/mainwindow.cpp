#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    for(int i = 0; i < 8; i++)
    {
        axes.push_back({i+1, 0, false, false, false, false});
    }
    UpdateUI();
}

MainWindow::~MainWindow()
{
    delete ui;
}

AxisStatus* MainWindow::FindAxisById(int id)
{
    for(size_t i=0;i<axes.size();i++)
        if(axes[i].id==id)
        {
            return &axes[i];
        }
    return nullptr;
}

void MainWindow::UpdateUI()
{
    AxisStatus* selectedMotor = FindAxisById(currentAxis);
    if(selectedMotor==nullptr)
    {
        return;
    }

    ui->labelPosition->setText("Position: "+QString::number(selectedMotor->position));

    if(selectedMotor->Enable==true)
    {
        ui->labelStatus->setText("Status : Enabled");
    }
    else
    {
        ui->labelStatus->setText("Status : Disabled");
    }
    if(selectedMotor->Alarm==true)
    {
         ui->labelAlarm->setText("Alarm: Active");
    }
    else
    {
        ui->labelAlarm->setText("Alarm: Normal");
    }
    if(selectedMotor->homed==true)
    {
        ui->labelHome->setText("Home:homed");
    }
    else
    {
        ui->labelHome->setText("Home:Not homed");
    }
}

void MainWindow::on_btnEnable_clicked()
{
    AxisStatus* selectedMotor = FindAxisById(currentAxis);

    if(selectedMotor == nullptr)
    {
        return;
    }
    else if(selectedMotor->Alarm==true)
    {
    selectedMotor->Enable=false;
    }
    else
    {
       selectedMotor->Enable=true;
    }
    UpdateUI();
}

  void MainWindow::on_btnDisable_clicked()
  {
      AxisStatus* selectedMotor = FindAxisById(currentAxis);
      if(selectedMotor==nullptr)
      {
          return;
      }
      selectedMotor->Enable = false;
       UpdateUI();
  }


  void MainWindow::on_btnTriggerAlarm_clicked()
  {
      AxisStatus* selectedMotor = FindAxisById(currentAxis);
      if(selectedMotor==nullptr)
      {
          return;
      }
      selectedMotor->Alarm = true;
      selectedMotor->Enable = false;
      selectedMotor->homed = false;
      UpdateUI();
  }


  void MainWindow::on_btnResetAlarm_clicked()
  {
       AxisStatus* selectedMotor = FindAxisById(currentAxis);
      if(selectedMotor==nullptr)
      {
          return;
      }
      selectedMotor->Alarm = false;
      selectedMotor->Enable = false;
      selectedMotor->homed = false;
       UpdateUI();
  }


  void MainWindow::on_btnHome_clicked()
  {
       AxisStatus* selectedMotor = FindAxisById(currentAxis);
      if(selectedMotor==nullptr)
      {
          return;
      }
      else if(selectedMotor->Enable==false||selectedMotor->Alarm==true)
      {
          return;
      }
      else
      {
      selectedMotor->position=0;
      selectedMotor->homed=true;
      }
      UpdateUI();
  }


  void MainWindow::on_btnMove_clicked()
  {
      AxisStatus* selectedMotor = FindAxisById(currentAxis);
      QString dir = ui->comboDirection->currentText();
      int speed = ui->spinSpeed->value();
      int steps = ui->spinSteps->value();

      if(selectedMotor==nullptr)
      {
          return;
      }

      if(selectedMotor->Enable==false||selectedMotor->Alarm==true||selectedMotor->homed==false)
      {
          return;
      }

      if (speed<= 0||steps<= 0)
      {
          return;
      }

    long long targetPosition=selectedMotor->position;

      if(dir=="forward")
      {
        targetPosition+=steps;
      }
      else if(dir=="reverse")
      {
          targetPosition-=steps;
      }
      else
      {
          return;
      }

      if(targetPosition<-1000||targetPosition>1000)
      {
          return;
      }
      selectedMotor->position=targetPosition;
      UpdateUI();
  }

  void MainWindow::on_comboAxis_currentIndexChanged(int index)
  {
    int id = ui->comboAxis->currentText().toInt();
    currentAxis=id;
    UpdateUI();
  }
