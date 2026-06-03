#ifndef HOMEWINDOW_H
#define HOMEWINDOW_H

#include <QMainWindow>

class DisplayWind;
class Playlist;
class ControlBar;
class QAction;

class HomeWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit HomeWindow(QWidget *parent = nullptr);
    ~HomeWindow();

private:
    void initUI();
    void initMenuBar();
    void initConnections();

    DisplayWind *m_display = nullptr;
    Playlist    *m_playlist = nullptr;
    ControlBar  *m_ctrlBar = nullptr;

    QAction *m_openFileAction = nullptr;
    QAction *m_openUrlAction = nullptr;

    bool m_isShowPlaylist = true;

    // 写死的尺寸常量（与原 .ui 一致）
    // 改用 static const（C++98 兼容）
    static const int WINDOW_W = 1040;
    static const int WINDOW_H = 645;
    static const int DISPLAY_W = 800;
    static const int DISPLAY_H = 520;
    static const int PLAYLIST_W = 240;
    static const int PLAYLIST_H = 520;
    static const int CTRLBAR_H = 95;
    static const int MENUBAR_H = 23;
};

#endif // HOMEWINDOW_H