#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QApplication>
#include <QFile>
#include <QTextStream>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

const int MAX_LEVEL = 50;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_startButton_clicked();
    void on_redButton_clicked();
    void on_greenButton_clicked();
    void on_blueButton_clicked();
    void on_yellowButton_clicked();
    void shuffleButtons();
    void updateTime();

private:
    Ui::MainWindow *ui;

    int sequence[MAX_LEVEL];
    int playerInput[MAX_LEVEL];
    int score;
    int level;
    int lives;
    int inputIndex;
    int bestScore;
    int currentStreak;
    int flashSpeed;
    int seconds;
    time_t startTime;
    QTimer *gameTimer;
    bool playerTurn;
    int startX[4];
    int startY[4];

   
    void startGame();
    void nextLevel();
    void showSequence();
    void flashButton(int color);
    void checkInput();
    void gameOver(bool won);
    void setButtonsEnabled(bool enabled);
    void playSound(int color);
    void resetButtons();
    void updateLives();
    void wait(int ms);
    void loadHighScore();
    void saveHighScore();
};

#endif // MAINWINDOW_H