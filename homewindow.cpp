#include "homewindow.h"
#include "displaywind.h"
#include "playlist.h"
#include "controlbar.h"
#include "customslider.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QLabel>
#include <QPushButton>
#include <QDebug>

HomeWindow::HomeWindow(QWidget *parent)
    : QMainWindow(parent)
{
    initUI();//初始化界面的显示
    initMenuBar();//初始化菜单栏，这里它点了没反应的
    initConnections();//这里就是响应控制条的那些按钮反应了
}

HomeWindow::~HomeWindow()
{
}

void HomeWindow::initUI()
{
    // 窗口尺寸写死，不允许缩放
    setFixedSize(WINDOW_W, WINDOW_H);
    setWindowTitle(QStringLiteral("实时字幕渲染播放器"));

    // 中央部件
    QWidget *central = new QWidget(this);
    central->setObjectName(QStringLiteral("centralWidget"));
    central->setFixedSize(WINDOW_W, WINDOW_H - MENUBAR_H);
    setCentralWidget(central);

    // 视频显示区：尺寸写死
    m_display = new DisplayWind(central);
    m_display->setObjectName(QStringLiteral("display"));
    m_display->setFixedSize(DISPLAY_W, DISPLAY_H);
    m_display->move(0, 0);

    // 播放列表：尺寸写死
    m_playlist = new Playlist(central);
    m_playlist->setObjectName(QStringLiteral("playList"));
    m_playlist->setFixedSize(240, 520);
    m_playlist->move(DISPLAY_W, 0);
    m_playlist->Init();

    // 控制条：尺寸写死
    m_ctrlBar = new ControlBar(central);
    m_ctrlBar->setObjectName(QStringLiteral("ctrlBar"));
    m_ctrlBar->setFixedSize(WINDOW_W, CTRLBAR_H);
    m_ctrlBar->move(0, DISPLAY_H);
}

void HomeWindow::initMenuBar()
{
    QMenuBar *mb = menuBar();
    mb->setObjectName(QStringLiteral("menuBar"));
    mb->setFixedHeight(MENUBAR_H);

    QMenu *fileMenu = mb->addMenu(QStringLiteral("文件"));
    m_openFileAction = fileMenu->addAction(QStringLiteral("打开文件"));
    m_openFileAction->setObjectName(QStringLiteral("openFileAction"));
    m_openUrlAction = fileMenu->addAction(QStringLiteral("打开网络串流"));
    m_openUrlAction->setObjectName(QStringLiteral("openUrlAction"));

    QMenu *videoMenu = mb->addMenu(QStringLiteral("画面"));
    QMenu *directionMenu = videoMenu->addMenu(QStringLiteral("方向"));
    directionMenu->addAction(QStringLiteral("旋转"))->setObjectName(QStringLiteral("action_6"));
    directionMenu->addAction(QStringLiteral("翻转"))->setObjectName(QStringLiteral("action_7"));
    directionMenu->addAction(QStringLiteral("正常"))->setObjectName(QStringLiteral("action_8"));

    QMenu *toneMenu = videoMenu->addMenu(QStringLiteral("色调"));
    toneMenu->addAction(QStringLiteral("暖色"))->setObjectName(QStringLiteral("action_10"));
    toneMenu->addAction(QStringLiteral("冷色"))->setObjectName(QStringLiteral("action_11"));
    toneMenu->addAction(QStringLiteral("正常"))->setObjectName(QStringLiteral("action_12"));
}

void HomeWindow::initConnections()
{
    // 列表按钮：切换播放列表显示/隐藏
    connect(m_ctrlBar->listBtn(), &QPushButton::clicked, this, [this]() {
        m_isShowPlaylist = !m_isShowPlaylist;
        if (m_isShowPlaylist) {
            m_playlist->show();
            m_display->setFixedSize(DISPLAY_W, DISPLAY_H);
        } else {
            m_playlist->hide();
            m_display->setFixedSize(DISPLAY_W + PLAYLIST_W, DISPLAY_H);
        }
        qDebug() << (m_isShowPlaylist ? "【列表】显示" : "【列表】隐藏");
    });

    // 播放/暂停按钮
    connect(m_ctrlBar->playOrPauseBtn(), &QPushButton::clicked, this, [this]() mutable {
        static bool playing = false;
        playing = !playing;
        m_ctrlBar->playOrPauseBtn()->setText(playing ? QStringLiteral("暂停") : QStringLiteral("播放"));
        qDebug() << (playing ? "【播放】" : "【暂停】");
    });

    // 停止按钮
    connect(m_ctrlBar->stopBtn(), &QPushButton::clicked, this, [this]() {
        m_ctrlBar->playOrPauseBtn()->setText(QStringLiteral("播放"));
        m_ctrlBar->playSlider()->setValue(0);
        m_ctrlBar->curPositionLabel()->setText(QStringLiteral("00:00:00"));
        qDebug() << "【停止】";
    });

    // 倍速按钮
    connect(m_ctrlBar->speedBtn(), &QPushButton::clicked, this, [this]() mutable {
        static int idx = 0;
        const char* speeds[] = {"1.0x", "1.25x", "1.5x", "2.0x", "0.5x"};
        idx = (idx + 1) % 5;
        m_ctrlBar->speedBtn()->setText(QString::fromLatin1(speeds[idx]));
        qDebug() << "【倍速】" << speeds[idx];
    });

    // 显示比例按钮
    connect(m_ctrlBar->displayRatioBtn(), &QPushButton::clicked, this, [this]() mutable {
        static int idx = 0;
        const char* ratios[] = {"16:9", "4:3", "全屏", "原始"};
        idx = (idx + 1) % 4;
        m_ctrlBar->displayRatioBtn()->setText(QString::fromLatin1(ratios[idx]));
        qDebug() << "【显示比例】" << ratios[idx];
    });

    // 其他按钮仅打印日志
    connect(m_ctrlBar->backFastBtn(), &QPushButton::clicked, []() { qDebug() << "【快退】"; });
    connect(m_ctrlBar->forwardFastBtn(), &QPushButton::clicked, []() { qDebug() << "【快进】"; });
    connect(m_ctrlBar->prevBtn(), &QPushButton::clicked, []() { qDebug() << "【前一】"; });
    connect(m_ctrlBar->nextBtn(), &QPushButton::clicked, []() { qDebug() << "【后一】"; });
    connect(m_ctrlBar->screenBtn(), &QPushButton::clicked, []() { qDebug() << "【截屏】"; });
    connect(m_ctrlBar->settingBtn(), &QPushButton::clicked, []() { qDebug() << "【设置】"; });

    // 滑块仅打印日志
    connect(m_ctrlBar->playSlider(), &CustomSlider::SigCustomSliderValueChanged, [](int v) {
        qDebug() << "【进度】" << v;
    });
    connect(m_ctrlBar->volumeSlider(), &CustomSlider::SigCustomSliderValueChanged, [](int v) {
        qDebug() << "【音量】" << v;
    });

    // 初始化时间
    m_ctrlBar->curPositionLabel()->setText(QStringLiteral("20:10:00"));
    m_ctrlBar->totalDurationLabel()->setText(QStringLiteral("24:00:00"));
}