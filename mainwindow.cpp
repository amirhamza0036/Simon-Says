#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <cstdlib>
#include <ctime>
#include <QTextStream>
#include <QFile>
#include <QElapsedTimer>
#include <QThread>
#include <QCoreApplication>

MainWindow::MainWindow(QWidget * parent)
 : QMainWindow(parent)
 , ui(new Ui::MainWindow)
  
{
    ui->setupUi(this);
    srand(time(0));
    
    startX[0] = ui->redButton->x();
    startY[0] = ui->redButton->y();

    startX[1] = ui->greenButton->x();
    startY[1] = ui->greenButton->y();

    startX[2] = ui->blueButton->x();
    startY[2] = ui->blueButton->y();

    startX[3] = ui->yellowButton->x();
    startY[3] = ui->yellowButton->y();

    level = 0;
    inputIndex = 0;
    score = 0;
    currentStreak = 0;
    lives = 3;
    seconds = 0;
    flashSpeed = 750;
    playerTurn = false;


    loadHighScore();
    updateLives();

    ui->scoreLabel->setText("Score: 0 ⭐");
    ui->streakLabel -> setText("Streak: 0 🔥");
    ui->timeLabel -> setText("Time: 0 ⏰");
    ui->statusLabel->setText("Watch Colors!!");

    setButtonsEnabled(false);

}
 MainWindow::~MainWindow(){
    delete ui;
 }

 void MainWindow::loadHighScore(){
    QFile file ("highscore.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&file);
        in >>bestScore;
        file.close();
    }
    else {
        bestScore = 0;
    }
    ui->bestLabel->setText("Best: " + QString::number(bestScore) + " 🏆");
 }
 void MainWindow::saveHighScore(){
    QFile file("highscore.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&file);
        out << bestScore;
        file.close();
    }
    
 }
 void MainWindow::setButtonsEnabled(bool enabled){
    ui->redButton->setEnabled(enabled);
    ui->greenButton->setEnabled(enabled);
    ui->blueButton->setEnabled(enabled);
    ui->yellowButton->setEnabled(enabled);
 }

 void MainWindow::updateLives(){
    QString hearts = "";
    for (int i=0; i<lives; i++)
    hearts += "♥ ";

    if(lives == 0)
    hearts = "💔";

    ui->livesLabel->setText(hearts);
 }
 void MainWindow::updateTime(){
    seconds=time(0) - startTime;
    ui->timeLabel->setText("Time: " + QString::number(seconds)+" ⏰");
 }
 void MainWindow::wait(int ms){
    QElapsedTimer t;
    t.start();
    while (t.elapsed() <ms &&isVisible()){
    QCoreApplication::processEvents();
    QThread::msleep(10);
    updateTime();
    }
 }
 void MainWindow::resetButtons(){
    ui->redButton->move(startX[0], startY[0]);
    ui->greenButton->move(startX[1], startY[1]);
    ui->blueButton->move(startX[2], startY[2]);
    ui->yellowButton->move(startX[3], startY[3]);
 }

 void MainWindow::on_startButton_clicked(){
    startGame();
 }

 void MainWindow::startGame(){
    int speedIndex = ui->speedComboBox->currentIndex();
    if (speedIndex == 0) flashSpeed = 750;
    else if (speedIndex == 1) flashSpeed = 500;
    else flashSpeed = 250;

    level = 0;
    inputIndex = 0;
    score = 0;
    currentStreak = 0;
    lives = 3;
    startTime = time(0);

    resetButtons();
    updateLives();

    ui->scoreLabel->setText("Score:  0 ⭐");
    ui->streakLabel->setText("Streak:  0 🔥");
    ui->startButton->setEnabled(false);
    ui->speedComboBox->setEnabled(false);

    nextLevel();
 }

 void MainWindow::nextLevel(){
    level++;
    playerTurn = false;

    sequence[level - 1] = rand()%4;
    ui->scoreLabel->setText("Score: " + QString::number(level-1)+" ⭐");
    ui->statusLabel->setText("Watch Colors!!");

    setButtonsEnabled(false);
     shuffleButtons();
    showSequence();
 }

