#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QPixmap>
#include<QPalette>
#include<QFile>
#include<QDir>
#include<QFileInfo>
#include<QMessageBox>
#include<time.h>
#include<QPropertyAnimation>
#include <QSlider>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),
    mode(ORDER_MODE),IsShowList(false)
{
    ui->setupUi(this);
    setWindowIcon(QIcon(":/Icon/music_title.png"));
    QTimer *m_progressTimer;
    setFixedSize(860,560);
    setWindowTitle("Music Play");
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(audioOutput);
    srand(time(NULL));
    initButton();
    ui->widget->move(0,450);
    SetBackGround(":/image/back1.jpg");
    ui->musiclist->setStyleSheet(
        "QListWidget{"
        "   border: none;"                     // 去掉生硬边框
        "   border-radius: 12px;"               // 圆角
        "   background: rgba(255, 255, 255, 80);"
        "   outline: 0;"                        // 去掉虚线框
        "}"
        "QListWidget::item{"
        "   border-radius: 8px;"                // 行圆角
        "   padding: 6px;"                       // 内边距
        "   margin: 3px;"                        // 行间距
        "   background: transparent;"
        "color: #000000;  "
        "}"
        "QListWidget::item:hover{"
        "   background: rgba(200, 200, 200, 100);"
        "}"
        "QListWidget::item:selected{"
        "   background: rgba(66, 165, 245, 150);"
        "   color: white;"
        "}"
        );
    // 进度条范围：0 ~ 100（百分比）
    ui->progressSlider->setRange(0, 100);
    ui->progressSlider->setValue(0);

    // 拖动时跳转
    connect(ui->progressSlider, &QSlider::sliderMoved, this, &MainWindow::seekPosition);

    // 定时更新进度
    m_progressTimer = new QTimer(this);
    connect(m_progressTimer, &QTimer::timeout, this, &MainWindow::updateProgress);
    m_progressTimer->start(200);
    connect(m_player, &QMediaPlayer::mediaStatusChanged,this, &MainWindow::onMediaStatusChanged);
    //m_player->setSource(QUrl::fromLocalFile("D:\\Qt\\try\\_music_player\\music_res\\G.E.M. Deng_zi_qi_tao_hua_nuo.mp3"));
    // qDebug() << "music exists?"
    //          << QFile::exists(":/music_res/G.E.M. Deng_zi_qi_tao_hua_nuo.mp3");
    filepath = "D:\\Qt\\try\\_music_player\\music_res";
    loadfile(filepath);
    connect(ui->musiclist, &QListWidget::itemDoubleClicked,
            this, &MainWindow::playmusic);
}

void MainWindow::setButtonstyle(QPushButton * btn,const QString & filename){
    btn->setFixedSize(50,50);
    btn->setIcon(QIcon(filename));
    btn->setIconSize(btn->size());
    btn->setStyleSheet(    "QPushButton{"
                       "color: white; border-radius: 8px;"
                       "}"
                       "QPushButton:hover{"
                       "   background: #42A5F5;"
                       "}"
                       "QPushButton:pressed{"
                       "   background: #0D47A1;"
                       "}");
}

void MainWindow::initButton(){
    setButtonstyle(ui->prevbtn,":/Icon/prev2.png");
    setButtonstyle(ui->playbtn,":/Icon/play2.png");
    setButtonstyle(ui->nextbtn,":/Icon/next2.png");
    setButtonstyle(ui->modebtn,":/Icon/order.png");
    setButtonstyle(ui->pushButton_5,":/Icon/music.png");
    ui->musiclist->hide();

    connect(ui->playbtn,&QPushButton::clicked,[=](){
        if(m_player->playbackState() == QMediaPlayer::PlayingState){

            m_player->pause();
            ui->playbtn->setIcon(QIcon(":/Icon/play2.png"));

        }else{
            playmusic();
            ui->playbtn->setIcon(QIcon(":/Icon/stop2.png"));
        }
    });

    connect(ui->modebtn,&QPushButton::clicked,[=](){
        if(mode==ORDER_MODE){
            mode=RAND_MODE;
            ui->modebtn->setIcon(QIcon(":/Icon/random.png"));
        }else if(mode==RAND_MODE){
            mode=CIRCLE_MODE;
            ui->modebtn->setIcon(QIcon(":/Icon/repeat2.png"));
        } else if(mode==CIRCLE_MODE){
            mode=ORDER_MODE;
             ui->modebtn->setIcon(QIcon(":/Icon/order.png"));
        }
    });

    connect(ui->nextbtn,&QPushButton::clicked,[=](){
        int currentRow = ui->musiclist->currentRow();

        int nextRow = 0;
        if(mode == ORDER_MODE){
            nextRow=(currentRow+1)%ui->musiclist->count();
        }else if(mode == RAND_MODE){
            if(ui->musiclist->count()!=1){
                do{
                    nextRow = rand()%ui->musiclist->count();
                }while (currentRow == nextRow);
            }else{
                nextRow=(currentRow+1)%ui->musiclist->count();
            }
        }else if(mode == CIRCLE_MODE){
            nextRow = currentRow;
        }
        ui->musiclist->setCurrentRow(nextRow);
        if(m_player->playbackState() == QMediaPlayer::PlayingState){
            playmusic();
        }else{
            m_player->pause();
        }
    });

    connect(ui->prevbtn,&QPushButton::clicked,[=](){
        int currentRow = ui->musiclist->currentRow();

        int prevRow = 0;
        if(mode == ORDER_MODE){
            prevRow=currentRow-1;
            if(prevRow<0){
                prevRow=ui->musiclist->count()-1;
            }
        }else if(mode == RAND_MODE){
            if(ui->musiclist->count()!=1){
                do{
                    prevRow = rand()%ui->musiclist->count();
                }while (currentRow == prevRow);
            }else{
                prevRow=(currentRow+1)%ui->musiclist->count();
            }

        }else if(mode == CIRCLE_MODE){
            prevRow = currentRow;
        }
        ui->musiclist->setCurrentRow(prevRow);
        if(m_player->playbackState() == QMediaPlayer::PlayingState){
        playmusic();
        }else{
            m_player->pause();
        }
    });

    connect(ui->pushButton_5,&QPushButton::clicked,[=](){
        if(IsShowList == false){
            ui->musiclist->show();
            showAnimation(ui->musiclist);
            IsShowList=true;
        }else{
            hideAnimation(ui->musiclist);
            ui->musiclist->hide();
            IsShowList=false;
        }
    });
}

