#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QCryptographicHash>
#include <QPixmap>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QStandardPaths>
#include <QTextStream>
#include <QFileInfo>
#include <QEvent>
#include <QMouseEvent>
#include <QDebug>

class LineEditDoubleClick : public QLineEdit {
    Q_OBJECT
public:
    explicit LineEditDoubleClick(QWidget *parent = nullptr) : QLineEdit(parent) {}
signals:
    void doubleClicked();
protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override {
        QLineEdit::mouseDoubleClickEvent(event);
        emit doubleClicked();
    }
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void onLoadPhotoClicked();
    void onRegisterClicked();
    void onFieldDoubleClicked();
    void onTextChanged();
private:
    QLabel *photoLabel;
    QString photoPath;
    LineEditDoubleClick *nameEdit;
    LineEditDoubleClick *surnameEdit;
    LineEditDoubleClick *nicknameEdit;
    LineEditDoubleClick *idKeyEdit;
    LineEditDoubleClick *emailEdit;
    LineEditDoubleClick *passwordEdit;
    QCheckBox *europeCheck;
    QCheckBox *asiaCheck;
    QCheckBox *americaCheck;
    void setupUI();
    void setupStyles();
    bool validateFields();
    bool isLoginBusy(const QString &nickname);
    QString encryptPassword(const QString &password);
    void createAccountFolder(const QString &nickname);
};

#endif
