#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    photoPath = "";
    setupUI();
    setupStyles();
    setWindowTitle("Регистрация");
    resize(750, 520);
    setMinimumSize(700, 480);
}

MainWindow::~MainWindow() {}

//интерфейс
void MainWindow::setupUI() {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QHBoxLayout *topLayout = new QHBoxLayout();
    QVBoxLayout *photoBox = new QVBoxLayout();

    photoLabel = new QLabel();
    photoLabel->setFixedSize(160, 160);
    photoLabel->setStyleSheet("QLabel { background-color: #ffffff; border: 2px solid #808080; color: #000000; font-size: 14pt; }");
    photoLabel->setAlignment(Qt::AlignCenter);
    photoLabel->setText("Фото");

    QPushButton *loadBtn = new QPushButton("Загрузить");
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::onLoadPhotoClicked);

    photoBox->addWidget(photoLabel);
    photoBox->addWidget(loadBtn);
    photoBox->addStretch();
    topLayout->addLayout(photoBox);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(10);

    nameEdit = new LineEditDoubleClick();
    surnameEdit = new LineEditDoubleClick();
    nicknameEdit = new LineEditDoubleClick();
    idKeyEdit = new LineEditDoubleClick();
    emailEdit = new LineEditDoubleClick();
    passwordEdit = new LineEditDoubleClick();

    QList<LineEditDoubleClick*> edits = {nameEdit, surnameEdit, nicknameEdit, idKeyEdit, emailEdit, passwordEdit};
    for (LineEditDoubleClick *edit : edits) {
        connect(edit, &LineEditDoubleClick::doubleClicked, this, &MainWindow::onFieldDoubleClicked);
        connect(edit, &QLineEdit::textChanged, this, &MainWindow::onTextChanged);
    }

    formLayout->addRow("Имя:", nameEdit);
    formLayout->addRow("Фамилия:", surnameEdit);
    formLayout->addRow("Никнейм:", nicknameEdit);
    formLayout->addRow("ID-Key:", idKeyEdit);
    formLayout->addRow("Почта:", emailEdit);
    formLayout->addRow("Пароль:", passwordEdit);

    topLayout->addLayout(formLayout);
    topLayout->addStretch();
    mainLayout->addLayout(topLayout);

    QGroupBox *serverGroup = new QGroupBox("Сервера:");
    QHBoxLayout *serverLayout = new QHBoxLayout();
    europeCheck = new QCheckBox("Европа");
    asiaCheck = new QCheckBox("Азия");
    americaCheck = new QCheckBox("Америка");
    serverLayout->addWidget(europeCheck);
    serverLayout->addWidget(asiaCheck);
    serverLayout->addWidget(americaCheck);
    serverGroup->setLayout(serverLayout);
    mainLayout->addWidget(serverGroup);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *regBtn = new QPushButton("Регистрация");
    regBtn->setFixedSize(180, 45);
    connect(regBtn, &QPushButton::clicked, this, &MainWindow::onRegisterClicked);
    btnLayout->addStretch();
    btnLayout->addWidget(regBtn);
    btnLayout->addStretch();
    mainLayout->addLayout(btnLayout);
    mainLayout->addStretch();
}

//цвета
void MainWindow::setupStyles() {
    setStyleSheet(
        "QMainWindow { background-color: #121212; } "
        "QWidget { background-color: #1e1e1e; color: #ffffff; font-family: 'Segoe UI', Arial; font-size: 12pt; } "
        "QLabel { color: #ffffff; font-weight: bold; } "
        "QLineEdit { background-color: #ffffff; color: #000000; border: 2px solid #888888; border-radius: 6px; padding: 6px; } "
        "QLineEdit:focus { border: 2px solid #000000; background-color: #f5f5f5; } "
        "QPushButton { background-color: #000000; color: #ffffff; border: 2px solid #ffffff; border-radius: 8px; padding: 8px 16px; font-weight: bold; } "
        "QPushButton:hover { background-color: #333333; border-color: #cccccc; } "
        "QPushButton:pressed { background-color: #ffffff; color: #000000; } "
        "QGroupBox { border: 2px solid #888888; border-radius: 6px; margin-top: 12px; padding-top: 10px; font-weight: bold; } "
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; color: #ffffff; } "
        "QCheckBox { spacing: 8px; color: #ffffff; } "
        "QCheckBox::indicator { width: 18px; height: 18px; border: 2px solid #888888; border-radius: 4px; background: #ffffff; } "
        "QCheckBox::indicator:checked { background: #000000; border: 2px solid #ffffff; } "
        "QMessageBox { background-color: #1e1e1e; color: #ffffff; } "
        "QMessageBox QPushButton { min-width: 70px; } "
        );
}