void MainWindow::showSequence(){
    inputIndex = 0;
    playerTurn = false;
    setButtonsEnabled(false);

    wait(500);
    for (int i=0; i<level; i++){
        int color = sequence[i];
        flashButton(color);
        wait(flashSpeed/2);
    }
        playerTurn = true;
        ui->statusLabel->setText("Your Turn");
        setButtonsEnabled(true);
    }

    void MainWindow::flashButton(int color){
            QPushButton * btn = nullptr;
        QString originalStyle;

        if (color == 0){
             originalStyle = "background-color: #ff4d4d; color: white; border-radius: 12px; font-size: 26px; font-weight: bold; border: none;";
            btn = ui->redButton; 
        }
        else if( color == 1){
            btn = ui->greenButton; originalStyle = "background-color: #2ecc71; color: white; border-radius: 12px; font-size: 26px; font-weight: bold; border: none;";
        }
        else if (color == 2){
             btn = ui->blueButton; originalStyle = "background-color: #3b82f6; color: white; border-radius: 12px; font-size: 26px; font-weight: bold; border: none;";
        }
        else if(color == 3){
            btn = ui->yellowButton; originalStyle = "background-color: #facc15; color: black; border-radius: 12px; font-size: 26px; font-weight: bold; border: none;";
        }
        if (btn){
            playSound(color);
            btn->setStyleSheet("background-color:white; color: black; border-radius: 24px; font-size: 26px; font-weight: bold; border: 4px solid #00e5ff;");
            wait(flashSpeed/2);
            btn->setStyleSheet(originalStyle);
         }
        }
     void MainWindow::checkInput(){
        if (!playerTurn) return;

        playerTurn = false;
        setButtonsEnabled(false);

        if(playerInput[inputIndex] != sequence[inputIndex]){
            playSound(4);
            lives--;
            currentStreak = 0;
            ui->streakLabel->setText("Streak: 0 🔥");
            updateLives();
            updateTime();

            if(lives==0){
                flashButton(sequence[inputIndex]);
                gameOver(false);
            }
            else{
                ui->statusLabel->setText("Wrong!❌ Try again");
                wait(1200);
                ui->statusLabel->setText("Watch Colors!!");
                showSequence();
            }
            return;
        }
        flashButton(playerInput[inputIndex]);
        inputIndex++;

        if(inputIndex == level){
            score++;
            currentStreak++;
            ui->scoreLabel->setText("Score: " + QString::number(score)+" ⭐");
            ui->streakLabel->setText("Streak: " + QString::number(currentStreak) + " 🔥");
            updateTime();

            if(level==MAX_LEVEL){
                gameOver(true);
                return ;
            }
            ui->statusLabel->setText("Correct ✅");
            wait(800);
            nextLevel();
        }
        else {
            playerTurn = true;
            setButtonsEnabled(true);
        }
     }
     void MainWindow::gameOver(bool won){
        playerTurn = false;
        setButtonsEnabled(false);
        updateTime();

        bool newBest = false;
        if(score > bestScore){
            bestScore = score;
            ui->bestLabel->setText("Best: " + QString::number(bestScore) + " 🏆");
         saveHighScore();
         newBest = true;
        }
        currentStreak = 0;
        ui->streakLabel->setText("Streak: 0 🔥");
        
        if(won){
            ui->statusLabel->setText("You Win! 🎉");
        }
        else{
             QString message = "Game Over! Score: " + QString::number(score);
             if(newBest)
             message += "  New Best!!";
             ui->statusLabel->setText(message);
        }
         ui->startButton->setText("Play Again");
            ui->startButton->setEnabled(true);
            ui->speedComboBox->setEnabled(true);
    }
     
  void MainWindow::on_redButton_clicked(){
    if (!playerTurn) return;
    playerInput[inputIndex] = 0;
    checkInput ();
  }

   void MainWindow::on_greenButton_clicked(){
    if (!playerTurn) return;
    playerInput[inputIndex] = 1;
    checkInput ();
  }

   void MainWindow::on_blueButton_clicked(){
    if (!playerTurn) return;
    playerInput[inputIndex] = 2;
    checkInput ();
  }

   void MainWindow::on_yellowButton_clicked(){
    if (!playerTurn) return;
    playerInput[inputIndex] = 3;
    checkInput ();
  }

  void MainWindow::playSound(int color){
    QApplication::beep();
  }

void MainWindow::shuffleButtons() {
        int rx = ui->redButton->x();
    int ry = ui->redButton->y();

    ui->redButton->move(ui->blueButton->x(), ui->blueButton->y());
    ui->blueButton->move(ui->greenButton->x(), ui->greenButton->y());
    ui->greenButton->move(ui->yellowButton->x(), ui->yellowButton->y());
    ui->yellowButton->move(rx, ry);
}
