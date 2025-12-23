#include "rbac_app.h"
#include <QHeaderView>
#include <QDebug>
#include <QRandomGenerator>

// Конструктор
RBACWindow::RBACWindow(QWidget *parent) 
    : QMainWindow(parent), currentUser(nullptr) {
    
    // Инициализация данных
    initializeUsers();
    initializePermissions();
    
    // Настройка интерфейса
    setupUI();
    
    // Инициализируем тестовые данные
    for (int i = 1; i <= 5; ++i) {
        std::map<QString, QString> record;
        record["id"] = QString::number(i);
        record["name"] = QString("Тестовый объект %1").arg(i);
        record["owner"] = (i % 2 == 0) ? "admin" : "user";
        record["data"] = QString("Содержимое объекта %1").arg(i);
        appData.push_back(record);
    }
}

// Деструктор
RBACWindow::~RBACWindow() {
    if (currentUser) delete currentUser;
}

// Хэширование пароля
QByteArray RBACWindow::hashPassword(const QString &password) {
    return QCryptographicHash::hash(
        password.toUtf8(), 
        QCryptographicHash::Sha256
    ).toHex();
}

// Инициализация пользователей
void RBACWindow::initializeUsers() {
    // Администратор
    User admin;
    admin.username = "admin";
    admin.passwordHash = hashPassword("admin123");
    admin.role = "admin";
    admin.fullName = "Администратор Системы";
    admin.department = "ИТ";
    users["admin"] = admin;
    
    // Пользователь
    User user;
    user.username = "user";
    user.passwordHash = hashPassword("user123");
    user.role = "user";
    user.fullName = "Обычный Пользователь";
    user.department = "Продажи";
    users["user"] = user;
    
    // Гость
    User guest;
    guest.username = "guest";
    guest.passwordHash = hashPassword("");
    guest.role = "guest";
    guest.fullName = "Гостевой Аккаунт";
    guest.department = "Общий";
    users["guest"] = guest;
}

// Инициализация прав
void RBACWindow::initializePermissions() {
    rolePermissions["admin"] = {"create", "read", "update", "delete", "register"};
    rolePermissions["user"] = {"read", "update"};
    rolePermissions["guest"] = {"read"};
}

// Настройка интерфейса
void RBACWindow::setupUI() {
    setWindowTitle("RBAC Система Управления Доступом");
    setMinimumSize(800, 600);
    
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    mainLayout = new QVBoxLayout(centralWidget);
    
    // Панель логина
    loginGroup = new QGroupBox("Аутентификация", centralWidget);
    QHBoxLayout *loginLayout = new QHBoxLayout(loginGroup);
    
    loginLayout->addWidget(new QLabel("Имя пользователя:"));
    usernameEdit = new QLineEdit();
    usernameEdit->setPlaceholderText("Введите имя пользователя");
    loginLayout->addWidget(usernameEdit);
    
    loginLayout->addWidget(new QLabel("Пароль:"));
    passwordEdit = new QLineEdit();
    passwordEdit->setPlaceholderText("Введите пароль");
    passwordEdit->setEchoMode(QLineEdit::Password);
    loginLayout->addWidget(passwordEdit);
    
    loginButton = new QPushButton("Войти");
    loginLayout->addWidget(loginButton);
    
    registerButton = new QPushButton("Регистрация");
    registerButton->setEnabled(false); // По умолчанию отключена
    loginLayout->addWidget(registerButton);
    
    mainLayout->addWidget(loginGroup);
    
    // Панель информации о пользователе
    userInfoGroup = new QGroupBox("Информация о пользователе", centralWidget);
    QHBoxLayout *userInfoLayout = new QHBoxLayout(userInfoGroup);
    
    userInfoLabel = new QLabel("Не авторизован");
    userInfoLayout->addWidget(userInfoLabel);
    userInfoLayout->addStretch();
    
    logoutButton = new QPushButton("Выйти");
    logoutButton->setEnabled(false);
    userInfoLayout->addWidget(logoutButton);
    
    mainLayout->addWidget(userInfoGroup);
    
    // Панель действий
    actionsGroup = new QGroupBox("Доступные действия", centralWidget);
    QHBoxLayout *actionsLayout = new QHBoxLayout(actionsGroup);
    
    createButton = new QPushButton("Создать");
    readButton = new QPushButton("Просмотреть");
    updateButton = new QPushButton("Изменить");
    deleteButton = new QPushButton("Удалить");
    
    actionsLayout->addWidget(createButton);
    actionsLayout->addWidget(readButton);
    actionsLayout->addWidget(updateButton);
    actionsLayout->addWidget(deleteButton);
    
    // Отключаем все кнопки действий до входа
    createButton->setEnabled(false);
    readButton->setEnabled(false);
    updateButton->setEnabled(false);
    deleteButton->setEnabled(false);
    
    mainLayout->addWidget(actionsGroup);
    
    // Панель данных
    dataGroup = new QGroupBox("Данные системы", centralWidget);
    QVBoxLayout *dataLayout = new QVBoxLayout(dataGroup);
    
    dataTable = new QTableWidget();
    dataTable->setColumnCount(4);
    dataTable->setHorizontalHeaderLabels(
        QStringList() << "ID" << "Название" << "Владелец" << "Содержимое"
    );
    dataTable->horizontalHeader()->setStretchLastSection(true);
    dataLayout->addWidget(dataTable);
    
    mainLayout->addWidget(dataGroup);
    
    // Подключение сигналов
    connect(loginButton, &QPushButton::clicked, this, &RBACWindow::onLoginClicked);
    connect(logoutButton, &QPushButton::clicked, this, &RBACWindow::onLogoutClicked);
    connect(registerButton, &QPushButton::clicked, this, &RBACWindow::onRegisterClicked);
    connect(createButton, &QPushButton::clicked, this, &RBACWindow::onCreateClicked);
    connect(readButton, &QPushButton::clicked, this, &RBACWindow::onReadClicked);
    connect(updateButton, &QPushButton::clicked, this, &RBACWindow::onUpdateClicked);
    connect(deleteButton, &QPushButton::clicked, this, &RBACWindow::onDeleteClicked);
}