// Валидация
bool MainWindow::validateFields() {
    QRegularExpression nameRe("^[A-Za-zА-Яа-яЁё\\s]{2,50}$");
    QRegularExpression nickRe("^[A-Za-z0-9_]{3,20}$");
    QRegularExpression idRe("^[A-Za-z]\\d{3}-\\d{2}[A-Za-z]-[A-Za-z]$");
    QRegularExpression emailRe("^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$");
    QRegularExpression passRe("^[A-Za-z0-9@#$%^&+=!]{6,}$");

    QString name = nameEdit->text().trimmed();
    QString surname = surnameEdit->text().trimmed();
    QString nickname = nicknameEdit->text().trimmed();
    QString idKey = idKeyEdit->text().trimmed();
    QString email = emailEdit->text().trimmed();
    QString password = passwordEdit->text().trimmed();

    if (!nameRe.match(name).hasMatch()) { QMessageBox::warning(this, "Ошибка", "Имя: только буквы, 2-50 символов"); return false; }
    if (!nameRe.match(surname).hasMatch()) { QMessageBox::warning(this, "Ошибка", "Фамилия: только буквы, 2-50 символов"); return false; }
    if (!nickRe.match(nickname).hasMatch()) { QMessageBox::warning(this, "Ошибка", "Никнейм: латиница, цифры, _, 3-20 символов"); return false; }

    if (!idRe.match(idKey).hasMatch()) {
        QString msg = "ID-Key неверен!\n\nФормат: A111-11A-A\n";
        msg += "Вы ввели: '" + idKey + "'\nДлина: " + QString::number(idKey.length());
        QMessageBox::warning(this, "Ошибка", msg);
        return false;
    }

    if (!emailRe.match(email).hasMatch()) { QMessageBox::warning(this, "Ошибка", "Почта: пример user@mail.com"); return false; }
    if (!passRe.match(password).hasMatch()) { QMessageBox::warning(this, "Ошибка", "Пароль: мин. 6 символов"); return false; }

    return true;
}

//Логин
bool MainWindow::isLoginBusy(const QString &nickname) {
    QString desktop = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    return QDir(desktop + "/Accounts/" + nickname).exists();
}

//Хеширование(SHA-256)
QString MainWindow::encryptPassword(const QString &password) {
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    return QString(hash.toHex());
}

//папка
void MainWindow::createAccountFolder(const QString &nickname) {
    QString desktop = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString dirPath = desktop + "/Accounts/" + nickname;
    QDir().mkpath(dirPath);

    QJsonObject json;
    json["Имя"] = nameEdit->text().trimmed();
    json["Фамилия"] = surnameEdit->text().trimmed();
    json["Никнейм"] = nicknameEdit->text().trimmed();
    json["ID-Key"] = idKeyEdit->text().trimmed();
    json["Почта"] = emailEdit->text().trimmed();

    QFile jsonFile(dirPath + "/data.json");
    if (jsonFile.open(QIODevice::WriteOnly)) {
        jsonFile.write(QJsonDocument(json).toJson());
        jsonFile.close();
    }

    QString encrypted = encryptPassword(passwordEdit->text());
    QFile txtFile(dirPath + "/credentials.txt");
    if (txtFile.open(QIODevice::WriteOnly)) {
        QTextStream out(&txtFile);
        out << emailEdit->text().trimmed() << "/" << encrypted;
        txtFile.close();
    }

    QString ext = photoPath.isEmpty() ? "png" : QFileInfo(photoPath).suffix();
    QString photoDest = dirPath + "/photo." + ext;
    if (!photoPath.isEmpty() && QFile::exists(photoPath)) {
        QFile::copy(photoPath, photoDest);
    } else {
        QPixmap placeholder(150, 150);
        placeholder.fill(Qt::white);
        placeholder.save(photoDest, ext.toUtf8().constData());
    }
}

void MainWindow::onLoadPhotoClicked() {
    QString path = QFileDialog::getOpenFileName(this, "Выберите фото", "", "Images (*.png *.jpg *.jpeg *.bmp)");
    if (!path.isEmpty()) {
        photoPath = path;
        photoLabel->setPixmap(QPixmap(path).scaled(160, 160, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

void MainWindow::onRegisterClicked() {
    if (!validateFields()) return;
    QString nick = nicknameEdit->text().trimmed();
    if (isLoginBusy(nick)) { QMessageBox::warning(this, "Ошибка", "Логин занят!"); return; }
    if (!europeCheck->isChecked() && !asiaCheck->isChecked() && !americaCheck->isChecked()) {
        QMessageBox::warning(this, "Ошибка", "Выберите сервер!"); return;
    }
    createAccountFolder(nick);
    QMessageBox::information(this, "Успех", "Готово! Папка: Accounts/" + nick);
    nameEdit->clear(); surnameEdit->clear(); nicknameEdit->clear();
    idKeyEdit->clear(); emailEdit->clear(); passwordEdit->clear();
    photoLabel->clear(); photoLabel->setText("Фото"); photoPath = "";
    europeCheck->setChecked(false); asiaCheck->setChecked(false); americaCheck->setChecked(false);
}

//Двойной клик
void MainWindow::onFieldDoubleClicked() {
    LineEditDoubleClick *edit = qobject_cast<LineEditDoubleClick*>(sender());
    if (edit) edit->clear();
}

void MainWindow::onTextChanged() {
    QLineEdit *edit = qobject_cast<QLineEdit*>(sender());
    if (edit) {
        edit->setStyleSheet(edit->text().isEmpty() ?
                                "QLineEdit { background-color: #ffffff; color: #000000; border: 2px solid #888888; border-radius: 6px; padding: 6px; }" :
                                "QLineEdit { background-color: #f0f0f0; color: #000000; border: 2px solid #000000; border-radius: 6px; padding: 6px; }");
    }
}
