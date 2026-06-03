#include <QContextMenuEvent>
#include <QFileDialog>
#include <QDebug>
#include <QLoggingCategory>
#include "medialist.h"
#include "urldialog.h"

#pragma execution_character_set("utf-8")

// 定义日志分类，对应原 easylogging 的级别
Q_LOGGING_CATEGORY(mediaListInfo, "MediaList.info")
Q_LOGGING_CATEGORY(mediaListWarning, "MediaList.warning")
Q_LOGGING_CATEGORY(mediaListError, "MediaList.error")

MediaList::MediaList(QWidget *parent)
    : QListWidget(parent),
    menu_(this),
    m_stActAddFile(this),
    m_stActAddUrl(this),
    m_stActRemove(this),
    m_stActClearList(this)
{
}

MediaList::~MediaList()
{
}

bool MediaList::Init()
{
    m_stActAddFile.setText("添加文件");
    menu_.addAction(&m_stActAddFile);
    m_stActAddUrl.setText("添加地址");
    menu_.addAction(&m_stActAddUrl);
    m_stActRemove.setText("移除");
    menu_.addAction(&m_stActRemove);
    m_stActClearList.setText("清空列表");
    menu_.addAction(&m_stActClearList);
    connect(&m_stActAddFile, &QAction::triggered, this, &MediaList::AddFile);
    connect(&m_stActAddUrl, &QAction::triggered, this, &MediaList::AddUrl);
    connect(&m_stActRemove, &QAction::triggered, this, &MediaList::RemoveFile);
    connect(&m_stActClearList, &QAction::triggered, this, &QListWidget::clear);
    return true;
}

void MediaList::contextMenuEvent(QContextMenuEvent* event)
{
    menu_.exec(event->globalPos());
}

void MediaList::AddFile()
{
    QStringList listFileName = QFileDialog::getOpenFileNames(this, "打开文件", QDir::homePath(),
                                                             "视频文件(*.ts *.mkv *.rmvb *.mp4 *.avi *.flv *.wmv *.3gp *.wav *.mp3 *.aac *.lcef)");
    for (QString strFileName : listFileName) {
        emit SigAddFile(strFileName);
    }
}

void MediaList::AddUrl()
{
    UrlDialog urlDialog(this);
    int nResult = urlDialog.exec();
    if(nResult == QDialog::Accepted) {
        QString url = urlDialog.GetUrl();
        qCInfo(mediaListInfo) << "Add url ok, url:" << url;
        if(!url.isEmpty()) {
            qCInfo(mediaListInfo) << "SigAddFile url:" << url;
            emit SigAddFile(url);
        } else {
            qCCritical(mediaListError) << "Add url no";
        }
    } else {
        qCWarning(mediaListWarning) << "Add url Rejected";
    }
}

void MediaList::RemoveFile()
{
    takeItem(currentRow());
}