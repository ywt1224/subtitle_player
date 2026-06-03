#ifndef URLDIALOG_H
#define URLDIALOG_H

#include <QDialog>

class QLineEdit;
class QLabel;
class QDialogButtonBox;

class UrlDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UrlDialog(QWidget *parent = 0);
    ~UrlDialog();

    QString GetUrl() const;

private:
    void initUI();
    void initConnections();

    QLineEdit *m_urlLineEdit;           // 对应原 ui->urlLineEdit
    QLabel *m_label;                    // 对应原 ui->label
    QDialogButtonBox *m_buttonBox;      // 对应原 ui->buttonBox
};

#endif // URLDIALOG_H