#include "rbac_app.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    RBACWindow window;
    window.show();
    
    return app.exec();
}
