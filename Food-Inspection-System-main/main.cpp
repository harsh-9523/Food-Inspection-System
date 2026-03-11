#include <QApplication>
#include "applicationmanager.h"
#include "cameraworker.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // ★ CRITICAL: Register custom types with Qt meta-object system
    qRegisterMetaType<AIResult>("AIResult");
     // ► Restore the last saved theme BEFORE any window opens
    ThemeManager::instance()->loadSavedTheme();

    ApplicationManager manager;
    manager.start();

    return a.exec();
}
