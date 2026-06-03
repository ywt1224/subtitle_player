#include "ControlBar.h"
#include "customslider.h"
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPainter>
#include <QPaintEvent>

ControlBar::ControlBar(QWidget *parent)
    : QWidget(parent)
{
    initUI();
    initConnections();
    initStyle();
}

void ControlBar::initUI()
{
    // 对应原 .ui 中 native="true"
    setAttribute(Qt::WA_NativeWindow);
    setAttribute(Qt::WA_PaintOnScreen, false);
    setAttribute(Qt::WA_StyledBackground, true);

    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(800, 95);//设置最小宽度和固定高度（最大最小一致，就保证了高度不会变）
    setMaximumHeight(95);

    // 播放进度条：使用你原有的 CustomSlider
    m_playSlider = new CustomSlider(this);
    m_playSlider->setObjectName("playSlider");
    m_playSlider->setOrientation(Qt::Horizontal);
    m_playSlider->setMinimumSize(300, 20);
    m_playSlider->setMaximumSize(16777215, 20);

    // 音量滑块：使用你原有的 CustomSlider
    m_volumeSlider = new CustomSlider(this);
    m_volumeSlider->setObjectName("volumeSlider");
    m_volumeSlider->setOrientation(Qt::Horizontal);
    m_volumeSlider->setMinimumSize(100, 20);
    m_volumeSlider->setMaximumSize(100, 20);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(80);

    // URL
    m_urlLabel = new QLabel(QStringLiteral("URL"), this);
    QFont urlFont = m_urlLabel->font();
    urlFont.setPointSize(9);
    m_urlLabel->setFont(urlFont);

    m_urlEdit = new QLineEdit(this);
    m_urlEdit->setObjectName("lineEdit_3");
    m_urlEdit->setMinimumSize(300, 20);
    m_urlEdit->setPlaceholderText(QStringLiteral("输入媒体地址..."));

    // 播放控制按钮
    m_playOrPauseBtn = new QPushButton(QStringLiteral("播放"), this);
    m_playOrPauseBtn->setObjectName("playOrPauseBtn");
    m_playOrPauseBtn->setFixedSize(40, 30);

    m_stopBtn = new QPushButton(QStringLiteral("停止"), this);
    m_stopBtn->setObjectName("stopBtn");
    m_stopBtn->setFixedSize(40, 30);

    m_backFastBtn = new QPushButton(QStringLiteral("快退"), this);
    m_backFastBtn->setObjectName("backFastBtn");
    m_backFastBtn->setFixedSize(40, 30);

    m_forwardFastBtn = new QPushButton(QStringLiteral("快进"), this);
    m_forwardFastBtn->setObjectName("forwardFastBtn");
    m_forwardFastBtn->setFixedSize(40, 30);

    m_prevBtn = new QPushButton(QStringLiteral("前一"), this);
    m_prevBtn->setObjectName("prevBtn");
    m_prevBtn->setFixedSize(40, 30);

    m_nextBtn = new QPushButton(QStringLiteral("后一"), this);
    m_nextBtn->setObjectName("nextBtn");
    m_nextBtn->setFixedSize(40, 30);

    // 时间显示（等宽字体防止跳动）
    QFont monoFont(QStringLiteral("Courier New"), 9);
    if (!QFont(QStringLiteral("Courier New")).exactMatch()) {
        monoFont = QFont(QStringLiteral("Consolas"), 9);
    }

    m_curPosition = new QLabel(QStringLiteral("00:00:00"), this);
    m_curPosition->setObjectName("curPosition");
    m_curPosition->setMaximumWidth(65);
    m_curPosition->setFont(monoFont);
    m_curPosition->setAlignment(Qt::AlignCenter);

    m_labelSeparator = new QLabel(QStringLiteral("/"), this);
    m_labelSeparator->setObjectName("label_7");
    m_labelSeparator->setMaximumWidth(10);
    m_labelSeparator->setAlignment(Qt::AlignCenter);

    m_totalDuration = new QLabel(QStringLiteral("00:00:00"), this);
    m_totalDuration->setObjectName("totalDuration");
    m_totalDuration->setMaximumWidth(65);
    m_totalDuration->setFont(monoFont);
    m_totalDuration->setAlignment(Qt::AlignCenter);

    // 功能按钮
    m_speedBtn = new QPushButton(QStringLiteral("1.0x"), this);
    m_speedBtn->setObjectName("speedBtn");
    m_speedBtn->setMaximumSize(70, 30);

    m_screenBtn = new QPushButton(QStringLiteral("截屏"), this);
    m_screenBtn->setObjectName("screenBtn");
    m_screenBtn->setFixedSize(40, 30);

    m_displayRatioBtn = new QPushButton(QStringLiteral("16:9"), this);
    m_displayRatioBtn->setObjectName("displayRatioBtn");
    m_displayRatioBtn->setFixedSize(40, 30);

    m_settingBtn = new QPushButton(QStringLiteral("设置"), this);
    m_settingBtn->setObjectName("settingBtn");
    m_settingBtn->setFixedSize(40, 30);

    m_listBtn = new QPushButton(QStringLiteral("列表"), this);
    m_listBtn->setObjectName("listBtn");
    m_listBtn->setFixedSize(40, 30);

    // 缓存设置
    m_audioBufLabel = new QLabel(QStringLiteral("音频缓存"), this);
    m_audioBufLabel->setObjectName("label_5");
    m_audioBufLabel->setMinimumSize(50, 0);
    m_audioBufLabel->setMaximumSize(60, 16777215);

    m_audioBufEdit = new QLineEdit(this);
    m_audioBufEdit->setObjectName("audioBufEdit");
    m_audioBufEdit->setMinimumSize(60, 0);
    m_audioBufEdit->setMaximumSize(70, 30);
    m_audioBufEdit->setText(QStringLiteral("0"));
    m_audioBufEdit->setAlignment(Qt::AlignCenter);

    m_bufDurationLabel = new QLabel(QStringLiteral("缓存阈值"), this);
    m_bufDurationLabel->setObjectName("label_3");
    m_bufDurationLabel->setMinimumSize(40, 0);
    m_bufDurationLabel->setMaximumSize(60, 16777215);

    m_bufDurationBox = new QComboBox(this);
    m_bufDurationBox->setObjectName("bufDurationBox");
    m_bufDurationBox->setMaximumSize(80, 30);
    m_bufDurationBox->addItems({
        QStringLiteral("30ms"), QStringLiteral("100ms"), QStringLiteral("200ms"),
        QStringLiteral("400ms"), QStringLiteral("600ms"), QStringLiteral("800ms"),
        QStringLiteral("1000ms"), QStringLiteral("2000ms"), QStringLiteral("4000ms")
    });
    m_bufDurationBox->setCurrentIndex(5);

    m_videoBufLabel = new QLabel(QStringLiteral("视频缓存"), this);
    m_videoBufLabel->setObjectName("label_4");
    m_videoBufLabel->setMinimumSize(50, 0);
    m_videoBufLabel->setMaximumSize(60, 16777215);

    m_videoBufEdit = new QLineEdit(this);
    m_videoBufEdit->setObjectName("videoBufEdit");
    m_videoBufEdit->setMinimumSize(60, 0);
    m_videoBufEdit->setMaximumSize(70, 30);
    m_videoBufEdit->setText(QStringLiteral("0"));
    m_videoBufEdit->setAlignment(Qt::AlignCenter);

    m_jitterBufLabel = new QLabel(QStringLiteral("抖动值"), this);
    m_jitterBufLabel->setObjectName("label_2");
    m_jitterBufLabel->setMinimumSize(40, 0);
    m_jitterBufLabel->setMaximumSize(60, 16777215);

    m_jitterBufBox = new QComboBox(this);
    m_jitterBufBox->setObjectName("jitterBufBox");
    m_jitterBufBox->setMaximumSize(80, 30);
    m_jitterBufBox->addItems({
        QStringLiteral("30ms"), QStringLiteral("100ms"), QStringLiteral("200ms"),
        QStringLiteral("400ms"), QStringLiteral("600ms"), QStringLiteral("800ms"),
        QStringLiteral("1000ms")
    });
    m_jitterBufBox->setCurrentIndex(2);

    // ========== 布局 ==========
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(4);
    mainLayout->setContentsMargins(10, 4, 10, 4);

    // 第一行：播放进度条
    QHBoxLayout *sliderLayout = new QHBoxLayout();
    sliderLayout->addWidget(m_playSlider);
    mainLayout->addLayout(sliderLayout);

    // 第二行：URL + 缓存 Grid + 音量
    QHBoxLayout *midLayout = new QHBoxLayout();
    midLayout->setSpacing(8);
    midLayout->addWidget(m_urlLabel);
    midLayout->addWidget(m_urlEdit, 1);

    QGridLayout *bufLayout = new QGridLayout();
    bufLayout->setHorizontalSpacing(6);
    bufLayout->setVerticalSpacing(2);
    bufLayout->addWidget(m_audioBufLabel, 0, 0);
    bufLayout->addWidget(m_audioBufEdit, 0, 1);
    bufLayout->addWidget(m_bufDurationLabel, 0, 2);
    bufLayout->addWidget(m_bufDurationBox, 0, 3);
    bufLayout->addWidget(m_videoBufLabel, 1, 0);
    bufLayout->addWidget(m_videoBufEdit, 1, 1);
    bufLayout->addWidget(m_jitterBufLabel, 1, 2);
    bufLayout->addWidget(m_jitterBufBox, 1, 3);
    midLayout->addLayout(bufLayout);

    midLayout->addWidget(m_volumeSlider);
    mainLayout->addLayout(midLayout);

    // 第三行：播放控制按钮
    QHBoxLayout *ctrlLayout = new QHBoxLayout();
    ctrlLayout->setSpacing(3);
    ctrlLayout->addWidget(m_playOrPauseBtn);
    ctrlLayout->addWidget(m_stopBtn);
    ctrlLayout->addWidget(m_backFastBtn);
    ctrlLayout->addWidget(m_forwardFastBtn);
    ctrlLayout->addWidget(m_prevBtn);
    ctrlLayout->addWidget(m_nextBtn);
    ctrlLayout->addSpacing(10);
    ctrlLayout->addWidget(m_curPosition);
    ctrlLayout->addWidget(m_labelSeparator);
    ctrlLayout->addWidget(m_totalDuration);
    ctrlLayout->addSpacing(10);
    ctrlLayout->addWidget(m_speedBtn);
    ctrlLayout->addWidget(m_screenBtn);
    ctrlLayout->addWidget(m_displayRatioBtn);
    ctrlLayout->addStretch();
    ctrlLayout->addWidget(m_settingBtn);
    ctrlLayout->addWidget(m_listBtn);

    mainLayout->addLayout(ctrlLayout);
}