void MainWindow::SetBackGround(const QString &filename){
    QPixmap pixmap(filename);
    QPixmap scalePixmap = pixmap.scaled(this->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    QPalette palett = this->palette();
    palett.setBrush(QPalette::Window,QBrush(scalePixmap));
    this->setPalette(palett);
}

void MainWindow::loadfile(QString &filepath){
    QDir dir(filepath);
    if(dir.exists()==false){
        QMessageBox::warning(this,"音乐文件夹","文件不存在");
        return;
    }
    QFileInfoList filelist = dir.entryInfoList(QDir::Files);
    for (auto element : filelist) {
        if(element.suffix() == "mp3"){
            ui->musiclist->addItem(element.baseName());
        }
    }
    ui->musiclist->setCurrentRow(0);
}

void MainWindow::playmusic(){
    QString musicpath = QDir(filepath).filePath(ui->musiclist->currentItem()->text() + ".mp3");
    m_player->setSource(QUrl::fromLocalFile(musicpath));
    m_player->play();
}

void MainWindow::next()
{
    int currentRow = ui->musiclist->currentRow();
    int nextRow = 0;
    int count = ui->musiclist->count();

    if (count == 0) return;

    if (mode == ORDER_MODE) {
        nextRow = (currentRow + 1) % count;
    } else if (mode == RAND_MODE) {
        if (count != 1) {
            do { nextRow = rand() % count; } while (nextRow == currentRow);
        } else {
            nextRow = 0;
        }
    } else if (mode == CIRCLE_MODE) {
        nextRow = currentRow;   // 单曲循环
    }

    ui->musiclist->setCurrentRow(nextRow);
    playmusic();   // 你已有的播放函数
}

void MainWindow::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::EndOfMedia) {
        qDebug() << ">>> 当前歌曲结束，切下一首";
        next();
    }
}

void MainWindow::showAnimation(QWidget * window){
    QPropertyAnimation animation(window,"pos");
    animation.setDuration(1000);
    animation.setStartValue(QPoint(this->width(),0));
    animation.setEndValue(QPoint((this->width()- ui->musiclist->width()),0));
    animation.start();
    QEventLoop loop;
    connect(&animation,&QPropertyAnimation::finished,&loop,&QEventLoop::quit);
    loop.exec();
}

void MainWindow::hideAnimation(QWidget * window){
    QPropertyAnimation *anim = new QPropertyAnimation(window, "pos");
    anim->setDuration(800);                          // 800 ms 可调整
    anim->setStartValue(QPoint((this->width()- ui->musiclist->width()),0));              // 当前位置
    anim->setEndValue(QPoint(this->width(), 0));     // 右侧屏幕外
    anim->setEasingCurve(QEasingCurve::OutCubic);    // 软润缓动
    anim->start(QAbstractAnimation::DeleteWhenStopped);

    // 动画结束再真正隐藏
}

void MainWindow::stop(){

}

void MainWindow::seekPosition(int percent)
{
    if (!m_player->duration()) return;
    qint64 newPos = percent * m_player->duration() / 100;
    m_player->setPosition(newPos);
}

void MainWindow::updateProgress()
{
    qint64 total = m_player->duration();
    qint64 current = m_player->position();
    if (total > 0) {
        int percent = static_cast<int>(current * 100 / total);
        ui->progressSlider->setValue(percent);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
