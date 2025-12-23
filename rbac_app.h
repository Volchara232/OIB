#ifndef RBAC_APP_H
#define RBAC_APP_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QMessageBox>
#include <QGroupBox>
#include <QInputDialog>
#include <QCryptographicHash>
#include <QString>
#include <map>
#include <vector>
#include <string>

// Структура пользователя
struct User {
    QString username;
    QByteArray passwordHash; // Храним хэш пароля
    QString role;
    QString fullName;
    QString department;
};

// Класс главного окна
class RBACWindow : public QMainWindow {
    Q_OBJECT

public:
    RBACWindow(QWidget *parent = nullptr);
    ~RBACWindow();

private slots:
    void onLoginClicked();
    void onLogoutClicked();
    void onCreateClicked();
    void onReadClicked();
    void onUpdateClicked();
    void onDeleteClicked();
    void onRegisterClicked();

private:
    void setupUI();
    void initializeUsers();
    void initializePermissions();
    bool authenticate(const QString &username, const QString &password);
    bool authorize(const QString &action);
    QByteArray hashPassword(const QString &password);
    void updateActionButtons();
    void showUserInfo();
    void clearUserInfo();

    // GUI элементы
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    
    // Панель логина
    QGroupBox *loginGroup;
    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
    QPushButton *loginButton;
    QPushButton *registerButton;
    
    // Панель информации о пользователе
    QGroupBox *userInfoGroup;
    QLabel *userInfoLabel;
    QPushButton *logoutButton;
    
    // Панель действий
    QGroupBox *actionsGroup;
    QPushButton *createButton;
    QPushButton *readButton;
    QPushButton *updateButton;
    QPushButton *deleteButton;
    
    // Панель данных
    QGroupBox *dataGroup;
    QTableWidget *dataTable;
    
    // Текущий пользователь
    User *currentUser;
    
    // Хранилища данных
    std::map<QString, User> users;
    std::map<QString, std::vector<QString>> rolePermissions;
    std::vector<std::map<QString, QString>> appData; // Простое хранилище данных
};

#endif // RBAC_APP_H
