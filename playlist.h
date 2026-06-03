#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <QWidget>
#include <QListWidgetItem>
#include <QDropEvent>
#include <QDragEnterEvent>
#include <QMimeData>

class QListWidget;
class QPushButton;
class QLabel;

class Playlist : public QWidget
{
    Q_OBJECT

public:
    explicit Playlist(QWidget *parent = 0);
    ~Playlist();

    bool Init();

    bool GetPlaylistStatus();
    int GetCurrentIndex();
    std::string GetCurrentUrl();
    std::string GetPrevUrlAndSelect();
    std::string GetNextUrlAndSelect();

    void AddNetworkUrl(QString network_url);
    void OnAddFile(QString strFileName);
    void OnAddFileAndPlay(QString strFileName);

    void OnBackwardPlay();
    void OnForwardPlay();
    void OnRequestPlayCurrentFile();

    QSize sizeHint() const override
    {
        return QSize(150, 900);
    }

    QListWidget* listWidget() const;

protected:
    void dropEvent(QDropEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;

signals:
    void SigUpdateUi();
    void SigPlay(std::string url);

private:
    void initUI();
    void initConnections();
    void initStyle();

    void on_List_itemDoubleClicked(QListWidgetItem *item);
    void on_List_itemSelectionChanged();

    // 文件过滤
    bool IsSupportMovie(const QString &strFileName);

private:
    QListWidget *m_listWidget;      // 播放列表
    QLabel *m_titleLabel;           // "播放列表"标题
    QPushButton *m_addBtn;          // 添加按钮
    QPushButton *m_delBtn;          // 删除按钮
    QPushButton *m_clearBtn;        // 清空按钮

    int m_nCurrentPlayListIndex = 0;
};

#endif // PLAYLIST_H