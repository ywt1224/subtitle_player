#include "urldialog.h"
#include <QLineEdit>
#include <QLabel>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <QHBoxLayout>

UrlDialog::UrlDialog(QWidget *parent) :
    QDialog(parent),
    m_urlLineEdit(nullptr),
    m_label(nullptr),
    m_buttonBox(nullptr)
{
    initUI();
    initConnections();
}

UrlDialog::~UrlDialog()
{
}

void UrlDialog::initUI()
{
    // 对应原 .ui: <widget class="QDialog" name="UrlDialog">
    // geometry: 0,0,653,157
    resize(653, 157);
    setWindowTitle(QStringLiteral("Dialog"));

    // 创建控件
    m_urlLineEdit = new QLineEdit(this);
    m_urlLineEdit->setObjectName(QStringLiteral("urlLineEdit"));
    // 对应原 .ui: x=30, y=50, width=591, height=31
    m_urlLineEdit->setGeometry(30, 50, 591, 31);

    m_label = new QLabel(this);
    m_label->setObjectName(QStringLiteral("label"));
    // 对应原 .ui: x=40, y=20, width=231, height=16
    m_label->setGeometry(40, 20, 231, 16);
    m_label->setText(QStringLiteral("输入网络地址,比如http/rtmp"));

    m_buttonBox = new QDialogButtonBox(this);
    m_buttonBox->setObjectName(QStringLiteral("buttonBox"));
    // 对应原 .ui: x=220, y=100, width=301, height=32
    m_buttonBox->setGeometry(220, 100, 301, 32);
    m_buttonBox->setOrientation(Qt::Horizontal);
    m_buttonBox->setStandardButtons(QDialogButtonBox::Cancel | QDialogButtonBox::Ok);
}

void UrlDialog::initConnections()
{
    // 对应原 .ui 中的 <connections>
    // buttonBox accepted() -> UrlDialog accept()
    // buttonBox rejected() -> UrlDialog reject()
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

QString UrlDialog::GetUrl() const
{
    return m_urlLineEdit->text();
}