// Аутентификация
bool RBACWindow::authenticate(const QString &username, const QString &password) {
    auto it = users.find(username);
    if (it != users.end()) {
        QByteArray inputHash = hashPassword(password);
        if (it->second.passwordHash == inputHash) {
            currentUser = new User(it->second);
            return true;
        }
    }
    return false;
}

// Авторизация
bool RBACWindow::authorize(const QString &action) {
    if (!currentUser) return false;
    
    auto it = rolePermissions.find(currentUser->role);
    if (it == rolePermissions.end()) return false;
    
    for (const auto &perm : it->second) {
        if (perm == action) return true;
    }
    return false;
}

// Обновление кнопок действий
void RBACWindow::updateActionButtons() {
    if (!currentUser) {
        createButton->setEnabled(false);
        readButton->setEnabled(false);
        updateButton->setEnabled(false);
        deleteButton->setEnabled(false);
        registerButton->setEnabled(false);
        return;
    }
    
    createButton->setEnabled(authorize("create"));
    readButton->setEnabled(authorize("read"));
    updateButton->setEnabled(authorize("update"));
    deleteButton->setEnabled(authorize("delete"));
    registerButton->setEnabled(authorize("register"));
    
    // Обновляем данные в таблице
    onReadClicked();
}

// Показать информацию о пользователе
void RBACWindow::showUserInfo() {
    if (currentUser) {
        QString info = QString("Пользователь: %1 | Роль: %2 | Отдел: %3")
            .arg(currentUser->fullName)
            .arg(currentUser->role)
            .arg(currentUser->department);
        userInfoLabel->setText(info);
        logoutButton->setEnabled(true);
    }
}

// Очистить информацию о пользователе
void RBACWindow::clearUserInfo() {
    userInfoLabel->setText("Не авторизован");
    logoutButton->setEnabled(false);
    dataTable->clearContents();
    dataTable->setRowCount(0);
}

// Слоты

void RBACWindow::onLoginClicked() {
    QString username = usernameEdit->text().trimmed();
    QString password = passwordEdit->text();
    
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
        return;
    }
    
    if (authenticate(username, password)) {
        QMessageBox::information(this, "Успех", 
            QString("Добро пожаловать, %1!").arg(currentUser->fullName));
        
        usernameEdit->clear();
        passwordEdit->clear();
        
        showUserInfo();
        updateActionButtons();
    } else {
        QMessageBox::critical(this, "Ошибка", 
            "Неверное имя пользователя или пароль!");
    }
}

void RBACWindow::onLogoutClicked() {
    if (currentUser) {
        delete currentUser;
        currentUser = nullptr;
    }
    
    clearUserInfo();
    updateActionButtons();
    QMessageBox::information(this, "Выход", "Вы вышли из системы.");
}

void RBACWindow::onRegisterClicked() {
    if (!authorize("register")) {
        QMessageBox::warning(this, "Отказано в доступе", 
            "У вас нет прав на регистрацию новых пользователей!");
        return;
    }
    
    bool ok;
    QString newUsername = QInputDialog::getText(this, "Регистрация",
        "Введите имя нового пользователя:", QLineEdit::Normal, "", &ok);
    
    if (!ok || newUsername.isEmpty()) return;
    
    if (users.find(newUsername) != users.end()) {
        QMessageBox::warning(this, "Ошибка", "Пользователь уже существует!");
        return;
    }
    
    QString newPassword = QInputDialog::getText(this, "Регистрация",
        "Введите пароль:", QLineEdit::Password, "", &ok);
    
    if (!ok || newPassword.isEmpty()) return;
    
    QString role = QInputDialog::getItem(this, "Регистрация",
        "Выберите роль:", QStringList() << "user" << "guest", 0, false, &ok);
    
    if (!ok) return;
    
    // Создаем нового пользователя
    User newUser;
    newUser.username = newUsername;
    newUser.passwordHash = hashPassword(newPassword);
    newUser.role = role;
    newUser.fullName = newUsername;
    newUser.department = "Новый отдел";
    
    users[newUsername] = newUser;
    
    QMessageBox::information(this, "Успех", 
        QString("Пользователь %1 успешно зарегистрирован с ролью '%2'")
        .arg(newUsername).arg(role));
}