void ControlBar::initConnections()
{
    connect(m_playOrPauseBtn, &QPushButton::clicked, this, &ControlBar::playOrPauseClicked);
    connect(m_stopBtn, &QPushButton::clicked, this, &ControlBar::stopClicked);
    connect(m_backFastBtn, &QPushButton::clicked, this, &ControlBar::backFastClicked);
    connect(m_forwardFastBtn, &QPushButton::clicked, this, &ControlBar::forwardFastClicked);
    connect(m_prevBtn, &QPushButton::clicked, this, &ControlBar::prevClicked);
    connect(m_nextBtn, &QPushButton::clicked, this, &ControlBar::nextClicked);
    connect(m_speedBtn, &QPushButton::clicked, this, &ControlBar::speedClicked);
    connect(m_screenBtn, &QPushButton::clicked, this, &ControlBar::screenClicked);
    connect(m_displayRatioBtn, &QPushButton::clicked, this, &ControlBar::displayRatioClicked);
    connect(m_listBtn, &QPushButton::clicked, this, &ControlBar::listClicked);
    connect(m_settingBtn, &QPushButton::clicked, this, &ControlBar::settingClicked);
}

void ControlBar::initStyle()
{
    setStyleSheet(QStringLiteral(R"(
        ControlBar {
            background-color: #2b2b2b;
            border-top: 1px solid #3d3d3d;
        }
        QPushButton {
            background-color: #3c3c3c;
            color: #eeeeee;
            border: 1px solid #555555;
            border-radius: 3px;
            font-size: 12px;
        }
        QPushButton:hover {
            background-color: #4a4a4a;
            border: 1px solid #666666;
        }
        QPushButton:pressed {
            background-color: #555555;
        }
        QLabel {
            color: #cccccc;
            font-size: 12px;
        }
        QLineEdit {
            background-color: #3c3c3c;
            color: #eeeeee;
            border: 1px solid #555555;
            border-radius: 2px;
            font-size: 11px;
        }
        QComboBox {
            background-color: #3c3c3c;
            color: #eeeeee;
            border: 1px solid #555555;
            border-radius: 2px;
            font-size: 11px;
        }
        QComboBox::drop-down {
            border: none;
            width: 20px;
        }
        QComboBox QAbstractItemView {
            background-color: #3c3c3c;
            color: #eeeeee;
            selection-background-color: #505050;
        }
        CustomSlider {
            background: transparent;
        }
        CustomSlider::groove:horizontal {
            border: 1px solid #555555;
            height: 4px;
            background: #3c3c3c;
            border-radius: 2px;
        }
        CustomSlider::sub-page:horizontal {
            background: #0078d4;
            border-radius: 2px;
        }
        CustomSlider::handle:horizontal {
            background: #cccccc;
            border: 1px solid #999999;
            width: 10px;
            margin: -4px 0;
            border-radius: 5px;
        }
    )"));
}

void ControlBar::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
}

