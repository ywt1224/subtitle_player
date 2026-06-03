#ifndef CONTROLBAR_H
#define CONTROLBAR_H

#include <QWidget>

QT_BEGIN_NAMESPACE
class QPushButton;
class QLabel;
class QLineEdit;
class QComboBox;
QT_END_NAMESPACE

class CustomSlider; // 前向声明，使用你原有的 CustomSlider

class ControlBar : public QWidget
{
    Q_OBJECT
public:
    explicit ControlBar(QWidget *parent = nullptr);

    CustomSlider* playSlider() const;
    CustomSlider* volumeSlider() const;

    QPushButton* playOrPauseBtn() const;
    QPushButton* stopBtn() const;
    QPushButton* backFastBtn() const;
    QPushButton* forwardFastBtn() const;
    QPushButton* prevBtn() const;
    QPushButton* nextBtn() const;

    QLabel* curPositionLabel() const;
    QLabel* totalDurationLabel() const;

    QPushButton* speedBtn() const;
    QPushButton* screenBtn() const;
    QPushButton* displayRatioBtn() const;
    QPushButton* listBtn() const;
    QPushButton* settingBtn() const;

    QLineEdit* urlEdit() const;
    QLineEdit* audioBufEdit() const;
    QLineEdit* videoBufEdit() const;

    QComboBox* bufDurationBox() const;
    QComboBox* jitterBufBox() const;

signals:
    void playOrPauseClicked();
    void stopClicked();
    void backFastClicked();
    void forwardFastClicked();
    void prevClicked();
    void nextClicked();
    void speedClicked();
    void screenClicked();
    void displayRatioClicked();
    void listClicked();
    void settingClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void initUI();
    void initConnections();
    void initStyle();

    CustomSlider *m_playSlider;
    CustomSlider *m_volumeSlider;

    QPushButton *m_playOrPauseBtn;
    QPushButton *m_stopBtn;
    QPushButton *m_backFastBtn;
    QPushButton *m_forwardFastBtn;
    QPushButton *m_prevBtn;
    QPushButton *m_nextBtn;

    QLabel *m_curPosition;
    QLabel *m_labelSeparator;
    QLabel *m_totalDuration;

    QPushButton *m_speedBtn;
    QPushButton *m_screenBtn;
    QPushButton *m_displayRatioBtn;
    QPushButton *m_settingBtn;
    QPushButton *m_listBtn;

    QLabel *m_urlLabel;
    QLineEdit *m_urlEdit;

    QLabel *m_audioBufLabel;
    QLineEdit *m_audioBufEdit;
    QLabel *m_bufDurationLabel;
    QComboBox *m_bufDurationBox;

    QLabel *m_videoBufLabel;
    QLineEdit *m_videoBufEdit;
    QLabel *m_jitterBufLabel;
    QComboBox *m_jitterBufBox;
};

#endif // CONTROLBAR_H