void RBACWindow::onCreateClicked() {
    if (!authorize("create")) {
        QMessageBox::warning(this, "Отказано в доступе", 
            "У вас нет прав на создание записей!");
        return;
    }
    
    bool ok;
    QString name = QInputDialog::getText(this, "Создание записи",
        "Введите название:", QLineEdit::Normal, "", &ok);
    
    if (!ok || name.isEmpty()) return;
    
    QString data = QInputDialog::getText(this, "Создание записи",
        "Введите содержимое:", QLineEdit::Normal, "", &ok);
    
    if (!ok) return;
    
    // Создаем новую запись
    std::map<QString, QString> newRecord;
    newRecord["id"] = QString::number(appData.size() + 1);
    newRecord["name"] = name;
    newRecord["owner"] = currentUser->username;
    newRecord["data"] = data;
    
    appData.push_back(newRecord);
    
    QMessageBox::information(this, "Успех", "Запись успешно создана!");
    onReadClicked();
}

void RBACWindow::onReadClicked() {
    if (!authorize("read")) {
        QMessageBox::warning(this, "Отказано в доступе", 
            "У вас нет прав на просмотр записей!");
        return;
    }
    
    dataTable->setRowCount(0);
    
    int row = 0;
    for (const auto &record : appData) {
        // Для гостей и пользователей показываем только свои записи или все для админа
        if (currentUser->role != "admin" && record.at("owner") != currentUser->username) {
            continue;
        }
        
        dataTable->insertRow(row);
        dataTable->setItem(row, 0, new QTableWidgetItem(record.at("id")));
        dataTable->setItem(row, 1, new QTableWidgetItem(record.at("name")));
        dataTable->setItem(row, 2, new QTableWidgetItem(record.at("owner")));
        dataTable->setItem(row, 3, new QTableWidgetItem(record.at("data")));
        row++;
    }
    
    dataTable->resizeColumnsToContents();
}

void RBACWindow::onUpdateClicked() {
    if (!authorize("update")) {
        QMessageBox::warning(this, "Отказано в доступе", 
            "У вас нет прав на изменение записей!");
        return;
    }
    
    int row = dataTable->currentRow();
    if (row < 0 || row >= dataTable->rowCount()) {
        QMessageBox::warning(this, "Ошибка", "Выберите запись для изменения!");
        return;
    }
    
    QString recordId = dataTable->item(row, 0)->text();
    QString owner = dataTable->item(row, 2)->text();
    
    // Проверка владельца (только админ или владелец может изменять)
    if (currentUser->role != "admin" && owner != currentUser->username) {
        QMessageBox::warning(this, "Отказано в доступе", 
            "Вы можете изменять только свои записи!");
        return;
    }
    
    bool ok;
    QString newData = QInputDialog::getText(this, "Изменение записи",
        "Введите новое содержимое:", QLineEdit::Normal, 
        dataTable->item(row, 3)->text(), &ok);
    
    if (!ok) return;
    
    // Обновляем данные
    for (auto &record : appData) {
        if (record["id"] == recordId) {
            record["data"] = newData;
            break;
        }
    }
    
    QMessageBox::information(this, "Успех", "Запись успешно обновлена!");
    onReadClicked();
}

void RBACWindow::onDeleteClicked() {
    if (!authorize("delete")) {
        QMessageBox::warning(this, "Отказано в доступе", 
            "У вас нет прав на удаление записей!");
        return;
    }
    
    int row = dataTable->currentRow();
    if (row < 0 || row >= dataTable->rowCount()) {
        QMessageBox::warning(this, "Ошибка", "Выберите запись для удаления!");
        return;
    }
    
    QString recordId = dataTable->item(row, 0)->text();
    QString owner = dataTable->item(row, 2)->text();
    
    // Проверка владельца
    if (currentUser->role != "admin" && owner != currentUser->username) {
        QMessageBox::warning(this, "Отказано в доступе", 
            "Вы можете удалять только свои записи!");
        return;
    }
    
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение", 
        "Вы уверены, что хотите удалить эту запись?",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        // Удаляем запись
        for (auto it = appData.begin(); it != appData.end(); ++it) {
            if ((*it)["id"] == recordId) {
                appData.erase(it);
                break;
            }
        }
        
        QMessageBox::information(this, "Успех", "Запись успешно удалена!");
        onReadClicked();
    }
}
