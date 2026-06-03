#include "playlist.h"
#include <QDir>
#include <QFileInfo>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QFileDialog>
#include <QDebug>
#include <QLoggingCategory>

Q_LOGGING_CATEGORY(playlistInfo, "Playlist.info")

Playlist::Playlist(QWidget *parent)
    : QWidget(parent),
    m_listWidget(nullptr),
    m_titleLabel(nullptr),
    m_addBtn(nullptr),
    m_delBtn(nullptr),
    m_clearBtn(nullptr)
{
    initUI();
    initConnections();
    initStyle();
}

Playlist::~Playlist()
{
}

void Playlist::initUI()
{
    // 对应原 .ui: native="true" 属性
    setAttribute(Qt::WA_NativeWindow);
    setAttribute(Qt::WA_PaintOnScreen, false);
    setAttribute(Qt::WA_StyledBackground, true);

    // 对应原 .ui: minimumSize 120x0, maximumSize 240x16777215
    setMinimumSize(120, 0);
    setMaximumSize(240, 16777215);

    // 标题
    m_titleLabel = new QLabel(QStringLiteral("播放列表"), this);

    // 列表（对应原 MediaList 功能）
    m_listWidget = new QListWidget(this);
    m_listWidget->setObjectName(QStringLiteral("List"));
    m_listWidget->setFocusPolicy(Qt::NoFocus);
    m_listWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_listWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_listWidget->setAlternatingRowColors(false);

    // 工具按钮
    m_addBtn = new QPushButton(QStringLiteral("添加"), this);
    m_delBtn = new QPushButton(QStringLiteral("删除"), this);
    m_clearBtn = new QPushButton(QStringLiteral("清空"), this);

    QHBoxLayout *toolLayout = new QHBoxLayout();
    toolLayout->setSpacing(4);
    toolLayout->addWidget(m_addBtn);
    toolLayout->addWidget(m_delBtn);
    toolLayout->addWidget(m_clearBtn);
    toolLayout->addStretch();

    // 主布局（对应原 .ui 的 QGridLayout，但用 QVBoxLayout 更合理）
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 1, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(m_titleLabel);
    mainLayout->addWidget(m_listWidget, 1);
    mainLayout->addLayout(toolLayout);
}

void Playlist::initConnections()
{
    // 列表信号
    connect(m_listWidget, &QListWidget::itemDoubleClicked, this, &Playlist::on_List_itemDoubleClicked);
    connect(m_listWidget, &QListWidget::itemSelectionChanged, this, &Playlist::on_List_itemSelectionChanged);

    // 按钮信号
    connect(m_addBtn, &QPushButton::clicked, this, [this]() {
        QStringList listFileName = QFileDialog::getOpenFileNames(
            this,
            QStringLiteral("打开文件"),
            QDir::homePath(),
            QStringLiteral("视频文件(*.ts *.mkv *.rmvb *.mp4 *.avi *.flv *.wmv *.3gp *.wav *.mp3 *.aac *.lcef)"));
        for (const QString &strFileName : listFileName) {
            OnAddFile(strFileName);
        }
    });

    connect(m_delBtn, &QPushButton::clicked, this, [this]() {
        int row = m_listWidget->currentRow();
        if (row >= 0) {
            delete m_listWidget->takeItem(row);
            // 调整当前索引
            if (m_nCurrentPlayListIndex >= m_listWidget->count()) {
                m_nCurrentPlayListIndex = qMax(0, m_listWidget->count() - 1);
            }
        }
    });

    connect(m_clearBtn, &QPushButton::clicked, this, [this]() {
        m_listWidget->clear();
        m_nCurrentPlayListIndex = 0;
    });
}