CustomSlider* ControlBar::playSlider() const { return m_playSlider; }
CustomSlider* ControlBar::volumeSlider() const { return m_volumeSlider; }

QPushButton* ControlBar::playOrPauseBtn() const { return m_playOrPauseBtn; }
QPushButton* ControlBar::stopBtn() const { return m_stopBtn; }
QPushButton* ControlBar::backFastBtn() const { return m_backFastBtn; }
QPushButton* ControlBar::forwardFastBtn() const { return m_forwardFastBtn; }
QPushButton* ControlBar::prevBtn() const { return m_prevBtn; }
QPushButton* ControlBar::nextBtn() const { return m_nextBtn; }

QLabel* ControlBar::curPositionLabel() const { return m_curPosition; }
QLabel* ControlBar::totalDurationLabel() const { return m_totalDuration; }

QPushButton* ControlBar::speedBtn() const { return m_speedBtn; }
QPushButton* ControlBar::screenBtn() const { return m_screenBtn; }
QPushButton* ControlBar::displayRatioBtn() const { return m_displayRatioBtn; }
QPushButton* ControlBar::listBtn() const { return m_listBtn; }
QPushButton* ControlBar::settingBtn() const { return m_settingBtn; }

QLineEdit* ControlBar::urlEdit() const { return m_urlEdit; }
QLineEdit* ControlBar::audioBufEdit() const { return m_audioBufEdit; }
QLineEdit* ControlBar::videoBufEdit() const { return m_videoBufEdit; }

QComboBox* ControlBar::bufDurationBox() const { return m_bufDurationBox; }
QComboBox* ControlBar::jitterBufBox() const { return m_jitterBufBox; }