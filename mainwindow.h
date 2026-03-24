#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QString>
#include<QPushButton>
#include<QMediaPlayer>
#include <QAudioOutput>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
enum PLAYMODE
{
    ORDER_MODE,
    RAND_MODE,
    CIRCLE_MODE,
};
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    //播放状态
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    //进度条
    void seekPosition(int percent);
    void updateProgress();
    void stop();
private:
    //按钮样式
    void setButtonstyle(QPushButton * btn,const QString & filename);
    void initButton();
    //背景
    void SetBackGround(const QString &filename);
    //mp3 文件
    void loadfile(QString &filepath);
    //播放
    void playmusic();
    //列表
    void showAnimation(QWidget * window);
    void hideAnimation(QWidget * window);
    //自动下一首
    void next();
private:
    Ui::MainWindow *ui;
    QMediaPlayer * m_player = nullptr;
    QAudioOutput * m_output = nullptr;
    QAudioOutput *audioOutput = new QAudioOutput(this);
    PLAYMODE mode;
    QString filepath;
    bool IsShowList;
};
#endif // MAINWINDOW_H