void Playlist::initStyle()
{
    setStyleSheet(QStringLiteral(R"(
        Playlist {
            background-color: #1e1e1e;
            border-left: 1px solid #3d3d3d;
        }
        QListWidget {
            background-color: #252525;
            color: #cccccc;
            border: 1px solid #3d3d3d;
            outline: none;
        }
        QListWidget::item {
            padding: 6px;
            border-bottom: 1px solid #333333;
        }
        QListWidget::item:selected {
            background-color: #0078d4;
            color: white;
        }
        QListWidget::item:hover {
            background-color: #3a3a3a;
        }
        QLabel {
            color: #cccccc;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton {
            background-color: #3c3c3c;
            color: #eeeeee;
            border: 1px solid #555555;
            border-radius: 3px;
            padding: 4px 8px;
            font-size: 11px;
        }
        QPushButton:hover {
            background-color: #4a4a4a;
        }
    )"));
}

bool Playlist::Init()
{
    setAcceptDrops(true);
    return true;
}

bool Playlist::IsSupportMovie(const QString &strFileName)
{
    return strFileName.endsWith(".mkv", Qt::CaseInsensitive) ||
           strFileName.endsWith(".rmvb", Qt::CaseInsensitive) ||
           strFileName.endsWith(".mp4", Qt::CaseInsensitive) ||
           strFileName.endsWith(".avi", Qt::CaseInsensitive) ||
           strFileName.endsWith(".flv", Qt::CaseInsensitive) ||
           strFileName.endsWith(".wmv", Qt::CaseInsensitive) ||
           strFileName.endsWith(".ts", Qt::CaseInsensitive) ||
           strFileName.endsWith(".3gp", Qt::CaseInsensitive) ||
           strFileName.endsWith(".wav", Qt::CaseInsensitive) ||
           strFileName.endsWith(".mp3", Qt::CaseInsensitive) ||
           strFileName.endsWith(".aac", Qt::CaseInsensitive) ||
           strFileName.endsWith(".lcef", Qt::CaseInsensitive) ||
           strFileName.startsWith("rtp://", Qt::CaseInsensitive) ||
           strFileName.startsWith("udp://", Qt::CaseInsensitive) ||
           strFileName.startsWith("rtmp://", Qt::CaseInsensitive) ||
           strFileName.startsWith("https://", Qt::CaseInsensitive) ||
           strFileName.startsWith("http://", Qt::CaseInsensitive);
}

void Playlist::on_List_itemDoubleClicked(QListWidgetItem *item)
{
    qCInfo(playlistInfo) << "play list double click:" << item->data(Qt::UserRole).toString();
    emit SigPlay(item->data(Qt::UserRole).toString().toStdString());
    m_nCurrentPlayListIndex = m_listWidget->row(item);
    m_listWidget->setCurrentRow(m_nCurrentPlayListIndex);
}

bool Playlist::GetPlaylistStatus()
{
    return !isHidden();
}

int Playlist::GetCurrentIndex()
{
    return m_nCurrentPlayListIndex;
}

std::string Playlist::GetCurrentUrl()
{
    std::string url;
    if (m_listWidget->count() > 0) {
        QListWidgetItem *item = m_listWidget->item(m_nCurrentPlayListIndex);
        if (item) {
            url = item->data(Qt::UserRole).toString().toStdString();
        }
    }
    return url;
}

std::string Playlist::GetPrevUrlAndSelect()
{
    std::string url;
    if (m_listWidget->count() > 0) {
        m_nCurrentPlayListIndex -= 1;
        if (m_nCurrentPlayListIndex < 0) {
            m_nCurrentPlayListIndex = m_listWidget->count() - 1;
        }
        QListWidgetItem *item = m_listWidget->item(m_nCurrentPlayListIndex);
        if (item) {
            url = item->data(Qt::UserRole).toString().toStdString();
        }
        m_listWidget->setCurrentRow(m_nCurrentPlayListIndex);
    }
    return url;
}

std::string Playlist::GetNextUrlAndSelect()
{
    std::string url;
    if (m_listWidget->count() > 0) {
        m_nCurrentPlayListIndex += 1;
        if (m_nCurrentPlayListIndex >= m_listWidget->count()) {
            m_nCurrentPlayListIndex = 0;
        }
        QListWidgetItem *item = m_listWidget->item(m_nCurrentPlayListIndex);
        if (item) {
            url = item->data(Qt::UserRole).toString().toStdString();
        }
        m_listWidget->setCurrentRow(m_nCurrentPlayListIndex);
    }
    return url;
}

void Playlist::AddNetworkUrl(QString network_url)
{
    OnAddFile(network_url);
}

void Playlist::OnRequestPlayCurrentFile()
{
    if (m_listWidget->count() > 0) {
        QListWidgetItem *item = m_listWidget->item(m_nCurrentPlayListIndex);
        if (item) {
            on_List_itemDoubleClicked(item);
        }
        m_listWidget->setCurrentRow(m_nCurrentPlayListIndex);
    }
}

void Playlist::OnAddFile(QString strFileName)
{
    if (!IsSupportMovie(strFileName)) {
        return;
    }
    QFileInfo fileInfo(strFileName);
    QList<QListWidgetItem *> listItem = m_listWidget->findItems(fileInfo.fileName(), Qt::MatchExactly);
    QListWidgetItem *pItem = nullptr;
    if (listItem.isEmpty()) {
        pItem = new QListWidgetItem(m_listWidget);
        pItem->setData(Qt::UserRole, QVariant(fileInfo.filePath()));
        pItem->setText(fileInfo.fileName());
        pItem->setToolTip(fileInfo.filePath());
        m_listWidget->addItem(pItem);
    } else {
        pItem = listItem.at(0);
    }
    m_nCurrentPlayListIndex = m_listWidget->row(pItem);
    m_listWidget->setCurrentRow(m_nCurrentPlayListIndex);
}

void Playlist::OnAddFileAndPlay(QString strFileName)
{
    if (!IsSupportMovie(strFileName)) {
        return;
    }
    QFileInfo fileInfo(strFileName);
    QList<QListWidgetItem *> listItem = m_listWidget->findItems(fileInfo.fileName(), Qt::MatchExactly);
    QListWidgetItem *pItem = nullptr;
    if (listItem.isEmpty()) {
        pItem = new QListWidgetItem(m_listWidget);
        pItem->setData(Qt::UserRole, QVariant(fileInfo.filePath()));
        pItem->setText(fileInfo.fileName());
        pItem->setToolTip(fileInfo.filePath());
        m_listWidget->addItem(pItem);
    } else {
        pItem = listItem.at(0);
    }
    on_List_itemDoubleClicked(pItem);
}

void Playlist::OnBackwardPlay()
{
    if (m_nCurrentPlayListIndex == 0) {
        m_nCurrentPlayListIndex = m_listWidget->count() - 1;
    } else {
        m_nCurrentPlayListIndex--;
    }
    QListWidgetItem *item = m_listWidget->item(m_nCurrentPlayListIndex);
    if (item) {
        on_List_itemDoubleClicked(item);
    }
    m_listWidget->setCurrentRow(m_nCurrentPlayListIndex);
}

void Playlist::OnForwardPlay()
{
    if (m_nCurrentPlayListIndex == m_listWidget->count() - 1) {
        m_nCurrentPlayListIndex = 0;
    } else {
        m_nCurrentPlayListIndex++;
    }
    QListWidgetItem *item = m_listWidget->item(m_nCurrentPlayListIndex);
    if (item) {
        on_List_itemDoubleClicked(item);
    }
    m_listWidget->setCurrentRow(m_nCurrentPlayListIndex);
}

void Playlist::dropEvent(QDropEvent *event)
{
    QList<QUrl> urls = event->mimeData()->urls();
    if (urls.isEmpty()) {
        return;
    }
    for (const QUrl &url : urls) {
        QString strFileName = url.toLocalFile();
        OnAddFile(strFileName);
    }
}

void Playlist::dragEnterEvent(QDragEnterEvent *event)
{
    event->acceptProposedAction();
}

void Playlist::on_List_itemSelectionChanged()
{
    m_nCurrentPlayListIndex = m_listWidget->currentIndex().row();
}

QListWidget* Playlist::listWidget() const
{
    return m_listWidget;
}